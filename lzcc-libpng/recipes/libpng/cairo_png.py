import io, struct, cairo
maps = lambda: open("/proc/self/maps").read()
s = cairo.ImageSurface(cairo.FORMAT_ARGB32, 200, 120)
c = cairo.Context(s)
g = cairo.LinearGradient(0, 0, 200, 120)
g.add_color_stop_rgba(0, 1, 0, 0, 1); g.add_color_stop_rgba(1, 0, 0, 1, 0.4)
c.set_source(g); c.arc(100, 60, 50, 0, 6.2832); c.fill()
s.flush()
s.write_to_png("t.png")                                   # stdio path
b = io.BytesIO(); s.write_to_png(b)                       # callback path
assert "libftlc.so" in maps(), "not the lzcc-built libpng"
for src in ("t.png", io.BytesIO(b.getvalue())):
    r = cairo.ImageSurface.create_from_png(src)
    assert (r.get_width(), r.get_height()) == (200, 120)
    d = max(abs(x - y) for x, y in zip(bytes(r.get_data()), bytes(s.get_data())))
    assert d <= 3, d                                      # premultiplied alpha is rounded
for bad in (b.getvalue()[:300], b"not a png"):            # error path: longjmp from libpng into cairo
    try: cairo.ImageSurface.create_from_png(io.BytesIO(bad))
    except Exception as e: print("rejected a bad file:", type(e).__name__, e)
    else: raise SystemExit("bad file accepted")
print("cairo + lzcc libpng OK,", len(b.getvalue()), "bytes")
