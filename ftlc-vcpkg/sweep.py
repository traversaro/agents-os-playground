#!/usr/bin/env python3
"""Build a list of vcpkg ports one at a time and record the result of each.

usage: sweep.py TRIPLET PORTS_FILE OUT_DIR [--known FILE] [--budget SECONDS]

Outcomes: pass, fail (this port's own build), blocked (a dependency failed), unsupported,
download (source not fetched), timeout, conflict, error, not-run (budget used up).
For passing ports, `link` says whether every object of its static libraries also compiles to
machine code and links: FTLC only does that at link time.
"""
import argparse, json, os, re, shutil, signal, subprocess, sys, threading, time
from pathlib import Path

ap = argparse.ArgumentParser()
ap.add_argument("triplet"); ap.add_argument("ports"); ap.add_argument("out")
ap.add_argument("--known"); ap.add_argument("--budget", type=float, default=18000)
ap.add_argument("--port-timeout", type=float, default=2400)
a = ap.parse_args()
T, ROOT = a.triplet, Path("/opt/sweep/vcpkg")
IS_FTLC = T.endswith("ftlc")
FTLC = "/opt/sweep/ftlc/bin/ftlc"
HERE = Path(__file__).resolve().parent
OUT = Path(a.out); (OUT / "logs").mkdir(parents=True, exist_ok=True)
start = time.time()
failed = {}                                   # "port:triplet" -> outcome
if a.known: failed.update({k: v for k, v in json.load(open(a.known)).items() if v in ("fail", "timeout", "memory")})
ANSI = re.compile(r"\x1b\[[0-9;]*m")

def run(cmd, timeout, cwd=None):
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=cwd,
                         start_new_session=True, stdin=subprocess.DEVNULL)
    oom = []
    def guard():                              # a compiler that eats all memory would take the runner down
        while p.poll() is None:
            free = int(re.search(r"MemAvailable:\s+(\d+)", open("/proc/meminfo").read()).group(1))
            if free < 2_500_000:
                top = subprocess.run("ps -eo rss,args --sort=-rss | head -4 | cut -c1-400", shell=True, capture_output=True, text=True).stdout
                oom.append(top); os.killpg(p.pid, signal.SIGKILL); subprocess.run(["pkill", "-9", "-f", "ftlc/bin/ftlc"])
                print("out of memory:", top, flush=True); return
            time.sleep(0.25)
    threading.Thread(target=guard, daemon=True).start()
    try:
        out, _ = p.communicate(timeout=timeout); rc = -98 if oom else p.returncode
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL); out, _ = p.communicate(); rc = -99
    return rc, ANSI.sub("", out.decode("utf-8", "replace")) + ("\nerror: out of memory, largest processes (kB): " + " / ".join(oom[0].splitlines()[1:3]) if oom else "")

def vcpkg(port, root, *extra, timeout):
    return run([str(ROOT / "vcpkg"), "install", f"{port}:{T}", f"--host-triplet=x64-linux",
                f"--overlay-triplets={HERE/'triplets'}", "--binarysource=clear", "--classic", "--recurse",
                "--no-print-usage", f"--x-install-root={root}", *extra], timeout, cwd=ROOT)

ERR = re.compile(r"(ftlc: error|(?<![\w-])error[: ]|undefined reference|internal compiler error|FTLC does not support"
                 r"|CMake Error|configure: error|not found|FAILED:|fatal)", re.I)
NOISE = re.compile(r"(-Werror|error\.[ch]|errors?\.o|strerror|No error|0 error|checking |^//|^#|^\||CMakeCache|configure:\d+:)", re.I)

PROBE = re.compile(r"CMakeScratch|TryCompile|CMakeFiles/CMakeTmp|conftest|meson-private|testfile\\.c")
GENERIC = re.compile(r"vcpkg_execute_|vcpkg_configure_|Error code: |Command failed|--no-tests=error|=error instead"
                     r"|option '-(qversion|version|V|\?)'|^//|configure:\d+:|error: in '/|error: building .* failed with")

def excerpt(text, n=6):
    """The most telling lines: compiler diagnostics first, then configure/CMake errors."""
    ls = [l.strip()[:300] for l in text.splitlines()]
    ls = [l for l in ls if "warning:" not in l and not GENERIC.search(l)]
    best = [l for l in ls if re.search(r"(^|: )(fatal |internal compiler )?(error|ERROR): ", l) and not PROBE.search(l)]
    for i, l in enumerate(ls):
        if "CMake Error" in l: best.append(" ".join([l] + [x for x in ls[i+1:i+5] if x])[:300])
    if not best: best = [l for l in ls if ERR.search(l) and not NOISE.search(l)]
    return list(dict.fromkeys(best))[:n]

def build_logs(port, trip):
    d = ROOT / "buildtrees" / port
    fs = [f for f in d.glob("*.log") if trip in f.name] if d.is_dir() else []
    fs.sort(key=lambda f: f.stat().st_mtime)
    return fs

def members(lib):
    d = lib.read_bytes()
    if not d.startswith(b"!<arch>\n"): return
    at, names = 8, b""
    while at + 60 <= len(d):
        name, size = d[at:at+16], int(d[at+48:at+58] or b"0")
        body = d[at+60:at+60+size]
        if name.startswith(b"// "): names = body
        elif not (name.startswith(b"/ ") or name.startswith(b"/SYM64/")): yield body
        at += 60 + size + (size & 1)

def closure(port, root):
    """The installed target packages that `port` depends on, itself excluded."""
    deps = {}
    for f in [root / "vcpkg" / "status", *sorted((root / "vcpkg" / "updates").glob("*"))]:
        if not f.is_file(): continue
        for para in f.read_text(errors="replace").split("\n\n"):
            kv = dict(l.split(": ", 1) for l in para.splitlines() if ": " in l and not l.startswith(" "))
            if kv.get("Architecture") != T: continue
            ds = set()
            for d in kv.get("Depends", "").split(","):
                n, _, t = re.sub(r"\[.*?\]|\(.*?\)", "", d).strip().partition(":")
                if n and t in ("", T): ds.add(n)
            deps.setdefault(kv["Package"], set()).update(ds)
    seen, todo = set(), [port]
    while todo:
        for d in deps.get(todo.pop(), ()):
            if d not in seen: seen.add(d); todo.append(d)
    return seen - {port}

def archives(port, root):
    fs = [l.strip() for f in (root / "vcpkg" / "info").glob(f"{port}_*_{T}.list") for l in f.read_text().splitlines()]
    return [(root / f).resolve() for f in fs if f.endswith(".a") and "/debug/" not in f and (root / f).exists()]

def link_check(port, root):
    info = root / "vcpkg" / "info"
    lists = [f for f in info.glob(f"{port}_*_{T}.list")]
    files = [l.strip() for f in lists for l in f.read_text().splitlines() if not l.endswith("/")]
    libs = list(dict.fromkeys((root / f).resolve() for f in files if f.endswith(".a") and "/debug/" not in f))
    progs = [f for f in files if (root / f).is_file() and not (root / f).is_symlink()
             and os.access(root / f, os.X_OK) and (root / f).open("rb").read(4) == b"\x7fELF"]
    r = {"libs": len(libs), "programs": len(progs)}
    if not libs: return r | {"link": "no-library"}
    if not IS_FTLC: return r | {"link": "not-checked"}
    w = Path("/tmp/link"); shutil.rmtree(w, ignore_errors=True); w.mkdir()
    (w / "stub.c").write_text("int main(void) { return 0; }\n")
    others = list(dict.fromkeys(str(x) for d in sorted(closure(port, root)) for x in archives(d, root) if x not in set(libs)))
    run([FTLC, "-w", "-c", "-o", str(w / "stub.o"), str(w / "stub.c")], 60)
    bad, first, foreign = 0, [], 0
    for lib in libs:
        objs = []
        for i, m in enumerate(members(lib)):
            o = w / f"{lib.stem}_{i}.o"; o.write_bytes(m); objs.append(str(o))
        if not objs: continue
        rest = [str(x) for x in libs if x != lib] + others
        cmd = [FTLC, "-w", "-o", str(w / "out")]
        (w / "args").write_text("\n".join(objs + rest))
        rc, out = run(cmd + [str(w / "stub.o"), "@" + str(w / "args")], 600)
        if rc and re.search(r"(redefinition|multiple definition|duplicate|already defined).*\bmain\b|\bmain\b.*(redefin|already|twice)", out):
            rc, out = run(cmd + ["@" + str(w / "args")], 600)
        elif rc == 0:
            rc, o2 = run([str(w / "out")], 20)
            if rc: out = f"linked, but the empty program exited with {rc}: {o2[-300:]}"
        flags = [x for x in ("-funsigned-char", "-fgnu89-inline") if rc and x in out and "stub.c" in out]
        if flags:                             # FTLC wants the same setting in every unit, the empty program included
            run([FTLC, "-w", "-c", *flags, "-o", str(w / "stub.o"), str(w / "stub.c")], 60)
            rc, out = run(cmd + [str(w / "stub.o"), "@" + str(w / "args")], 600)
        if rc:
            bad += 1; first += [f"{lib.name}: {'timeout ' if rc == -99 else 'out of memory ' if rc == -98 else ''}{e}" for e in (excerpt(out, 3) or [out.strip()[-300:]])]
            with open(OUT / "logs" / f"{port}.link.log", "a") as f: f.write(f"== {lib.name} rc={rc}\n{out[:20000]}\n")
        for o in objs: os.unlink(o)
    return r | {"link": "fail" if bad else "pass", "link_failed_libs": bad, "link_errors": first[:6]}

def prune():
    """FTLC objects need the headers they were compiled with, so keep the trees but drop what is large."""
    shutil.rmtree(ROOT / "packages", ignore_errors=True)
    bt = ROOT / "buildtrees"
    subprocess.run(f"rm -rf {bt}/*/x64-linux-rel {bt}/*/x64-linux-dbg; "
                   f"find {bt} -type f \\( -name '*.o' -o -name '*.a' -o -name '*.so*' -o \\( -size +20M ! -name '*.h*' \\) \\) -delete; "
                   f"find {bt} -type d -name .git -prune -exec rm -rf {{}} +", shell=True, stderr=subprocess.DEVNULL)
    if shutil.disk_usage("/opt/sweep").free < 12e9: shutil.rmtree(ROOT / "downloads" / "temp", ignore_errors=True); \
        subprocess.run(f"find {ROOT}/downloads -maxdepth 1 -type f -delete", shell=True)

res = open(OUT / "results.jsonl", "a")
def record(r):
    res.write(json.dumps(r) + "\n"); res.flush()
    print(f"[{time.time()-start:7.0f}s] {r['port']:32} {r['outcome']:11} {r.get('link',''):10} "
          f"{r.get('by','') or (r.get('errors') or r.get('link_errors') or [''])[0][:150]}", flush=True)

MAIN = Path("/opt/sweep/installed")
for port in Path(a.ports).read_text().split():
    if time.time() - start > a.budget: record({"port": port, "outcome": "not-run"}); continue
    key, t0, root = f"{port}:{T}", time.time(), MAIN
    if key in failed: record({"port": port, "outcome": failed[key], "seeded": True}); continue
    rc, plan = vcpkg(port, root, "--dry-run", timeout=600)
    if "is only supported on" in plan:
        record({"port": port, "outcome": "unsupported", "errors": [l for l in plan.splitlines() if "only supported on" in l][:2]}); continue
    if rc and "would conflict" not in plan:
        record({"port": port, "outcome": "error", "errors": plan.strip().splitlines()[-4:]}); continue
    deps = re.findall(r"^\s+(?:\* )?([a-z0-9-]+)(?:\[[^\]]*\])?:([\w-]+)@", plan, re.M)
    hit = [f"{p}:{t}" for p, t in deps if f"{p}:{t}" in failed and p != port]
    if hit: record({"port": port, "outcome": "blocked", "by": hit[0], "all": hit}); continue
    limit = min(a.port_timeout, max(300, a.budget + 1500 - (time.time() - start)))
    rc, out = vcpkg(port, root, timeout=limit)
    if rc and re.search(r"files? (are|is) already installed|conflict with files", out):
        root = Path("/opt/sweep/installed-alt"); shutil.rmtree(root, ignore_errors=True)
        rc, out = vcpkg(port, root, timeout=limit)
    DL = r"(Download failed|failed to download|error: curl|Failed to download|HTTP 40\d|status code (4|5)\d\d|error: https?://)"
    if rc and rc != -99 and re.search(DL, out):
        time.sleep(20); rc, out = vcpkg(port, root, timeout=limit)
    r = {"port": port, "seconds": round(time.time() - t0, 1)}
    if rc == 0:
        r["outcome"] = "pass"
        try: r |= link_check(port, root)
        except Exception as e: r |= {"link": "check-error", "link_errors": [repr(e)]}
    else:
        m = re.search(r"building ([a-z0-9-]+):([\w-]+) failed with: (\w+)", out)
        who, trip, why = m.groups() if m else (port, T, "TIMEOUT" if rc == -99 else "OUT_OF_MEMORY" if rc == -98 else "UNKNOWN")
        if rc in (-99, -98) and not m:
            started = re.findall(r"^(?:Installing|Building) (?:\d+/\d+ )?([a-z0-9-]+)(?:\[[^\]]*\])?:([\w-]+)@", out, re.M)
            if started: who, trip = started[-1]
        logs = build_logs(who, trip)
        main = [f for f in logs if not re.search(r"CMakeCache|ConfigureLog|config\.log|meson-log", f.name)]
        text = "\n".join(f.read_text(errors="replace")[-400000:] for f in main[-3:])
        dl = re.search(DL, out)
        kind = "timeout" if rc == -99 else "memory" if rc == -98 else "download" if dl else "conflict" if "already installed" in out else "fail"
        errs = [l for l in out.splitlines() if "error: out of memory" in l][:1] or excerpt(text) or excerpt(out) or out.strip().splitlines()[-4:]
        with open(OUT / "logs" / f"{who}.{trip}.log", "w") as f:
            f.write(out[-15000:] + "\n\n===== build logs =====\n" + "\n".join(f"--- {l.name}\n{l.read_text(errors='replace')[-25000:]}" for l in main[-3:] + [x for x in logs if x not in main][-1:]))
        failed[f"{who}:{trip}"] = kind
        if (who, trip) == (port, T): r |= {"outcome": kind, "why": why, "errors": errs}
        else:
            record({"port": who, "triplet": trip, "outcome": kind, "why": why, "errors": errs, "dependency": True})
            r |= {"outcome": "blocked", "by": f"{who}:{trip}"}
    record(r); prune()
json.dump(failed, open(OUT / "failed.json", "w"), indent=1)
