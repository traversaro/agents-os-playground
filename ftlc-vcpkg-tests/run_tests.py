#!/usr/bin/env python3
"""Run tests of vcpkg ports with GCC and with FTLC, and compare.

usage: run_tests.py PORTS_FILE OUT_DIR [--budget SECONDS] [--mode upstream|smoke]

upstream: replay vcpkg's own CMake configure command in a new folder with the project's test options on, build,
          and run ctest (or `make check` for Autotools ports). GCC goes first: it chooses the options that work, and
          only tests that pass with GCC count.
smoke:    build smoke/<port>.c or .cpp against the installed port, run it, and compare the output of both compilers.
"""
import argparse, json, os, re, shlex, shutil, signal, subprocess, threading, time
import xml.etree.ElementTree as ET
from pathlib import Path

ap = argparse.ArgumentParser()
ap.add_argument("ports"); ap.add_argument("out")
ap.add_argument("--budget", type=float, default=17400); ap.add_argument("--mode", default="upstream")
a = ap.parse_args()
HERE = Path(__file__).resolve().parent
ROOT, INST, TMP = Path("/opt/sweep/vcpkg"), Path("/opt/sweep/installed"), Path("/opt/sweep/t")
G, F = "x64-linux-gccrel", "x64-linux-ftlc"
FTLC = "/opt/sweep/ftlc/bin/ftlc"
OUT = Path(a.out); (OUT / "logs").mkdir(parents=True, exist_ok=True)
BUILD_TIMEOUT, TEST_TIMEOUT = 700, 400
start = time.time()
ANSI = re.compile(r"\x1b\[[0-9;]*m")

def kill_all(p):
    """ninja and ctest put their children in process groups of their own, so killing one group is not enough."""
    try: os.killpg(p.pid, signal.SIGKILL)
    except ProcessLookupError: pass
    for x in ("ninja", "ctest", "make", "cc1", "cc1plus", "ld", "lto1", "ftlc"): subprocess.run(["pkill", "-9", "-x", x])
    subprocess.run(["pkill", "-9", "-f", "^/opt/sweep/t/"]); time.sleep(3)

def run(cmd, timeout, cwd=None, env=None):
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=cwd, start_new_session=True,
                         stdin=subprocess.DEVNULL, env={**os.environ, **(env or {})})
    oom = []
    def guard():
        while p.poll() is None:
            free = int(re.search(r"MemAvailable:\s+(\d+)", open("/proc/meminfo").read()).group(1))
            if free < 2_000_000:
                oom.append(1); kill_all(p); return
            time.sleep(0.25)
    threading.Thread(target=guard, daemon=True).start()
    try: out, _ = p.communicate(timeout=timeout); rc = -98 if oom else p.returncode
    except subprocess.TimeoutExpired:
        kill_all(p)
        try: out, _ = p.communicate(timeout=20)
        except subprocess.TimeoutExpired: out = b""
        rc = -99
    return rc, ANSI.sub("", out.decode("utf-8", "replace"))

def install(port, trip):
    for i in range(2):
        rc, out = run([str(ROOT / "vcpkg"), "install", f"{port}:{trip}", "--host-triplet=x64-linux",
                       f"--overlay-triplets={HERE.parent/'ftlc-vcpkg'/'triplets'}", "--binarysource=clear", "--classic",
                       "--recurse", "--no-print-usage", f"--x-install-root={INST}"], 2400, cwd=ROOT)
        if rc == 0 or not re.search(r"error: curl|Download failed", out): break
        time.sleep(20)
    if rc and re.search(r"already installed|conflict with files", out) and INST.exists():
        shutil.rmtree(INST); frameworks(); return install(port, trip)
    return rc, out

def frameworks():
    for t in (G, F):
        for p in ("gtest", "doctest"): run([str(ROOT / "vcpkg"), "install", f"{p}:{t}", "--host-triplet=x64-linux",
            f"--overlay-triplets={HERE.parent/'ftlc-vcpkg'/'triplets'}", "--binarysource=clear", "--classic",
            f"--x-install-root={INST}"], 900, cwd=ROOT)
    one_gtest()

def one_gtest():
    """FTLC takes the installed copy of a header and the one in the build folder for two headers, and then rejects some
    GoogleTest classes as redefined. That would hide the results of every port that uses GoogleTest, so make them one."""
    for n in ("gtest", "gmock"):
        src = next((ROOT / "buildtrees" / "gtest" / "src").glob(f"*/google{'test' if n == 'gtest' else 'mock'}/include/{n}"), None)
        dst = INST / F / "include" / n
        if src and dst.is_dir() and not dst.is_symlink(): shutil.rmtree(dst); dst.symlink_to(src)

def configure_command(port, trip):
    for f in sorted((ROOT / "buildtrees" / port).glob(f"config-{trip}*-out.log")):
        m = re.search(r"Test command: (\S*cmake .*)", ANSI.sub("", f.read_text(errors="replace")))
        if m: return shlex.split(m.group(1))

NEG = re.compile(r"FUZZ|BENCH|PERF|COVERAGE|VALGRIND|INSTALL|ONLINE|NETWORK|PYTHON|JAVA|CUDA|DOWNLOAD|SANIT|MEMCHECK|"
                 r"STRESS|EXHAUST|LONG|SLOW|SYSTEM_|USE_SYSTEM|EXTERNAL|TESTDATA|LATEST|SHARED|DLL|WERROR|SINGLE_HEADER|CONFORMANCE", re.I)
def test_options(src):
    names = {}
    for f in [*src.rglob("CMakeLists.txt"), *src.rglob("*.cmake")]:
        if len(f.relative_to(src).parts) > 4 or re.search(r"third.?party|external|vendor|deps/|extern/", str(f.relative_to(src)), re.I): continue
        if not f.is_file(): continue
        t = f.read_text(errors="replace")
        for m in re.finditer(r"(?:^|\n)\s*(?:option|cmake_dependent_option|[a-z_]*option)\s*\(\s*\"?([A-Za-z0-9_.\-]+)\"?|\n\s*\w*set\s*\(\s*([A-Za-z0-9_]+)\s+\S+\s+CACHE\s+BOOL", t, re.I):
            n = m.group(1) or m.group(2)
            if re.search(r"TEST|CHECKS?$", n, re.I) and not NEG.search(n):
                names[n] = "OFF" if re.search(r"DISABLE|(^|_)NO_|WITHOUT|SKIP|(^|_)NO.?TEST", n, re.I) else "ON"
    return names

def excerpt(t, n=3):
    ls = [l.strip()[:260] for l in t.splitlines()]
    b = [l for l in ls if re.search(r"(^|: )(fatal )?(error|ERROR): |ftlc: error|undefined reference", l)]
    for i, l in enumerate(ls):
        if "CMake Error" in l: b.append(" ".join([l] + [x for x in ls[i+1:i+4] if x])[:260])
    return list(dict.fromkeys(b))[:n]

def cmake_tests(port, trip, over, log):
    cmd = configure_command(port, trip); bd = TMP / trip
    shutil.rmtree(bd, ignore_errors=True); bd.mkdir(parents=True)
    pools = ["-DCMAKE_JOB_POOLS=link=2", "-DCMAKE_JOB_POOL_LINK=link"]
    extra = ["-DFETCHCONTENT_FULLY_DISCONNECTED=OFF", "-DBUILD_TESTING=ON", "-DCMAKE_POLICY_VERSION_MINIMUM=3.5", f"-DCMAKE_INSTALL_PREFIX={bd}/_install"]
    rc, out = run(cmd + extra + pools + [f"-D{k}={v}" for k, v in over.items()], 400, cwd=bd)
    log.write(f"=== {trip} configure {over} rc={rc}\n{out[-6000:]}\n")
    if rc: return {"stage": "configure", "errors": excerpt(out) or out.strip().splitlines()[-3:]}
    ctest = str(Path(cmd[0]).with_name("ctest"))
    rc, lst = run([ctest, "--show-only=json-v1"], 120, cwd=bd)
    try: n = len(json.loads(lst[lst.index("{"):])["tests"])
    except Exception: n = 0
    if not n: return {"stage": "no-tests"}
    t0 = time.time(); rc, out = run(["ninja", "-k", "0"], BUILD_TIMEOUT, cwd=bd); timed = rc in (-99, -98)
    _, tg = run(["ninja", "-t", "targets", "all"], 60, cwd=bd)
    if not timed:
        for t in re.findall(r"^((?:build_?)?(?:all_?)?(?:unit_?)?tests?|build_?tests?|tests?_?(?:build|all)|check_?build): phony", tg, re.M | re.I)[:3]:
            if t.lower() != "test":
                r2, o2 = run(["ninja", "-k", "0", t], 300, cwd=bd); out += o2; timed |= r2 in (-99, -98)
    log.write(f"=== {trip} build rc={rc} {time.time()-t0:.0f}s\n{out[-20000:] if rc else out[-1500:]}\n")
    xml = bd / "ctest.xml"; base = [ctest, "--timeout", "60", "-j", "3", "--output-junit"]
    rc, tout = run(base + [str(xml)], TEST_TIMEOUT, cwd=bd)
    log.write(f"=== {trip} ctest rc={rc}\n{tout[-5000:]}\n")
    res = parse(xml) if xml.exists() else {m.group(1): {"s": "pass" if m.group(2) == "Passed" else "notbuilt" if "Not Run" in m.group(2) else "fail", "o": ""}
        for m in re.finditer(r"Test\s+#\d+: (\S+) \.*\s*\**(Passed|Failed|Not Run|Timeout|Exception[^\d]*|Subprocess aborted|SEGFAULT)", tout)}
    if any(v["s"] in ("fail", "timeout") for v in res.values()) and rc != -99:   # once more, for flaky ones
        run(base + [str(bd / "again.xml"), "--rerun-failed"], TEST_TIMEOUT, cwd=bd)
        if (bd / "again.xml").exists():
            for k, v in parse(bd / "again.xml").items():
                if v["s"] == "pass": res[k] = v
    return {"stage": "ran", "tests": res, "build_timeout": timed, "test_timeout": rc == -99, "errors": excerpt(out), "seconds": round(time.time() - t0, 1)}

def parse(xml):
    r = {}
    for c in ET.parse(xml).getroot().iter("testcase"):
        st, so = c.get("status"), (c.findtext("system-out") or "")
        msg = " ".join((x.get("message") or "") for x in c)
        s = "pass" if st == "run" else "skip" if st in ("disabled",) else None
        if s is None:
            low = (msg + so[-300:]).lower()
            s = "notbuilt" if re.search(r"unable to find executable|could not find executable|_not_built|no such file|required files", low) and st != "run" else \
                "skip" if c.find("skipped") is not None else "timeout" if "timeout" in msg.lower() else "fail"
        r[c.get("name")] = {"s": s, "o": (msg + " | " + so[-500:]) if s != "pass" else ""}
    return r

def make_tests(port, trip, log):
    d = ROOT / "buildtrees" / port / f"{trip}-rel"
    if not (d / "Makefile").exists(): return {"stage": "no-tests"}
    rc, out = run(["make", "-k", "check", "-j3"], BUILD_TIMEOUT, cwd=d)
    log.write(f"=== {trip} make check rc={rc}\n{out[-15000:]}\n")
    res = {}
    for m in re.finditer(r"^(PASS|FAIL|XFAIL|XPASS|SKIP|ERROR): (\S+)", out, re.M):
        s = {"PASS": "pass", "XFAIL": "pass", "SKIP": "skip"}.get(m.group(1), "fail")
        k = m.group(2); lf = next(d.rglob(Path(k).name + ".log"), None) if s == "fail" else None
        res[k] = {"s": s if res.get(k, {"s": "pass"})["s"] == "pass" else res[k]["s"], "o": lf.read_text(errors="replace")[-450:] if lf else ""}
    if not res: return {"stage": "no-tests", "errors": excerpt(out)}
    return {"stage": "ran", "tests": res, "build_timeout": rc == -99, "test_timeout": False, "errors": excerpt(out)}

def passes(r): return {k for k, v in r.get("tests", {}).items() if v["s"] == "pass"}

def upstream(port):
    log = open(OUT / "logs" / f"{port}.log", "w"); r = {"port": port}
    rc, out = install(port, G)
    if rc: return r | {"result": "gcc-install-failed", "errors": excerpt(out) or [f"exit {rc}: {out[-300:]}"]}
    cmd = configure_command(port, G); over, g = {}, {"stage": "no-tests"}
    if cmd:
        src = Path(next(x for x in cmd[1:] if x.startswith("/")))
        opts = test_options(src)
        main = {k: v for k, v in opts.items() if re.search(r"(BUILD|ENABLE|WITH)?_?(UNIT)?_?TEST(S|ING)?$", k, re.I)}
        for over in [o for i, o in enumerate((opts, main, {})) if o not in (opts, main, {})[:i]]:
            g2 = cmake_tests(port, G, over, log)
            if g.get("errors") and not g2.get("tests"): g2.setdefault("errors", g["errors"])
            g = g2
            if passes(g): break
        r["options"] = over
    elif (ROOT / "buildtrees" / port / f"{G}-rel" / "Makefile").exists(): g = make_tests(port, G, log)
    # coverage reports, and the tests of a bundled GoogleTest, are not tests of the port
    ok = {k for k in passes(g) if not re.search(r"coverage|clang.?(format|tidy)|cppcheck", k, re.I) and (port == "gtest" or not re.match(r"(googletest|gmock|gtest)[-_]", k))}
    r["gcc"] = {k: v for k, v in g.items() if k != "tests"} | {"passed": len(ok), "total": len(g.get("tests", {}))}
    if not ok: return r | {"result": "no-usable-suite"}
    rc, out = install(port, F); one_gtest()
    if rc: return r | {"result": "ftlc-install-failed", "errors": excerpt(out) or [f"exit {rc}: {out[-300:]}"]}
    f = cmake_tests(port, F, over, log) if cmd else make_tests(port, F, log)
    r["ftlc"] = {k: v for k, v in f.items() if k != "tests"}
    if f["stage"] != "ran": return r | {"result": "ftlc-" + f["stage"], "expected": len(ok)}
    t = f["tests"]; by = {}
    for k in sorted(ok): by.setdefault(t.get(k, {"s": "missing"})["s"], []).append(k)
    bad = [k for s in ("fail", "timeout") for k in by.get(s, [])]
    r |= {"expected": len(ok), "counts": {k: len(v) for k, v in by.items()},
          "failed": [{"test": k, "output": t[k]["o"][-450:]} for k in bad[:12]], "notbuilt": (by.get("notbuilt", []) + by.get("missing", []))[:20]}
    return r | {"result": "pass" if len(by.get("pass", [])) + len(by.get("skip", [])) == len(ok) and by.get("pass") else "some-fail" if bad else "not-all-built"}

def closure(port, trip):
    deps = {}
    for f in [INST / "vcpkg" / "status", *sorted((INST / "vcpkg" / "updates").glob("*"))]:
        if not f.is_file(): continue
        for para in f.read_text(errors="replace").split("\n\n"):
            kv = dict(l.split(": ", 1) for l in para.splitlines() if ": " in l and not l.startswith(" "))
            if kv.get("Architecture") != trip: continue
            for d in kv.get("Depends", "").split(","):
                n, _, t = re.sub(r"\[.*?\]|\(.*?\)", "", d).strip().partition(":")
                if n and t in ("", trip): deps.setdefault(kv["Package"], set()).add(n)
    seen, todo = [port], [port]
    while todo:
        for d in sorted(deps.get(todo.pop(), ())):
            if d not in seen: seen.append(d); todo.append(d)
    return seen

def archives(port, trip):
    fs = [l.strip() for f in (INST / "vcpkg" / "info").glob(f"{port}_*_{trip}.list") for l in f.read_text().splitlines()]
    return [str(p) for p in dict.fromkeys((INST / f).resolve() for f in fs if f.endswith(".a") and "/debug/" not in f and (INST / f).exists())]

def smoke(port):
    src = next((p for p in (HERE / "smoke" / f"{port}.c", HERE / "smoke" / f"{port}.cpp") if p.exists()))
    text = src.read_text(); m = re.search(r"^// flags: (.*)$", text, re.M); flags = shlex.split(m.group(1)) if m else []
    r = {"port": port, "kind": "smoke"}; got = {}
    TMP.mkdir(exist_ok=True, parents=True)
    for trip in (G, F):
        rc, out = install(port, trip); w = "gcc" if trip == G else "ftlc"
        if rc: return r | {"result": w + "-install-failed", "errors": excerpt(out)}
        libs = [x for d in closure(port, trip) for x in archives(d, trip) if not re.search(r"_main[d]?\.a$|gmock_main", x)]
        if ms := re.search(r"^// without: (\S+)$", text, re.M): libs = [x for x in libs if not re.search(ms.group(1), x)]
        inc = ["-I", f"{INST}/{trip}/include"]; 
        for x in re.findall(r"^// include: (\S+)$", text, re.M): inc += ["-I", f"{INST}/{trip}/include/{x}"]
        exe = str(TMP / f"smoke-{trip}")
        std = [] if src.suffix == ".c" or any(x.startswith("-std") for x in flags) else ["-std=c++20"]
        cc = ([FTLC] if trip == F else ["gcc" if src.suffix == ".c" else "g++"]) + ["-O2", "-w", *std, *flags, *inc]
        rc, out = run([*cc, "-c", str(src), "-o", exe + ".o"], 300)
        if rc == 0:
            link = [FTLC, "-w", "-O2", exe + ".o", *libs] if trip == F else \
                   ["g++", exe + ".o", "-Wl,--start-group", *libs, "-Wl,--end-group", "-lpthread", "-ldl", "-lm", "-lrt"]
            rc, o2 = run([*link, "-o", exe], 400); out += o2
        if rc:
            (OUT / "logs" / f"{port}.log").write_text(out[-20000:]); return r | {"result": w + "-build-failed", "errors": excerpt(out) or out.strip().splitlines()[-3:]}
        rc, out = run([exe], 60, cwd=TMP); got[w] = (rc, out)
        if trip == G and rc: return r | {"result": "gcc-run-failed", "errors": [f"exit {rc}: {out[-400:]}"]}
    if got["ftlc"][0]: return r | {"result": "some-fail", "errors": [f"exit {got['ftlc'][0]}: {got['ftlc'][1][-400:]}"]}
    if got["ftlc"][1] != got["gcc"][1]: return r | {"result": "output-differs", "errors": [f"gcc: {got['gcc'][1][-300:]!r}", f"ftlc: {got['ftlc'][1][-300:]!r}"]}
    return r | {"result": "pass", "output": got["ftlc"][1][-200:]}

def prune():
    shutil.rmtree(ROOT / "packages", ignore_errors=True); shutil.rmtree(TMP, ignore_errors=True); bt = ROOT / "buildtrees"
    subprocess.run(f"rm -rf {bt}/*/x64-linux-rel {bt}/*/x64-linux-dbg {bt}/*/{G}-rel; "
                   f"find {bt} -type f \\( -name '*.o' -o -name '*.a' -o -name '*.so*' -o \\( -size +20M ! -name '*.h*' \\) \\) -delete", shell=True, stderr=subprocess.DEVNULL)
    if shutil.disk_usage("/opt/sweep").free < 12e9: subprocess.run(f"find {ROOT}/downloads -maxdepth 1 -type f -delete", shell=True)

if a.mode == "upstream": frameworks()
with open(OUT / "results.jsonl", "a") as res:
    for port in Path(a.ports).read_text().split():
        if time.time() - start > a.budget: r = {"port": port, "result": "not-run"}
        else:
            t0 = time.time()
            is_smoke = a.mode == "smoke" or port.startswith("s:"); port = port.removeprefix("s:")   # "s:zlib" asks for the smoke test
            try: r = (smoke if is_smoke else upstream)(port)
            except Exception as e: r = {"port": port, "result": "harness-error", "errors": [repr(e)]}
            r["time"] = round(time.time() - t0); prune()
        res.write(json.dumps(r) + "\n"); res.flush()
        print(f"[{time.time()-start:6.0f}s] {port:30} {r['result']:20} {r.get('counts','')} {(r.get('errors') or [''])[0][:150]}", flush=True)
