"""Quick pictures of models from above without the game, and how alike two of them look (needs numpy and Pillow).
Not the game's light: --gallery is the real thing; this one draws a thousand models in half a minute."""
import math
import numpy as np
from parts import num, rgb, sides

STEP = 0.45   # between two sample points (draw sets it by the picture's pixels)
LIGHT = np.array([-0.45, -0.75, -0.5]) / np.linalg.norm([-0.45, -0.75, -0.5])


def grid(a, b, n):
    return np.linspace(a, b, max(2, int(n)))


def surface(p):
    """Points and normals on a part's surface, in its own frame."""
    k, kv = p
    g = lambda n, d=0.0: float(kv.get(n) if kv.get(n) is not None else d)
    step = STEP
    P, N = [], []

    def put(x, y, z, nx, ny, nz):
        x, y, z, nx, ny, nz = np.broadcast_arrays(x, y, z, nx, ny, nz)
        P.append(np.stack([x.ravel(), y.ravel(), z.ravel()], 1))
        N.append(np.stack([nx.ravel(), ny.ravel(), nz.ravel()], 1).astype(float))

    def lathe(prof, seg, up):
        for (h0, r0), (h1, r1) in zip(prof, prof[1:]):
            l = math.hypot(h1 - h0, r1 - r0)
            if l < 1e-6: continue
            m = max(r0, r1)
            t = grid(0, 1, l / step + 1)[:, None]
            a = grid(0, 2 * math.pi, 2 * math.pi * m / step + 6)[None, :]
            if seg < 10:   # a prism: flat sides
                w = 2 * math.pi / seg
                b = np.floor(a / w) * w
                f = (a - b) / w
                ux, uz = np.cos(b) * (1 - f) + np.cos(b + w) * f, np.sin(b) * (1 - f) + np.sin(b + w) * f
                qx, qz = np.cos(b + w / 2), np.sin(b + w / 2)
            else: ux, uz = np.cos(a), np.sin(a); qx, qz = ux, uz
            r, h = r0 + (r1 - r0) * t, h0 + (h1 - h0) * t
            s, c = (r0 - r1) / l * (1 if h1 > h0 else -1), abs(h1 - h0) / l
            if h1 == h0: s = -1.0 if r1 > r0 else 1.0; c = 0
            if h1 < h0: s = (r1 - r0) / l
            if up: put(ux * r, h + 0 * ux, uz * r, qx * c, s + 0 * qx, qz * c)
            else: put(ux * r, uz * r, h + 0 * ux, qx * c, qz * c, s + 0 * qx)

    def ball(rx, ry, rz, half):
        n = max(rx, rz, ry) / step * 1.6 + 8
        th, ph = grid(0, math.pi / 2 if half else math.pi, n)[:, None], grid(0, 2 * math.pi, 2 * n)[None, :]
        x, y, z = np.sin(th) * np.cos(ph), np.cos(th) + 0 * ph, np.sin(th) * np.sin(ph)
        nx, ny, nz = x / rx, y / ry, z / rz
        l = np.sqrt(nx * nx + ny * ny + nz * nz)
        put(x * rx, y * ry, z * rz, nx / l, ny / l, nz / l)

    if k == "box" or k == "greeble":
        spots = [(0, 0, 0, g("w"), g("h"), g("d"), g("taper"))] if k == "box" else []
        if k == "greeble":
            rnd = np.random.RandomState(int(g("seed", 7)))
            for _ in range(int(g("n"))):
                s = g("size", 2.5)
                spots.append((rnd.uniform(-.5, .5) * g("w"), 0, rnd.uniform(-.5, .5) * g("d"), s * rnd.uniform(.5, 1.4), s, s * rnd.uniform(.5, 1.8), .1))
        for (ox, oy, oz, w, h, d, t) in spots:
            f = 1 - t
            u, v = grid(-.5, .5, w / step + 2)[:, None], grid(-.5, .5, d / step + 2)[None, :]
            put(ox + u * w * f, oy + h / 2, oz + v * d * f, 0, 1, 0)
            if k == "box": put(ox + u * w, oy - h / 2, oz + v * d, 0, -1, 0)
            for s in (-1, 1):
                q = grid(0, 1, h / step + 2)[None, :]
                e = 1 - t * q
                sl = w * t / 2 / max(h, .01)
                l = math.hypot(1, sl)
                vv = grid(-.5, .5, d / step + 2)[:, None]
                put(ox + s * w / 2 * e, oy - h / 2 + q * h, oz + vv * d * e, s / l, sl / l, 0)
                sl = d * t / 2 / max(h, .01)
                l = math.hypot(1, sl)
                put(ox + u * w * e, oy - h / 2 + q * h, oz + s * d / 2 * e, 0, sl / l, s / l)
    elif k == "disc":
        r, r2, h = g("r", 4), g("r2", g("r", 4)), g("h", 3)
        bev = min(r2 * .14, h * .35, 2)
        lathe([(h / 2, 0), (h / 2, max(r2 - bev, 0)), (h / 2 - bev, r2), (-h / 2, r), (-h / 2, 0)], sides(kv, 18, r), True)
    elif k in ("cone", "spike", "gun"):
        r, l = g("r", 1.4 if k == "gun" else 2 if k == "spike" else 4), g("len", 12)
        r2 = g("r2", r if k == "gun" else 0)
        lathe([(-l / 2, 0), (-l / 2, r2), (l / 2, r), (l / 2, 0)], sides(kv, 12, r), False)
    elif k in ("sphere", "dome", "light"):
        r = g("r", 1.6 if k == "light" else 6)
        ball(g("rx", r), g("ry", r * (.7 if k == "dome" else 1)), g("rz", r), k == "dome")
    elif k == "ring":
        R, t = g("r", 14), g("thick", 2.5)
        a, b = grid(0, 2 * math.pi, 2 * math.pi * R / step + 8)[:, None], grid(0, 2 * math.pi, 2 * math.pi * t / step + 8)[None, :]
        rr = R + np.cos(b) * t
        if 0 < g("seg") < 10:
            w = 2 * math.pi / g("seg")
            rr = rr * math.cos(w / 2) / np.cos((a % w) - w / 2)
        put(np.cos(a) * rr, np.sin(b) * t + 0 * a, np.sin(a) * rr, np.cos(a) * np.cos(b), np.sin(b) + 0 * a, np.sin(a) * np.cos(b))
    elif k == "hull":
        L, W, H, sh = g("len", 40), g("wid", 14), g("hgt", 8), kv.get("shape", "dart")
        u = grid(0, 1, L / step + 4)[:, None]
        arch = np.maximum(np.sin(math.pi * u), 0)
        w = {"cigar": arch ** .5, "wedge": .18 + .82 * u ** .8, "blob": arch ** .7 * (.85 + .15 * arch), "needle": arch ** 1.4,
             "box": np.where(u < .08, .75 + u * 3.1, np.where(u > .92, .75 + (1 - u) * 3.1, 1.0)),
             "tear": np.where(u < .35, np.sin(np.minimum(u, .35) / .35 * math.pi / 2), np.maximum(np.cos((np.maximum(u, .35) - .35) / .65 * math.pi / 2), 0) ** .7),
             "hammer": np.where(u < .28, 1, .42 + .1 * (1 - u)), "arrow": np.where(u < .55, u / .55, np.where(u < .72, .45, .45 + (u - .72) * 1.4)),
             "hex": np.where(u < .25, .5 + u * 2, np.where(u > .75, .5 + (1 - u) * 2, 1.0))}.get(sh, np.where(u < .7, (u / .7) ** .8, 1 - (u - .7) * .8))
        hh = {"box": w, "hex": w}.get(sh, .35 + .65 * arch) * (.4 + .6 * w)
        a = grid(0, 2 * math.pi, math.pi * W / step + 8)[None, :]
        e = 2 / g("round", 2)
        cx, cy = np.sign(np.cos(a)) * np.abs(np.cos(a)) ** e, np.sign(np.sin(a)) * np.abs(np.sin(a)) ** e
        x, y = cx * W / 2 * w, np.where(cy > 0, cy * H / 2, cy * H / 2 * g("belly", .55)) * hh
        nx, ny = cx / W, cy / H
        l = np.sqrt(nx * nx + ny * ny) + 1e-6
        put(x, y, -L / 2 + L * u + 0 * a, nx / l, ny / l, 0)
    elif k in ("wing", "fin"):
        up = k == "fin"
        S, R, T, sw, t, dh = g("h" if up else "span"), g("root", 16), g("tip", 6), g("sweep"), g("thick", 1.2), g("dihedral")
        a, b = grid(0, 1, S / step + 2)[:, None], grid(0, 1, R / step + 2)[None, :]
        z = -R / 2 + sw * a + (R + (T - R) * a) * b
        l = math.hypot(S, dh)
        for s in (-1, 1):
            if up: put(s * t / 2 + 0 * z, S * a + 0 * b, z, s, 0, 0)
            else: put(S * a + 0 * b, dh * a + s * t / 2 + 0 * b, z, -s * dh / l, s * S / l, 0)
        if up: put(0 * b, S + 0 * b, -R / 2 + sw + T * b, 0, 1, 0)
    elif k == "crystal":
        r, l, seg = g("r", 5), g("len", 16), int(g("seg", 4))
        lathe([(-l / 2, 0), (-l * .1, r), (l / 2, 0)], min(seg, 9), False)
    elif k == "plate":
        pts = [tuple(float(v) for v in o.split(",")) for o in kv["pts"].split(";")]
        t = g("thick", 2) / 2
        mx, mz = sum(q[0] for q in pts) / len(pts), sum(q[1] for q in pts) / len(pts)
        for q0, q1 in zip(pts, pts[1:] + pts[:1]):
            L = max(math.hypot(q0[0] - mx, q0[1] - mz), math.hypot(q1[0] - mx, q1[1] - mz))
            a, b = grid(0, 1, L / step + 2)[:, None], grid(0, 1, L / step + 2)[None, :]
            put(mx + (q0[0] - mx) * a * (1 - b) + (q1[0] - mx) * a * b, t, mz + (q0[1] - mz) * a * (1 - b) + (q1[1] - mz) * a * b, 0, 1, 0)
            nx, nz = q1[1] - q0[1], q0[0] - q1[0]
            l = math.hypot(nx, nz) + 1e-6
            s = 1 if nx * (q0[0] - mx) + nz * (q0[1] - mz) > 0 else -1
            c = grid(-t, t, 2 * t / step + 2)[:, None]
            put(q0[0] + (q1[0] - q0[0]) * b, c, q0[1] + (q1[1] - q0[1]) * b, s * nx / l, 0, s * nz / l)
    return np.concatenate(P), np.concatenate(N)


def turn(v, kv, normal=False):
    for ang, (i, j) in ((kv.get("roll", 0), (0, 1)), (kv.get("pitch", 0), (1, 2))):
        if ang:
            a = math.radians(ang)
            p, q = v[:, i].copy(), v[:, j].copy()
            v[:, i], v[:, j] = p * math.cos(a) - q * math.sin(a), p * math.sin(a) + q * math.cos(a)
    if kv.get("rot"):
        a = math.radians(kv["rot"])
        x, z = v[:, 0].copy(), v[:, 2].copy()
        v[:, 0], v[:, 2] = x * math.cos(a) - z * math.sin(a), x * math.sin(a) + z * math.cos(a)
    if not normal: v += np.array([kv.get("x", 0) or 0, kv.get("y", 0) or 0, kv.get("z", 0) or 0], float)
    return v


def draw(parts, half=30.0, size=120):
    """The model from above: heights, colours (0..1) and light, on a size by size map of +-half units."""
    global STEP
    STEP = min(0.6, half * 2 / size * 0.75)
    H = np.full((size, size), -1.0)
    C = np.zeros((size, size, 3))
    G = np.zeros((size, size))
    for p in parts:
        P, N = surface(p)
        P, N = turn(P.copy(), p[1]), turn(N.copy(), p[1], True)
        c = np.array(rgb(p[1].get("color", "#969ea8"))) / 255.0
        e = 1.0 if p[0] == "light" else float(p[1].get("emit") or 0)
        for m in ((1, -1) if p[1].get("mirror") == 1 else (1,)):
            x, y, z = P[:, 0] * m, P[:, 1], P[:, 2]
            i, j = ((x + half) / half / 2 * size).astype(int), ((z + half) / half / 2 * size).astype(int)
            ok = (i >= 0) & (j >= 0) & (i < size) & (j < size) & (y > -0.2)
            i, j, y, n = i[ok], j[ok], y[ok], N[ok]
            o = np.argsort(y)
            i, j, y, n = i[o], j[o], y[o], n[o]
            top = np.full((size, size), -1.0)
            idx = np.full((size, size), -1)
            top[j, i] = y
            idx[j, i] = np.arange(len(y))
            w = top > H
            nn = n[idx[w]]
            nn = nn * np.where(nn[:, 1:2] < 0, -1, 1)
            lam = np.maximum(-(nn[:, 0] * m * LIGHT[0] + nn[:, 1] * LIGHT[1] + nn[:, 2] * LIGHT[2]), 0)
            H[w] = top[w]
            C[w] = c[None, :] * (0.38 + 0.8 * lam[:, None]) * (1 - e) + c[None, :] * 1.25 * e
            G[w] = e
    # Shadows: what stands higher towards the light.
    cell = 2 * half / size
    dark = np.zeros((size, size), bool)
    for k in range(1, 26):
        dx, dz, dy = -LIGHT[0] * k * cell / .67, -LIGHT[2] * k * cell / .67, -LIGHT[1] * k * cell / .67
        i, j = int(round(dx / cell)), int(round(dz / cell))
        S = np.roll(np.roll(H, -i, 1), -j, 0)
        dark |= S > np.maximum(H, 0) + dy + 0.4
    C = np.where((dark & (G < .5))[..., None], C * 0.5, C)
    return H, C, G, dark


def picture(parts, half=30.0, size=120, ground=(0.22, 0.24, 0.28)):
    H, C, G, dark = draw(parts, half, size)
    g = np.array(ground)[None, None, :] * np.where(dark, .5, 1.0)[..., None]
    return (np.clip(np.where((H < 0)[..., None], g, C), 0, 1) * 255).astype(np.uint8)


def print_of(parts, half, size=36):
    """What two models are compared by: outline, heights and light and dark of the upper side."""
    H, C, G, _ = draw(parts, half, size)
    on = H >= 0
    L = C.mean(2)
    m, s = L[on].mean() if on.any() else 0, L[on].std() + .02 if on.any() else 1
    return np.stack([on * 1.0, np.where(on, np.clip(H / 40, 0, 1), 0), np.where(on, np.clip((L - m) / s, -2, 2) / 4, 0)])


def apart(a, b):
    """0 (the same) .. about 1: over the four ways the second may stand."""
    best = 9.0
    for r in range(4):
        q = np.rot90(b, r, (1, 2))
        u = np.maximum(a[0], q[0]).sum() + 1e-6
        best = min(best, float((np.abs(a[0] - q[0]).sum() + 0.8 * np.abs(a[1] - q[1]).sum() + 0.5 * np.abs(a[2] - q[2]).sum()) / u))
    return best


def sheet(items, file, cols=12, size=120, half=None, scale=1):
    """A contact sheet of (name, parts, half) in a file."""
    from PIL import Image, ImageDraw
    rows = (len(items) + cols - 1) // cols
    im = Image.new("RGB", (cols * size, rows * (size + 11)), (16, 18, 24))
    d = ImageDraw.Draw(im)
    for i, (name, parts, h) in enumerate(items):
        x, y = i % cols * size, i // cols * (size + 11)
        im.paste(Image.fromarray(picture(parts, half or h, size)), (x, y + 11))
        d.text((x + 2, y), name, fill=(230, 220, 120))
    im.save(file)
    return im.size
