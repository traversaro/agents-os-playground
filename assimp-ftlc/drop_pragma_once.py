"""Remove '#pragma once' from the headers that also have an include guard.

FTLC 0.5.2 loses headers when it merges files, if a header has both.
"""
import re, sys
from pathlib import Path
n = 0
for d in ("include", "code", "contrib", "test/unit"):
    for p in sorted(Path(sys.argv[1], d).rglob("*")):
        if not p.name.endswith((".h", ".hpp", ".inl", ".h.in")) or not p.is_file(): continue
        s = p.read_bytes()
        if not re.search(rb"^#pragma once", s, re.M): continue
        first = next((l for l in s.splitlines() if re.match(rb"\s*#", l) and b"pragma once" not in l), b"")
        if re.match(rb"\s*#\s*(ifndef|if\s+!\s*defined)", first):
            p.write_bytes(re.sub(rb"^#pragma once[^\n]*\n", b"", s, flags=re.M)); n += 1
print(n, "headers changed")
