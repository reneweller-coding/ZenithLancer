"""The worlds every part has: stations, foundries, deserts, seas, ice, cities, jungles, hives, the lattice, the corona,
Vael's clouds and what lives below them."""
from kit import *


@world
class St(Kit):
    """Stations: pressurised cans side by side, collars, clamps and trusses on a deck of plates."""
    c, d, l, a, b, g, w = "#5f6a7c", "#363e4a", "#8d98a9", "#d8c040", "#8a5238", "#60c0ff", "#ff5040"

    def house(K, w, d, h=14):
        r = w * 0.25
        return [box(w * 0.5, r * 1.2, d * 0.72, c=K.d), both(can(r, d * 0.96, x=w * 0.245, y=r * 0.75, c=K.c)),
                both(can(r + 0.7, 2.6, x=w * 0.245, y=r * 0.75, z=-d * 0.24, c=K.l)), both(can(r + 0.7, 2.6, x=w * 0.245, y=r * 0.75, z=d * 0.24, c=K.d)),
                box(1.6, 1, d * 0.62, y=r * 1.2, c=K.g, e=0.8), box(w * 0.28, r, 5, y=0, z=-d * 0.45, c=K.a)]

    def hut(K, r, h=12):
        return [cyl(r, h * 0.7, c=K.c, seg=8), cyl(r * 0.6, h * 0.3, y=h * 0.7, c=K.l, seg=8), can(r * 0.34, r * 2.5, y=r * 0.4, c=K.d, seg=8), K.top(h + 0.5, 1)]

    def base(K, r):
        return [box(r * 1.5, 3, r * 1.5, c=K.d), both(box(r * 0.34, 4.4, r * 0.34, r * 0.72, 0, r * 0.72, K.l)), both(box(r * 0.34, 4.4, r * 0.34, r * 0.72, 0, -r * 0.72, K.l))]

    def mast(K, h):
        return [box(5, h, 5, c=K.l, t=0.6), box(h * 0.42, 1.2, 1.6, y=h * 0.72, c=K.c), box(1.6, 1.2, h * 0.3, y=h * 0.5, c=K.c), K.top(h + 1)]

    def tank(K, r):
        return [sph(r, y=r * 0.9, c=K.l), box(r * 2.24, 2.4, 3.4, y=r * 0.8, c=K.d), box(3.4, 2.4, r * 2.24, y=r * 0.8, c=K.d)]

    def dish(K, r):
        return [cyl(r, 1.4, y=-0.7, c=K.l, seg=8, r2=r * 0.92, pitch=32), box(r * 1.7, 1, 1.2, y=1.4, c=K.d, pitch=32), lit(1.1, y=r * 0.5, z=-r * 0.3, c=K.w)]

    def arm(K, l):
        return [box(l, 2.4, 3.2, y=-1.2, c=K.l), box(l * 0.7, 0.8, 1.2, y=1.2, c=K.d)]

    def rim(K, r):
        return around(8, r, lambda x, z, a: box(r * 0.3, 3, 2.6, x, 0, z, K.a if int(a) % 90 else K.l, rot=a))

    def gun(K):
        return [box(9, 5, 10, c=K.c), box(5, 2, 7, y=5, c=K.l), tube(1.2, 15, 2.6, 3, -10, K.d, m=1), lit(0.9, y=7.6, z=1, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.62, s * 0.5, s, c=K.b), box(s * 0.66, s * 0.52, s * 0.14, c=K.l)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, y=-0.4, c="#2c4668", e=0.08), box(w + 1, 1, 1, y=-0.4, c=K.l)]

    def lamp(K, h):
        return [box(4, 2, 4, c=K.d), box(1.2, h, 1.2, c=K.l), box(9, 1.2, 2, y=h, c=K.l), both(lit(1.4, 3.8, h, c=K.g))]

    def wall(K, l):
        return [box(l, 4, 3.4, c=K.l, t=0.2), box(l * 0.5, 0.6, 1.2, y=4, c=K.a)]


@world
class Fo(Kit):
    """Foundries: sawtooth roofs with glowing strips, round stacks, brick and riveted iron."""
    c, d, l, a, b, g, w = "#5e4c40", "#33271f", "#7e6c5a", "#c09030", "#8a4a2c", "#ff8030", "#ff6020"

    def house(K, w, d, h=14):
        n = max(2, int(round(d / 11.0)))
        s = d / n
        return [box(w, h, d, c=K.d), row(n, s, lambda z, i: [box(w * 0.94, 1.4, s * 0.92, 0, h + 1.2, z, K.c if i % 2 else K.b, pitch=-20),
                                                             box(w * 0.86, 0.8, 1, 0, h + 0.2, z - s * 0.44, K.g, 0.8)]),
                cyl(w * 0.09, h + 16, w * 0.36, 0, d * 0.34, K.l), cyl(w * 0.055, 0.8, w * 0.36, h + 16, d * 0.34, K.g, 1)]

    def hut(K, r, h=12):
        return [box(r * 1.7, h * 0.8, r * 1.7, c=K.b), box(r * 1.9, h * 0.3, r * 1.9, y=h * 0.8, c=K.d, t=0.55), cyl(r * 0.26, h * 0.7, r * 0.5, h * 0.8, r * 0.5, K.l),
                lit(1, r * 0.5, h * 1.5 + 1, r * 0.5, c=K.g)]

    def base(K, r):
        return [box(r * 1.7, 3, r * 1.1, c=K.b, t=0.08), box(r * 1.1, 3.2, r * 1.7, c=K.b, t=0.08)]

    def mast(K, h):
        return [both(beam(h * 0.18, 0, 0, 1.4, h, 0, 1.8, K.l)), beam(0, 0, h * 0.18, 0, h, 1.2, 1.8, K.l), box(h * 0.3, 1.4, 2, y=h * 0.4, c=K.d), K.top(h + 1, 1.6)]

    def tank(K, r):
        return [cyl(r, r * 1.3, c=K.c, r2=r * 0.86), dom(r * 0.84, y=r * 1.3, c=K.d, ry=r * 0.3), tor(r * 0.95, 0.9, y=r * 0.7, c=K.a), cyl(r * 0.2, 2, y=r * 1.55, c=K.l)]

    def dish(K, r):
        return [cyl(r * 0.5, 2.4, y=-2.4, c=K.d, r2=r, pitch=28), cyl(r * 0.36, 1, y=0.2, c=K.b, pitch=28), beam(0, 0, r * 0.7, 0, r * 0.7, -r * 0.1, 1, K.l), lit(1.2, y=r * 0.7, z=-r * 0.1, c=K.w)]

    def arm(K, l):
        return [box(l, 1.4, 1.4, y=-1, z=-1.8, c=K.a), box(l, 1.4, 1.4, y=-1, z=1.8, c=K.a), row(5, l / 5, lambda x, i: box(1.2, 1.2, 4.4, x, -0.8, 0, K.d, rot=30))]

    def rim(K, r):
        return around(10, r, lambda x, z, a: box(r * 0.34, 5, 3, x, 0, z, K.b, rot=a, t=0.2))

    def gun(K):
        return [box(11, 6, 8, c=K.c, t=0.15), can(3.6, 12, y=5.4, c=K.d, rot=90, seg=10), tube(2, 13, 0, 4, -9, K.l), box(2, 1, 8, y=6, x=-3.4, c=K.a), lit(1, 3, 9, 2, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.9, s * 0.24, s * 0.9, c=K.d), can(s * 0.26, s * 0.86, 0, s * 0.44, 0, K.l, rot=90, seg=8)]

    def sheet(K, w, d):
        return [box(w, 1, d, y=-0.5, c=K.b), row(3, w / 3, lambda x, i: box(1, 1.6, d, x, -0.5, 0, K.d))]

    def lamp(K, h):
        return [cyl(3, 3, c=K.b, seg=6), cyl(1, h, c=K.l, seg=6), cyl(1.4, 3, y=h, c=K.d, r2=3.4, seg=8), cyl(2.6, 0.8, y=h + 2.8, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [row(3, l / 3, lambda x, i: box(l * 0.29, 5, 4.4, x, 0, 0, K.b if i % 2 else K.d, t=0.12)), box(l, 1, 1.4, y=5, c=K.a)]


@world
class De(Kit):
    """Deserts: clay cubes with parapets and courts, small domes, awnings of cloth on poles."""
    c, d, l, a, b, g, w = "#a08258", "#5c472e", "#b89a6c", "#b0502c", "#7d6240", "#ffd080", "#ff5040"

    def house(K, w, d, h=12):
        return [box(w * 0.98, h * 0.7, d * 0.98, c=K.c), box(w * 0.88, 0.6, d * 0.88, y=h * 0.7, c=K.b), box(w * 0.34, 0.5, d * 0.36, w * 0.12, h * 0.7 + 0.5, -d * 0.12, "#2a2016"),
                box(w * 0.4, h * 0.5, d * 0.36, -w * 0.24, h * 0.7, d * 0.25, K.l), dom(w * 0.15, w * 0.27, h * 0.7, d * 0.26, K.l, ry=w * 0.13),
                box(w * 0.36, 0.6, d * 0.3, -w * 0.26, h * 0.7 + 4, -d * 0.22, K.a, pitch=8), lit(0.9, w * 0.1, h * 0.75, -d * 0.3, c=K.g)]

    def hut(K, r, h=10):
        return [cyl(r, h * 0.6, c=K.c, r2=r * 0.9), dom(r * 0.8, y=h * 0.6, c=K.l, ry=h * 0.5), cyl(r * 0.2, 0.6, y=h * 1.05, c=K.d, seg=8), box(r * 0.7, h * 0.5, r * 0.7, z=-r, c=K.b)]

    def base(K, r):
        return [cyl(r, 1.6, c=K.b), cyl(r * 0.8, 3, c=K.c)]

    def mast(K, h):
        return [cyl(1.1, h, c=K.d, seg=6), around(3, h * 0.26, lambda x, z, a: beam(x, 0, z, 0, h * 0.75, 0, 0.6, K.b)), cyl(3, 1, y=h * 0.72, c=K.a, seg=6), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 1.05, r * 0.5, c=K.b), dom(r * 0.92, y=r * 0.5, c=K.l, ry=r * 0.8), cyl(r * 0.24, r * 0.4, y=r * 1.2, c=K.c, seg=8), box(r * 0.4, r * 0.3, r * 1.5, x=0, z=r * 0.75, c=K.d)]

    def dish(K, r):
        return [cyl(r, 1, y=-0.5, c=K.l, pitch=38, seg=6), cyl(r * 0.6, 1.2, y=0, c=K.c, pitch=38, seg=6), beam(0, -1, 0, 0, r * 0.7, -r * 0.55, 0.9, K.d), lit(1, y=r * 0.7, z=-r * 0.55, c=K.w)]

    def arm(K, l):
        return [can(1.1, l, y=0, c=K.b, rot=90, seg=6), can(1.8, l * 0.12, l * 0.4, 0, 0, K.a, rot=90, seg=6), can(1.8, l * 0.12, -l * 0.4, 0, 0, K.a, rot=90, seg=6)]

    def rim(K, r):
        return around(14, r, lambda x, z, a: box(3, 3, 3, x, 0, z, K.c if int(a) % 2 else K.b, rot=a, t=0.3))

    def gun(K):
        return [cyl(5.5, 5, c=K.b, seg=6), box(12, 3.4, 1.4, y=2, z=-4.6, c=K.c), tube(1.5, 17, 0, 4.4, -8, K.d), box(3, 2, 7, y=5, z=2, c=K.a), lit(0.9, 3, 6, 2, c=K.w)]

    def cargo(K, s):
        return [cyl(s * 0.32, s * 0.7, c=K.a, r2=s * 0.2, seg=10), tor(s * 0.27, s * 0.05, y=s * 0.6, c=K.l)]

    def sheet(K, w, d):
        return [plt([(-w / 2, -d / 2), (0, -d * 0.4), (w / 2, -d / 2), (w * 0.44, 0), (w / 2, d / 2), (0, d * 0.4), (-w / 2, d / 2), (-w * 0.44, 0)], 0.6, c=K.a, s="plain"),
                box(w * 0.86, 0.4, d * 0.16, c=K.l, s="plain")]

    def lamp(K, h):
        return [cyl(2.6, 2, c=K.b), cyl(0.8, h, c=K.d, seg=6), box(0.8, 0.8, 5, y=h * 0.9, z=-2, c=K.d), sph(1.9, y=h * 0.8, z=-4.4, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [box(l, 5, 3, c=K.c, t=0.1), row(4, l / 4, lambda x, i: box(l * 0.12, 1.8, 3, x, 5, 0, K.l))]


@world
class Oc(Kit):
    """Seas: rounded cabins on decks over piles and floats, rails, funnels, orange and white."""
    c, d, l, a, b, g, w = "#8f98a2", "#33424f", "#b4b8b6", "#c85a28", "#5d6c78", "#ffd060", "#ff5040"

    def house(K, w, d, h=14):
        return [box(w, 2.6, d, y=4, c=K.d), both(cyl(2, 5, w * 0.38, 0, d * 0.36, K.b, seg=6)), both(cyl(2, 5, w * 0.38, 0, -d * 0.36, K.b, seg=6)),
                hul(d * 0.8, w * 0.7, h * 1.3, y=8, c=K.l, round=4), box(w * 0.44, 2, d * 0.3, y=8 + h * 0.6, z=-d * 0.14, c=K.a),
                cyl(w * 0.09, 6, w * 0.16, 8 + h * 0.6, d * 0.2, K.a, seg=10), lit(1, -w * 0.4, 8, -d * 0.4, c=K.g), lit(1, w * 0.4, 8, -d * 0.4, c=K.g)]

    def hut(K, r, h=12):
        return [cyl(r, 2.4, y=2, c=K.d), hul(r * 1.5, r * 1.3, h * 1.3, y=4, c=K.l, round=5), box(r * 0.8, 1.4, r * 0.8, y=4 + h * 0.6, c=K.a), K.top(6 + h * 0.65, 1)]

    def base(K, r):
        return [tor(r * 0.8, r * 0.17, y=1.2, c=K.a), cyl(r * 0.72, 3, c=K.d)]

    def mast(K, h):
        return [cyl(3.4, h * 0.3, c=K.a, r2=2.4, seg=10), cyl(1.2, h * 0.75, y=h * 0.28, c=K.l, seg=6), box(h * 0.34, 1, 1, y=h * 0.8, c=K.d), box(h * 0.2, 1, 1, y=h * 0.65, c=K.d), K.top(h + 1.6)]

    def tank(K, r):
        return [cyl(r * 0.8, r * 0.7, c=K.d, r2=r * 0.5), sph(r, y=r * 1.3, c=K.l), tor(r * 1.02, 0.9, y=r * 1.3, c=K.a)]

    def dish(K, r):
        return [dom(r, y=-r * 0.2, c=K.l, ry=r * 0.8), tor(r * 0.98, 0.7, y=-r * 0.2, c=K.a), box(r * 0.5, 1, r * 0.5, y=r * 0.55, c=K.b)]

    def arm(K, l):
        return [can(1.5, l, c=K.a, rot=90, seg=8), beam(-l * 0.42, 1, 0, l * 0.3, 4, 0, 0.8, K.l), box(3, 4, 3, -l * 0.42, -1, 0, K.b)]

    def rim(K, r):
        return [tor(r, 0.6, y=5, c=K.a), around(6, r, lambda x, z, a: cyl(0.8, 5, x, 0, z, K.l, seg=6))]

    def gun(K):
        return [hul(13, 10, 9, y=3.5, c=K.b, round=3.4), tube(1.1, 13, 2, 4.4, -10, K.l, m=1), can(1.6, 11, y=4, z=-4, c=K.a, rot=90, seg=8), lit(0.9, y=8.6, z=2, c=K.w)]

    def cargo(K, s):
        return [hul(s, s * 0.7, s * 0.6, y=s * 0.2, c=K.a, round=5), box(s * 0.76, s * 0.12, s * 0.2, y=s * 0.42, c=K.l)]

    def sheet(K, w, d):
        return [box(w, 0.5, d, y=-0.2, c=K.b), box(w * 0.94, 0.9, 1.4, y=-0.3, z=-d * 0.4, c=K.l), box(w * 0.94, 0.9, 1.4, y=-0.3, z=d * 0.4, c=K.l), box(1.4, 0.9, d * 0.9, y=-0.3, c=K.a)]

    def lamp(K, h):
        return [cyl(4, 2.4, c=K.a), cyl(1.4, h * 0.8, c=K.l, seg=6), cyl(2.6, 1, y=h * 0.8, c=K.d, seg=8), dom(2, y=h * 0.85, c=K.g, e=1, ry=2.6)]

    def wall(K, l):
        return [row(4, l / 4, lambda x, i: sph(2.8, x, 1.4, 0, K.a if i % 2 else K.l, seg=8)), box(l * 0.9, 0.8, 0.8, y=1.6, c=K.d)]


@world
class Ic(Kit):
    """Ice stations: ribbed vaults half under snow, red marks, chimneys that steam."""
    c, d, l, a, b, g, w = "#6f8096", "#39475a", "#9db0c4", "#b8402e", "#54647a", "#60c0ff", "#ff8040"

    def house(K, w, d, h=12):
        r = w * 0.36
        return [can(r, d * 0.94, y=r * 0.1, c=K.c, seg=18), row(3, d * 0.3, lambda z, i: can(r + 0.9, 2, 0, r * 0.1, z, K.d if i != 1 else K.a, seg=18)),
                both(box(w * 0.26, r * 0.55, d * 0.9, w * 0.39, 0, 0, K.l, t=0.45)), box(w * 0.26, r * 0.9, 5, z=-d * 0.47, c=K.b), lit(1.1, 0, r * 0.95, -d * 0.52, c=K.g)]

    def hut(K, r, h=9):
        return [dom(r, y=0, c=K.c, ry=h * 0.9), cyl(r * 1.24, 2.4, c=K.l, r2=r * 0.9), can(r * 0.36, r * 0.9, z=-r * 1.05, y=r * 0.2, c=K.b, seg=10), cyl(1, h * 0.7, r * 0.4, h * 0.5, r * 0.3, K.a, seg=6)]

    def base(K, r):
        return [both(box(r * 0.3, 2, r * 1.9, r * 0.6, 0, 0, K.d)), box(r * 1.6, 1.4, r * 1.3, y=1.6, c=K.c), both(box(r * 0.3, 3, r * 0.2, r * 0.6, 0, -r * 0.92, K.a))]

    def mast(K, h):
        return [cyl(1.3, h, c=K.a, seg=6), around(4, h * 0.3, lambda x, z, a: beam(x, 0, z, 0, h * 0.8, 0, 0.5, K.l), 45), cyl(2.4, 5, y=h * 0.5, c=K.l, seg=8), K.top(h + 1)]

    def tank(K, r):
        return [can(r * 0.72, r * 2.1, y=r * 0.75, c=K.l), both(can(r * 0.78, 1.8, 0, r * 0.75, r * 0.5, K.a)), box(r * 1.6, r * 0.6, r * 0.4, z=r * 0.6, c=K.d), box(r * 1.6, r * 0.6, r * 0.4, z=-r * 0.6, c=K.d)]

    def dish(K, r):
        return [cyl(r, 1.6, y=-0.8, c=K.l, r2=r * 0.96, pitch=48), cyl(r * 0.55, 2.2, y=-0.8, c=K.b, pitch=48), around(3, r * 0.7, lambda x, z, a: beam(x, 0, z * 0.7, 0, r * 0.6, -r * 0.5, 0.6, K.d)), lit(1.1, y=r * 0.6, z=-r * 0.5, c=K.w)]

    def arm(K, l):
        return [box(l, 1.6, 1.6, y=-0.8, c=K.a), box(l * 0.16, 2.8, 2.8, l * 0.4, -1.4, 0, K.l), box(l * 0.16, 2.8, 2.8, -l * 0.4, -1.4, 0, K.l)]

    def rim(K, r):
        return [around(9, r, lambda x, z, a: box(r * 0.6, 4, 4.4, x, 0, z, K.l, rot=a, t=0.4))]

    def gun(K):
        return [dom(6.4, y=0, c=K.c, ry=6), box(2.6, 3, 9, y=3, c=K.a), tube(1.3, 13, 1.8, 3.2, -10, K.d, m=1), lit(0.9, y=6.6, z=3, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.4, s * 0.9, c=K.a), box(s * 0.74, s * 0.2, s * 0.94, y=s * 0.4, c=K.l, t=0.3)]

    def sheet(K, w, d):
        return [box(w, 0.7, d, y=-0.4, c="#35567c", e=0.1), box(w * 0.96, 1, d * 0.2, y=-0.3, z=d * 0.42, c=K.l)]

    def lamp(K, h):
        return [cyl(4, 1.6, c=K.l, r2=2.6), cyl(0.9, h, c=K.a, seg=6), box(1, 1, 7, y=h, c=K.d), lit(1.7, y=h, z=-3.4, c=K.g)]

    def wall(K, l):
        return [box(l, 4, 5, c=K.l, t=0.4), row(4, l / 4, lambda x, i: cyl(0.6, 7, x, 0, 0, K.a, seg=5))]


@world
class Ci(Kit):
    """Cities: stepped blocks with lit edges, roof gardens and signs."""
    c, d, l, a, b, g, w = "#5c6676", "#2f3742", "#848fa0", "#ff4fd0", "#3f6a4a", "#ffd890", "#a0e0ff"

    def house(K, w, d, h=34):
        return [box(w, h * 0.45, d, c=K.d), box(w + 0.6, 0.8, d + 0.6, y=h * 0.45 - 1, c=K.g, e=0.6), box(w * 0.7, h * 0.35, d * 0.76, -w * 0.1, h * 0.45, d * 0.06, K.c),
                box(w * 0.7 + 0.6, 0.8, d * 0.76 + 0.6, -w * 0.1, h * 0.8 - 1, d * 0.06, K.g, 0.6), box(w * 0.4, h * 0.2, d * 0.44, -w * 0.18, h * 0.8, d * 0.12, K.l),
                box(w * 0.24, 1, d * 0.8, w * 0.36, h * 0.45, 0, K.b), box(w * 0.3, 3, 1, -w * 0.18, h, -d * 0.1, K.a, 0.8)]

    def hut(K, r, h=16):
        return [box(r * 1.7, h, r * 1.7, c=K.c), box(r * 1.76, 0.8, r * 1.76, y=h - 1.4, c=K.g, e=0.6), box(r * 1.2, 1, r * 0.6, y=h, z=r * 0.4, c=K.b), box(r * 0.6, 3, r * 0.6, y=h, z=-r * 0.4, c=K.l)]

    def base(K, r):
        return [box(r * 1.7, 3, r * 1.7, c=K.c), box(r * 1.76, 0.6, r * 1.76, y=1.4, c=K.g, e=0.5), box(r * 1.3, 0.5, r * 1.3, y=3, c=K.d)]

    def mast(K, h):
        return [box(6, h * 0.5, 6, c=K.d), box(3.6, h * 0.35, 3.6, y=h * 0.5, c=K.c), box(1.2, h * 0.2, 1.2, y=h * 0.8, c=K.l), box(4.2, 1, 4.2, y=h * 0.8, c=K.a, e=0.8), K.top(h + 1)]

    def tank(K, r):
        return [box(r * 1.6, r * 1.1, r * 1.6, y=2, c=K.l), row(3, r * 0.52, lambda x, i: box(1.2, r * 1.2, r * 1.7, x, 2, 0, K.d)), box(r * 0.6, 1.2, r * 0.6, y=r * 1.1 + 2, c=K.c)]

    def dish(K, r):
        return [box(r * 1.7, 1.2, r * 1.3, y=-0.6, c=K.l, pitch=35), box(r * 1.5, 0.6, r * 0.12, y=0.6, c=K.g, e=0.6, pitch=35), box(1.4, r * 0.7, 1.4, y=-r * 0.6, z=r * 0.3, c=K.d)]

    def arm(K, l):
        return [box(l, 3.4, 4, y=-1.6, c=K.c), box(l * 0.96, 0.6, 1.2, y=1.8, c=K.g, e=0.5)]

    def rim(K, r):
        return [both(box(2.4, 4, r * 1.7, r * 0.94, 0, 0, K.b)), box(r * 1.5, 4, 2.4, z=r * 0.94, c=K.b), both(box(r * 0.5, 4, 2.4, r * 0.6, 0, -r * 0.94, K.b))]

    def gun(K):
        return [box(12, 4, 9, c=K.d), box(8, 3, 6, y=4, z=1, c=K.c), box(3.4, 2.4, 14, 3, 1.8, -8, K.l, m=1), box(1, 1, 8, y=7, c=K.a, e=0.8)]

    def cargo(K, s):
        return [box(s * 0.8, s * 0.6, s * 0.56, c=K.l), box(s * 0.84, s * 0.1, s * 0.6, y=s * 0.4, c=K.a)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, y=-0.4, c=K.b), box(w * 0.8, 1, d * 0.16, y=-0.4, z=-d * 0.24, c=K.l), box(w * 0.8, 1, d * 0.16, y=-0.4, z=d * 0.24, c=K.l)]

    def lamp(K, h):
        return [box(5, 1.4, 3, c=K.d), box(1, h, 1, c=K.l), box(1.4, 1, 10, y=h, z=-3, c=K.l), box(1, 0.6, 6, y=h - 0.6, z=-4.4, c=K.g, e=1)]

    def wall(K, l):
        return [box(l, 3, 5, c=K.d), box(l * 0.92, 3.6, 3, c=K.b), box(l, 0.5, 0.8, y=2.4, z=-2.4, c=K.g, e=0.6)]


@world
class Ju(Kit):
    """Jungles: roofs of leaves with deep eaves over platforms on stilts, bamboo and rope."""
    c, d, l, a, b, g, w = "#6b7a3a", "#3a3020", "#8d7c4c", "#c8a040", "#6a5232", "#ffd080", "#80ff90"

    def house(K, w, d, h=12):
        return [both(cyl(1.3, 6, w * 0.38, 0, d * 0.4, K.d, seg=5)), both(cyl(1.3, 6, w * 0.38, 0, -d * 0.4, K.d, seg=5)), box(w, 1.6, d, y=6, c=K.l), box(w * 0.66, h * 0.6, d * 0.7, y=7.6, c=K.b),
                gable(w * 0.72, d * 0.84, 9 + h * 0.4, h * 0.75, K.c, 1.2), can(1.3, d * 0.96, y=9.6 + h * 1.15, c=K.l, seg=6), lit(1.1, w * 0.36, 9, -d * 0.44, c=K.g)]

    def hut(K, r, h=12):
        return [cyl(r * 0.62, h * 0.6, c=K.b, seg=8), cyl(r, h * 0.8, y=h * 0.5, c=K.c, r2=r * 0.12, seg=9), cyl(r * 0.24, 2, y=h * 1.2, c=K.l, seg=6), box(r * 0.5, 1, r * 0.8, z=-r * 0.9, y=2, c=K.l)]

    def base(K, r):
        return [box(r * 1.7, 1.4, r * 1.7, y=2, c=K.l), row(4, r * 0.43, lambda x, i: box(1, 0.6, r * 1.8, x, 3, 0, K.b)), both(cyl(1.4, 4, r * 0.7, 0, r * 0.7, K.d, seg=5)), both(cyl(1.4, 4, r * 0.7, 0, -r * 0.7, K.d, seg=5))]

    def mast(K, h):
        return [around(3, h * 0.13, lambda x, z, a: beam(x, 0, z, -x * 0.2, h, -z * 0.2, 1.3, K.l)), cyl(3.6, 1, y=h * 0.55, c=K.b, seg=6), cyl(3.4, 3, y=h * 0.84, c=K.c, r2=0.6, seg=7), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.8, r * 1.5, c=K.b), cyl(r * 0.9, 1.6, y=r * 0.3, c=K.d), cyl(r * 0.9, 1.6, y=r * 1.1, c=K.d), cyl(r * 1.05, r * 0.6, y=r * 1.5, c=K.c, r2=r * 0.15, seg=8)]

    def dish(K, r):
        return [around(5, r * 0.52, lambda x, z, a: plt([(-r * 0.3, r * 0.5), (0, r * 0.6), (r * 0.3, r * 0.5), (r * 0.2, -r * 0.34), (0, -r * 0.5), (-r * 0.2, -r * 0.34)], 0.7, x, 0, z, K.c, rot=a, pitch=-14)),
                sph(r * 0.24, y=0.6, c=K.a), lit(1, y=r * 0.5, c=K.w)]

    def arm(K, l):
        return [can(1, l, z=-1.2, c=K.l, rot=90, seg=6), can(1, l * 0.9, z=1.2, c=K.l, rot=90, seg=6), row(3, l * 0.3, lambda x, i: box(1.4, 2.6, 4.6, x, -1.3, 0, K.d))]

    def rim(K, r):
        return around(12, r, lambda x, z, a: con(1, 7, x, 3, z, K.l, pitch=80, rot=a, seg=5))

    def gun(K):
        return [box(9, 4, 9, c=K.b), cyl(7.4, 2.4, y=6, z=2, c=K.c, r2=1.5, seg=7), tube(1.3, 15, 2, 4, -9, K.d, m=1), lit(0.9, y=5, z=-5, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.8, s * 0.5, s * 0.6, c=K.b), box(s * 0.9, s * 0.16, s * 0.7, y=s * 0.5, c=K.c, s="plain")]

    def sheet(K, w, d):
        return [plt([(-w * 0.2, -d / 2), (w * 0.2, -d / 2), (w / 2, 0), (w * 0.2, d / 2), (-w * 0.2, d / 2), (-w / 2, 0)], 0.7, c=K.c), box(w * 0.9, 1, 0.8, y=-0.3, c=K.l)]

    def lamp(K, h):
        return [cyl(1, h, c=K.l, seg=5), beam(-4, 0, 0, 0, h * 0.8, 0, 0.7, K.b), beam(4, 0, 0, 0, h * 0.8, 0, 0.7, K.b), cyl(3, 2, y=h, c=K.c, r2=0.5, seg=6), lit(1.5, y=h - 0.6, z=-2.6, c=K.g)]

    def wall(K, l):
        return [row(7, l / 7, lambda x, i: cyl(1.2, 6 + i % 2 * 2, x, 0, 0, K.l if i % 2 else K.b, seg=5)), box(l, 1, 1.2, y=4, z=-1.2, c=K.d)]


@world
class Hv(Kit):
    """Hives: swollen gourds grown into each other, horns, glowing pores."""
    skin = "grown"
    c, d, l, a, b, g, w = "#7d5284", "#4b3252", "#94688a", "#5cb850", "#5e3c50", "#ff60d0", "#70f060"

    def house(K, w, d, h=18):
        r = min(w, d) * 0.34
        return [sph(0, 0, 2, d * 0.06, K.c, rx=w * 0.42, ry=h * 0.62, rz=d * 0.36), sph(r * 0.72, -w * 0.3, 1, -d * 0.26, K.b), sph(r * 0.6, w * 0.32, 1, -d * 0.2, K.d), sph(r * 0.52, w * 0.1, 3, d * 0.38, K.l),
                around(3, r * 0.5, lambda x, z, a: horn(2, h * 0.8, x, h * 0.62, z, K.d, pitch=62, rot=a), 40), sph(r * 0.26, -w * 0.3, r * 0.6, -d * 0.3, K.g, 0.9), sph(r * 0.2, w * 0.33, r * 0.5, -d * 0.24, K.g, 0.9)]

    def hut(K, r, h=14):
        return [sph(0, 0, h * 0.3, 0, K.c, rx=r * 0.86, ry=h * 0.7, rz=r * 0.86), cyl(r, 2, c=K.d, r2=r * 0.7), sph(r * 0.3, 0, h * 0.9, -r * 0.2, K.g, 0.9), horn(r * 0.22, r * 1.1, r * 0.5, h * 0.7, r * 0.3, K.l, pitch=50, rot=120)]

    def base(K, r):
        return [sph(0, c=K.d, rx=r * 0.94, ry=3.4, rz=r * 0.94), around(5, r * 0.8, lambda x, z, a: horn(r * 0.16, r * 0.6, x, 1, z, K.b, rot=a, pitch=-6))]

    def mast(K, h):
        return [con(h * 0.12, h, y=h / 2, c=K.c, pitch=90, r2=0.8), around(3, h * 0.1, lambda x, z, a: horn(1.2, h * 0.3, x, h * 0.4, z, K.l, rot=a, pitch=30)), sph(1.8, y=h, c=K.g, e=1)]

    def tank(K, r):
        return [sph(0, y=r * 0.7, c=K.l, rx=r * 0.96, ry=r * 1.1, rz=r * 0.86), around(4, r * 0.7, lambda x, z, a: horn(r * 0.16, r * 1.3, x, r * 0.6, z, K.d, rot=a + 180, pitch=54)), sph(r * 0.24, y=r * 1.75, c=K.g, e=0.9)]

    def dish(K, r):
        return [sph(0, c=K.b, rx=r, ry=r * 0.3, rz=r * 0.8, pitch=30), sph(0, y=r * 0.16, z=-r * 0.06, c=K.g, e=0.5, rx=r * 0.55, ry=r * 0.2, rz=r * 0.42, pitch=30), horn(r * 0.1, r, y=r * 0.4, c=K.l, pitch=60)]

    def arm(K, l):
        return [sph(0, c=K.c, rx=l * 0.5, ry=2, rz=2.4), sph(3, -l * 0.42, 0, 0, K.d), sph(2.4, l * 0.42, 0, 0, K.d)]

    def rim(K, r):
        return around(8, r, lambda x, z, a: horn(1.8, 9, x, 3, z, K.l, rot=a + 180, pitch=58))

    def gun(K):
        return [sph(0, y=3.6, c=K.c, rx=6.4, ry=5, rz=7.4), con(3.4, 13, 0, 4.4, -8.4, K.d, r2=1.5), both(horn(1.3, 9, 4.4, 5, -4, K.l)), sph(1.9, y=8, z=2.4, c=K.g, e=1)]

    def cargo(K, s):
        return [sph(0, y=s * 0.26, c=K.l, rx=s * 0.34, ry=s * 0.4, rz=s * 0.44), sph(s * 0.12, y=s * 0.6, c=K.g, e=0.9)]

    def sheet(K, w, d):
        return [plt([(-w * 0.12, -d / 2), (w * 0.3, -d * 0.36), (w / 2, d * 0.1), (w * 0.1, d / 2), (-w * 0.34, d * 0.4), (-w / 2, -d * 0.12)], 0.8, c=K.b), sph(0, c=K.g, e=0.5, rx=w * 0.18, ry=0.8, rz=d * 0.2)]

    def lamp(K, h):
        return [con(2.4, h, y=h / 2, c=K.d, pitch=78, r2=0.8), sph(2.4, y=h, z=-h * 0.12, c=K.g, e=0.9, seg=8), sph(2.8, y=0.6, c=K.b, seg=8)]

    def wall(K, l):
        return row(4, l / 4, lambda x, i: [sph(0, x, 0.8, 0, K.c if i % 2 else K.b, rx=l * 0.15, ry=3.4, rz=2.8), horn(1.2, 6, x, 4, 0, K.l, pitch=70, rot=i * 97)])


@world
class La(Kit):
    """The lattice: three-sided prisms set against each other, seams of light, crystals held in frames."""
    skin = "crystal"
    c, d, l, a, b, g, w = "#4e4272", "#2c2444", "#75659c", "#ff4fd0", "#3c5a80", "#60e0ff", "#ffd060"

    def house(K, w, d, h=20):
        r = min(w, d) * 0.5
        return [cyl(r * 1.04, h * 0.45, 0, 0, r * 0.16, K.d, seg=3, rot=30), cyl(r * 0.8, h * 0.35, 0, h * 0.45, r * 0.1, K.c, seg=3, rot=90, r2=r * 0.62), cyl(r * 0.82, 0.7, 0, h * 0.45, r * 0.1, K.g, 0.7, seg=3, rot=90),
                cyl(r * 0.4, h * 0.3, 0, h * 0.8, r * 0.1, K.l, seg=3, rot=30), cry(r * 0.12, h * 0.5, 0, h * 1.2, r * 0.1, K.a, 0.6, seg=3, pitch=90)]

    def hut(K, r, h=16):
        return [cyl(r, h * 0.5, c=K.c, seg=3, rot=30, r2=r * 0.7), cyl(r * 0.74, 0.7, y=h * 0.5, c=K.g, e=0.7, seg=3, rot=30), cyl(r * 0.66, h * 0.4, y=h * 0.5, c=K.d, seg=3, rot=90, r2=r * 0.2)]

    def base(K, r):
        return [cyl(r * 1.1, 2.2, c=K.d, seg=3, rot=30), cyl(r * 0.7, 3, c=K.c, seg=3, rot=90), around(3, r * 0.86, lambda x, z, a: lit(1.1, x, 3, z, K.g), 60)]

    def mast(K, h):
        return [cry(h * 0.09, h, y=h * 0.5, c=K.l, seg=3, pitch=90), around(3, h * 0.1, lambda x, z, a: cry(h * 0.035, h * 0.5, x, h * 0.24, z, K.g, 0.5, seg=3, pitch=78, rot=a)), lit(1.3, y=h, c=K.w)]

    def tank(K, r):
        return [cry(r * 0.9, r * 2.2, y=r * 1.1, c=K.c, seg=6, pitch=90, e=0.1), tor(r * 0.95, 0.8, y=r * 0.9, c=K.g, e=0.5, seg=6), cyl(r * 0.6, 2, c=K.d, seg=6)]

    def dish(K, r):
        return [cyl(r * 1.1, 1.2, y=-0.6, c=K.l, seg=3, rot=30, pitch=24), cyl(r * 0.64, 1.6, y=-0.4, c=K.d, seg=3, rot=30, pitch=24), cry(r * 0.12, r * 0.8, y=r * 0.4, c=K.a, e=0.7, seg=3, pitch=66)]

    def arm(K, l):
        return [cry(2.4, l, c=K.l, seg=4, rot=90), cry(1, l * 0.8, y=2, c=K.g, e=0.6, seg=3, rot=90)]

    def rim(K, r):
        return around(6, r, lambda x, z, a: cry(1.7, 8, x, 3.4, z, K.b, 0.25, seg=4, pitch=70, rot=a))

    def gun(K):
        return [cyl(7, 4, c=K.c, seg=3, rot=30, r2=5), cry(2.6, 16, 0, 5, -6, K.g, 0.6, seg=4), both(cry(1.2, 12, 4, 4, -5, K.a, 0.5, seg=3)), lit(0.9, y=7.4, z=2, c=K.w)]

    def cargo(K, s):
        return [cyl(s * 0.48, s * 0.4, c=K.c, seg=3, rot=30), cry(s * 0.14, s * 0.6, y=s * 0.5, c=K.g, e=0.6, seg=4, pitch=90)]

    def sheet(K, w, d):
        return [plt([(-w / 2, d / 2), (0, -d / 2), (w / 2, d / 2)], 0.8, c=K.b, e=0.12), box(w * 0.4, 1, 0.7, y=-0.3, z=d * 0.14, c=K.a, e=0.7)]

    def lamp(K, h):
        return [cyl(3.6, 2, c=K.d, seg=3, rot=30), cry(1.4, h, y=h * 0.5, c=K.l, seg=3, pitch=90), cry(2.2, 6, y=h, c=K.g, e=0.9, seg=4, pitch=90)]

    def wall(K, l):
        return row(5, l / 5, lambda x, i: cyl(l * 0.13, 5, x, 0, 0, K.c if i % 2 else K.b, seg=3, rot=30 + 60 * (i % 2), r2=l * 0.09))


@world
class Co(Kit):
    """The corona: stacks of fins behind tilted shields, gold ribs, everything turned from the sun."""
    c, d, l, a, b, g, w = "#74451f", "#3d210f", "#9a6a36", "#d0a040", "#5a3428", "#ffc860", "#ff8040"

    def house(K, w, d, h=16):
        return [box(w * 0.86, h * 0.5, d * 0.8, c=K.d), row(6, w * 0.15, lambda x, i: fin(h * 0.5, d * 0.9, d * 0.5, x, h * 0.5 - 1, d * 0.02, K.c if i % 2 else K.l, sweep=d * 0.2, t=1.8)),
                box(w * 0.9, 1, 1.2, y=h * 0.5, z=-d * 0.41, c=K.g, e=0.8), box(w * 0.98, 1.2, d * 0.3, y=h * 0.9, z=d * 0.36, c=K.a, pitch=-24)]

    def hut(K, r, h=12):
        return [cyl(r * 0.7, h * 0.6, c=K.d, seg=8), cyl(r, 1.4, y=h * 0.75, c=K.a, pitch=-16, seg=8), cyl(r * 0.66, 1.6, y=h * 0.8, c=K.c, pitch=-16, seg=8), lit(1, 0, h * 0.4, -r * 0.8, c=K.g)]

    def base(K, r):
        return [plt(star(8, r, r * 0.76, 22), 3, y=1.5, c=K.b), cyl(r * 0.6, 3.4, c=K.c, seg=8)]

    def mast(K, h):
        return [around(4, 0, lambda x, z, a: at(fin(h * 0.9, h * 0.2, 1, 0, 0, -h * 0.1, K.l, sweep=h * 0.12, t=1.2), rot=a), 45), cyl(1.4, h, c=K.a, seg=6), K.top(h + 1)]

    def tank(K, r):
        return [tor(r * 0.68, r * 0.32, y=r * 0.4, c=K.l), sph(r * 0.42, y=r * 0.5, c=K.a), around(4, r * 0.66, lambda x, z, a: box(1.4, r * 0.84, r * 0.76, x, 0, z, K.d, rot=a), 45)]

    def dish(K, r):
        return [cyl(r, 1, y=-0.5, c=K.a, pitch=-26), around(6, r * 0.56, lambda x, z, a: box(0.9, 1, r * 0.8, x, 0.3 - z * 0.45, z, K.d, rot=a, pitch=-26 if int(a) % 180 == 0 else 0)), sph(1.8, y=2, c=K.g, e=0.9)]

    def arm(K, l):
        return [box(l, 3, 1.2, y=-1.5, c=K.l), row(6, l / 6, lambda x, i: box(1, 2, 5, x, -1, 0, K.c))]

    def rim(K, r):
        return around(12, r, lambda x, z, a: box(r * 0.36, 6, 1, x, 0, z, K.a if int(a) % 60 else K.l, rot=a, pitch=22))

    def gun(K):
        return [cyl(6, 4, c=K.d, seg=8), both(box(1.2, 6, 13, 4.4, 1, -1, K.a, roll=-16)), con(2.4, 15, 0, 4.6, -7, K.l, r2=1), sph(2, y=6.4, z=2, c=K.g, e=1)]

    def cargo(K, s):
        return [box(s * 0.6, s * 0.44, s * 0.8, c=K.b), row(4, s * 0.22, lambda z, i: box(s * 0.76, s * 0.5, 0.9, 0, 0, z, K.l))]

    def sheet(K, w, d):
        return [box(w, 0.7, d, y=-0.3, c=K.a), row(4, d / 4, lambda z, i: box(w * 1.02, 0.9, 0.8, 0, -0.3, z, K.d))]

    def lamp(K, h):
        return [fin(h, 6, 1.4, c=K.l, sweep=2.4, t=1.2), at(fin(h, 6, 1.4, c=K.c, sweep=2.4, t=1.2), rot=90), sph(2, y=h, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [box(l, 2, 5, c=K.d), row(6, l / 6, lambda x, i: box(1.2, 6, 5.4, x, 0, 0, K.a if i % 2 else K.c, roll=24))]


@world
class V6(Kit):
    """Vael's clouds: gondolas under slim balloons, keels, booms and tail planes."""
    c, d, l, a, b, g, w = "#5c6878", "#374352", "#a6b0be", "#5a86b8", "#8a7a62", "#9fe8ff", "#ff5040"

    def house(K, w, d, h=20):
        return [box(w * 0.4, 5, d * 0.62, y=2, c=K.d), both(sph(0, w * 0.24, h, 0, K.l, rx=w * 0.22, ry=w * 0.19, rz=d * 0.48)), box(w * 0.16, 2.4, d * 0.7, y=h - 1, c=K.c),
                both(box(1.4, 1, d * 0.86, w * 0.24, h + w * 0.18, 0, K.a)), box(w * 0.7, 1.2, 4, y=h, z=d * 0.42, c=K.a), lit(1, 0, h + 2.4, -d * 0.34, c=K.g)]

    def hut(K, r, h=16):
        return [sph(0, y=h, c=K.l, rx=r * 0.7, ry=r * 0.62, rz=r), box(r * 0.6, 4, r * 0.9, y=2, c=K.d), box(r * 1.7, 1, 3, y=h, z=r * 0.72, c=K.a), box(1.2, 1, r * 1.8, y=h + r * 0.6, c=K.c)]

    def base(K, r):
        return [tor(r * 0.86, 1.8, y=2, c=K.c), box(r * 1.7, 1.6, 4, y=1.2, c=K.d), box(4, 1.6, r * 1.7, y=1.2, c=K.d), cyl(r * 0.4, 3, c=K.l)]

    def mast(K, h):
        return [cyl(1.2, h, c=K.c, seg=6), sph(0, y=h * 0.92, c=K.l, rx=h * 0.13, ry=h * 0.12, rz=h * 0.2), box(h * 0.36, 1, 2, y=h * 0.3, c=K.a), K.top(h * 1.06)]

    def tank(K, r):
        return [sph(0, y=r * 1.1, c=K.l, rx=r * 0.8, ry=r * 0.96, rz=r * 0.8), con(r * 0.6, r, y=r * 0.36, c=K.d, pitch=-90, r2=r * 0.2), both(box(1, r * 0.8, r * 0.5, r * 0.82, r * 0.7, 0, K.a)), box(1, r * 0.8, 1, z=r * 0.9, y=r * 0.7, c=K.a)]

    def dish(K, r):
        return [cyl(r, 0.8, c=K.l, r2=r * 0.9, pitch=40), tor(r, 0.7, y=0, c=K.a, pitch=40), box(r * 1.9, 0.8, 0.8, y=0.8, c=K.d, pitch=40), lit(1.1, y=r * 0.55, z=-r * 0.45, c=K.w)]

    def arm(K, l):
        return [hul(l, 3, 3, c=K.l, shape="needle", rot=90), box(4, 0.8, 7, l * 0.36, -0.4, 0, K.a)]

    def rim(K, r):
        return [around(6, r, lambda x, z, a: [sph(2.6, x, 3, z, K.l, seg=8)]), tor(r, 0.5, y=3, c=K.d, seg=6)]

    def gun(K):
        return [hul(16, 8, 7, y=3.4, c=K.c, shape="cigar"), box(15, 1, 4, y=3, z=2, c=K.a), tube(1.2, 12, 3.4, 3.4, -8, K.d, m=1), lit(0.9, y=7.4, c=K.w)]

    def cargo(K, s):
        return [sph(0, y=s * 0.34, c=K.b, rx=s * 0.36, ry=s * 0.32, rz=s * 0.48), box(s * 0.76, s * 0.3, 0.9, y=s * 0.2, c=K.d)]

    def sheet(K, w, d):
        return [plt([(-w / 2, d * 0.4), (-w * 0.3, -d * 0.5), (w * 0.3, -d * 0.5), (w / 2, d * 0.4), (0, d * 0.5)], 0.6, c=K.l, s="plain"), box(w * 0.94, 0.9, 0.9, y=-0.4, z=d * 0.34, c=K.a)]

    def lamp(K, h):
        return [sph(0, y=h, c=K.l, rx=3, ry=2.6, rz=4.4, seg=10), cyl(0.7, h, c=K.d, seg=5), lit(1.7, y=h - 1, z=-5, c=K.g), box(7, 0.8, 1.6, y=h, z=3.6, c=K.a)]

    def wall(K, l):
        return [can(1.8, l, y=2.4, c=K.l, rot=90, seg=8), both(box(1.2, 5, 5, l * 0.3, 0, 0, K.a))]


@world
class Vd(Kit):
    """Vael's depth: wound shells, ribs of something long dead, pale lights."""
    skin = "grown"
    c, d, l, a, b, g, w = "#476a80", "#263e4e", "#7d8a86", "#b07a44", "#6a5a44", "#9fe8ff", "#ffb060"

    def spiral(K, r, n, turn=52, k=0.8, c=None, y=0):
        """A chambered shell seen from above, its mouth towards -z."""
        out, x, z, a, s = [], r * 0.42, -r * 0.42, 200.0, r * 0.5
        for i in range(n):
            out.append(sph(s, x, y + s * 0.3, z, [c or K.c, K.l][i % 2]))
            a += turn
            x += s * 0.92 * math.sin(math.radians(a - 90))
            z += -s * 0.92 * math.cos(math.radians(a - 90))
            s *= k
        return out

    def house(K, w, d, h=16):
        r = min(w, d) * 0.5
        return [K.spiral(r, 7, 48, 0.83), sph(r * 0.26, r * 0.52, r * 0.3, -r * 0.8, K.g, 0.8), cyl(r * 0.94, 1.6, c=K.d, r2=r * 0.8)]

    def hut(K, r, h=12):
        return [K.spiral(r, 4, 60, 0.74, K.b), sph(r * 0.2, r * 0.5, r * 0.3, -r * 0.86, K.w, 0.9)]

    def base(K, r):
        return [sph(0, c=K.d, rx=r, ry=3, rz=r * 0.8), around(6, r * 0.62, lambda x, z, a: sph(0, x, 1.6, z, K.b, rx=r * 0.12, ry=2, rz=r * 0.36, rot=a))]

    def mast(K, h):
        return [con(h * 0.08, h, y=h * 0.5, c=K.l, pitch=84, r2=0.7), row(3, h * 0.24, lambda z, i: box(h * (0.5 - i * 0.12), 1.2, 1.4, 0, h * 0.4 + i * h * 0.18, 1 - i, K.l)), sph(1.6, y=h, c=K.w, e=1)]

    def tank(K, r):
        return [sph(0, y=r * 0.9, c=K.c, rx=r * 0.8, ry=r, rz=r * 0.8), around(5, r * 0.72, lambda x, z, a: sph(0, x, r * 0.7, z, K.l, rx=1.3, ry=r * 1.1, rz=r * 0.2, rot=a)), sph(r * 0.2, y=r * 1.86, c=K.g, e=0.9)]

    def dish(K, r):
        return [plt([(k * math.sin(math.radians(t)), -k * math.cos(math.radians(t))) for t, k in ((-100, r * 0.5), (-66, r), (-34, r * 0.86), (0, r * 1.06), (34, r * 0.86), (66, r), (100, r * 0.5), (180, r * 0.4))], 1.2, c=K.l, pitch=22),
                around(5, r * 0.44, lambda x, z, a: box(1, 1, r * 0.8, x, 0.4, z, K.b, rot=a, pitch=18), -66, 132), sph(1.8, y=1.4, z=r * 0.2, c=K.g, e=0.9)]

    def arm(K, l):
        return [sph(0, c=K.l, rx=l * 0.5, ry=1.5, rz=1.7), sph(2.8, -l * 0.46, 0, 0, K.l), sph(2.8, l * 0.46, 0, 0, K.l), sph(2, 0, 1, 0, K.b)]

    def rim(K, r):
        return around(7, r, lambda x, z, a: sph(0, x, 2, z, K.l, rx=1.6, ry=6, rz=3, rot=a))

    def gun(K):
        return [sph(0, y=3, c=K.d, rx=7, ry=4.4, rz=6), both(horn(2.2, 15, 3.6, 4, -6, K.l, rot=-8)), sph(2.6, y=5.6, z=-2, c=K.g, e=1), sph(3, y=4.6, z=4, c=K.b)]

    def cargo(K, s):
        return [sph(s * 0.34, -s * 0.1, s * 0.2, 0, K.b), sph(s * 0.24, s * 0.24, s * 0.14, s * 0.16, K.l), sph(s * 0.09, -s * 0.1, s * 0.5, 0, K.w, 1)]

    def sheet(K, w, d):
        return [plt([(-w * 0.3, -d / 2), (w * 0.1, -d * 0.4), (w / 2, -d * 0.2), (w * 0.34, d * 0.3), (0, d / 2), (-w / 2, d * 0.2)], 0.8, c=K.c), box(w * 0.8, 0.9, 0.9, y=-0.3, c=K.l, rot=20)]

    def lamp(K, h):
        return [horn(1.8, h, y=h * 0.5, c=K.l, pitch=74), sph(2, y=h * 0.9, z=-h * 0.24, c=K.w, e=1, seg=8), sph(3.4, c=K.d, seg=8)]

    def wall(K, l):
        return row(5, l / 5, lambda x, i: sph(0, x, 1, 0, K.l if i % 2 else K.b, rx=l * 0.07, ry=5, rz=3.4, roll=14))
