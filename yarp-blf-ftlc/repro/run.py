#!/usr/bin/env python3
"""run.py [ftlc]: compile every example with GCC, Clang and FTLC. Files in lib/ go in a static library. Every program must exit with 0."""
import glob, os, re, shutil, subprocess, sys, tempfile
here = os.path.dirname(os.path.abspath(__file__)); ftlc = sys.argv[1] if len(sys.argv) > 1 else os.environ.get('FTLC', 'ftlc')
STD = ['-std=c++23', '-pedantic-errors', '-w']

def build(d, cxx, cc, flags, ar):
    with tempfile.TemporaryDirectory() as t:
        def run(*a):
            r = subprocess.run(a, capture_output=True, text=True, cwd=d, errors='replace'); e = re.search(r'(?:error|ld returned).*', r.stderr)
            if r.returncode: raise RuntimeError(e.group(0) if e else r.stderr[:200])
        try:
            objs = []; lib = []
            for i, f in enumerate(sorted(glob.glob('lib/*.cpp', root_dir=d))):
                run(cxx, *flags, '-c', f, '-o', f'{t}/l{i}.o'); lib.append(f'{t}/l{i}.o')
            if lib: run('ar', ar, f'{t}/l.a', *lib); lib = [f'{t}/l.a']
            for f in sorted(glob.glob('*.c*', root_dir=d)):
                c = [cc, '-w'] if f.endswith('.c') else [cxx, *flags]; run(*c, '-c', f, '-o', f'{t}/{f}.o'); objs.append(f'{t}/{f}.o')
            run(cxx, *flags, *objs, *lib, '-o', f'{t}/x')
        except RuntimeError as e: return str(e)[:150]
        r = subprocess.run([f'{t}/x']).returncode; return 'ok' if r == 0 else f'WRONG RESULT, exit code {r}'

for d in sorted(glob.glob(here + '/[0-9]*/')):
    print(os.path.basename(d[:-1]))
    for n, *a in (('GCC', 'g++', 'gcc', STD, 'qcs'), ('Clang', 'clang++', 'clang', STD, 'qcs'), ('FTLC', ftlc, ftlc, ['-w'], 'qcS')):
        if shutil.which(a[0]): print(f'  {n}: {build(d, *a)}')
