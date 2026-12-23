"""What only one world has, part one's worlds: every function here is a model's name, xx_thing( K, R ), and goes before
the pools of schemes.py."""
from kit import *
from schemes import missile, spinning, legs


# ---------------------------------------------------------------------------------------------------- st: stations
def st_containers(K, R):
    return [row(3, 14, lambda x, i: [box(12, 8, 26, x, 0, 6, [K.b, "#3f5f80", K.a][i]), box(12.4, 8.4, 1.4, x, 0, 0, K.d)]), box(26, 8, 12, -6, 0, -15, K.c), box(26, 7, 12, 4, 8, 8, K.b, rot=6), box(1.4, 8.4, 12.4, -6, 0, -15, K.l)]


def st_hangar(K, R):
    return [box(50, 3, 46, z=3, c=K.d), can(17, 42, 0, 4, 6, K.c, seg=16), row(4, 12, lambda z, i: can(18, 1.8, 0, 4, 6 + z, K.l, seg=16)), box(30, 1, 10, y=3, z=-22, c=K.a), box(26, 0.6, 8, y=4, z=-22, c=K.d), both(box(7, 12, 34, 21, 3, 8, K.b)), box(20, 1, 2, y=15, z=-14, c=K.g, e=0.7), both(lit(1.3, 14, 5, -26, K.g))]


def st_bunker(K, R):
    return [cyl(28, 8, c=K.d, seg=6, r2=20), cyl(17, 4, y=8, c=K.c, seg=6), box(7, 7, 20, z=-20, c=K.l), box(8, 5, 2, y=1, z=-29.4, c=K.a), around(3, 11, lambda x, z, a: cyl(3, 3, x, 12, z, K.l, seg=8), 60), box(14, 1, 1.6, y=12, c=K.g, e=0.7), K.top(16)]


def st_reactor(K, R):
    return [cyl(28, 4, c=K.d, seg=8), dom(16, y=4, c=K.l, ry=16), tor(16.4, 1.6, y=6, c=K.a), around(4, 23, lambda x, z, a: [cyl(5, 15, x, 2, z, K.c), cyl(3.4, 0.8, x, 17, z, K.g, 0.7)], 45), around(4, 17, lambda x, z, a: can(2, 14, x, 6, z, K.d, rot=a, seg=8)), K.top(21)]


def st_fuel(K, R):
    return [box(40, 2, 24, z=-4, c=K.d), box(36, 1.6, 14, y=11, z=-6, c=K.a), both(cyl(1.4, 10, 14, 1, -6, K.l)), row(3, 10, lambda x, i: box(4, 5, 5, x, 2, -6, K.w if i == 1 else K.l)), both(sph(8, 11, 7, 15, K.l)), box(30, 2, 3, y=5, z=15, c=K.d), lit(1.3, y=13.4, z=-6, c=K.g)]


def st_cart(K, R):
    return [box(13, 3, 19, y=1.4, c=K.d), both(cyl(2.4, 1.6, 6.4, 0, 6, "#22262c", roll=0)), both(cyl(2.4, 1.6, 6.4, 0, -5, "#22262c")), box(11, 5, 10, y=4.4, z=3, c=K.b), box(9, 4, 4, y=4.4, z=-6.4, c=K.l), both(lit(0.9, 3.4, 5, -9.4, K.g))]


def st_beacon(K, R):
    return [cyl(10, 1.6, c=K.d, seg=8), around(4, 7, lambda x, z, a: box(2.6, 1, 6, x, 1.6, z, K.a, rot=a)), cyl(2, 9, c=K.l, seg=8), sph(2.6, y=10.6, c=K.g, e=1, seg=8)]


# ---------------------------------------------------------------------------------------------------- fo: foundries
def fo_stack(K, R):
    return [box(30, 6, 30, c=K.b, t=0.1), cyl(11, 40, y=2, c=K.c, r2=7), row(3, 11, lambda y, i: tor(9.6 - i, 1, 0, 20 + y, 0, K.d)), cyl(5.4, 1, y=42, c=K.g, e=0.8), box(8, 9, 22, x=14, z=6, c=K.d), box(4, 4, 14, -14, 6, 0, K.l), lit(1.3, 9, 40, 0, K.w)]


def fo_silo(K, R):
    return [both(cyl(10, 20, 10.4, 6, 4, K.c, seg=8)), both(cyl(10, 5, 10.4, 26, 4, K.b, seg=8, r2=3)), box(44, 5, 24, z=4, c=K.d), box(6, 3, 38, y=33, z=-2, c=K.l), box(10, 8, 9, y=0, z=-17, c=K.b), cyl(2, 32, z=-19, c=K.d, seg=6), lit(1.2, y=37, z=-19, c=K.w)]


def fo_hall(K, R):
    return [box(54, 12, 40, z=4, c=K.d), row(5, 10.6, lambda x, i: box(10, 1.6, 40, x, 13, 4, K.b if i % 2 else K.c, roll=-24)), row(4, 10.6, lambda x, i: box(1.2, 1, 36, x, 13.6, 4, K.g, 0.7)), box(30, 6, 9, z=-21, c=K.l), row(3, 9, lambda x, i: box(5, 1, 6, x, 6, -21, K.g, 0.6)), both(cyl(3.4, 34, 21, 0, 20, K.b))]


def fo_crane(K, R):
    return [both(box(3, 3, 54, 22, 0, 0, K.d)), both(box(4, 24, 5, 22, 0, -8, K.a)), both(box(4, 24, 5, 22, 0, 8, K.a)), box(56, 4, 4, y=24, z=-7, c=K.a), box(56, 4, 4, y=24, z=7, c=K.a), box(11, 6, 20, 6, 26, 0, K.c), cyl(8, 9, 6, 6, 0, K.d, r2=9), cyl(7, 0.8, 6, 15, 0, K.g, 0.8), box(12, 5, 16, -10, 0, -18, K.b)]


def fo_cooling(K, R):
    return [cyl(28, 22, c=K.l, r2=17), cyl(18, 10, y=22, c=K.c, r2=20), cyl(17, 0.8, y=31.6, c=K.d), around(3, 8, lambda x, z, a: sph(0, x, 32, z, "#8a8a88", rx=5, ry=1.6)), around(10, 28, lambda x, z, a: box(2, 7, 4, x, 0, z, K.d, rot=a)), K.top(33, x=19)]


def fo_refinery(K, R):
    return [box(52, 3, 44, c=K.d), row(3, 13, lambda x, i: cyl(4.6 - i * 0.5, 38 - i * 8, x - 8, 3, -12, [K.l, K.c, K.b][i])), both(sph(8.6, 14, 9, 11, K.l)), beam(-22, 12, -12, 20, 12, -12, 2, K.a), beam(-14, 10, 11, -14, 16, -12, 2, K.a), beam(14, 14, 11, 5, 14, -12, 2, K.a), cyl(1.6, 34, 22, 0, -18, K.d, seg=6), sph(2.4, 22, 35, -18, K.g, 1, seg=8)]


def fo_furnace(K, R):
    return [cyl(22, 8, c=K.b, seg=10), cyl(15, 24, y=6, c=K.c, r2=9), cyl(8, 1, y=30, c=K.g, e=0.8), both(beam(24, 0, 10, 6, 30, 2, 4, K.l)), around(4, 21, lambda x, z, a: cyl(4.4, 17, x, 0, z, K.d, r2=3.6, seg=8), 45), box(9, 3, 16, y=2, z=-22, c=K.d), box(5, 0.8, 16, y=5, z=-22, c=K.g, e=0.8)]


def fo_bunker(K, R):
    return [box(50, 14, 34, z=2, c=K.b, t=0.3), row(3, 14, lambda x, i: [box(9, 1, 16, x, 13.4, 2, K.d), sph(0, x, 13, 2, K.l, rx=4, ry=3, rz=7, noise=0.2, s="rock")]), box(50, 4, 6, y=0, z=-20, c=K.d), row(3, 14, lambda x, i: box(6, 1, 5, x, 4, -20, K.a)), box(3, 20, 3, 24, 0, 16, K.l)]


def fo_pipes(K, R):
    return [both(can(2.6, 22, 4, 3.4, 0, K.b, seg=8)), both(tor(3, 0.8, 4, 3.4, -5, K.l, pitch=90, seg=8)), both(tor(3, 0.8, 4, 3.4, 5, K.l, pitch=90, seg=8)), box(15, 1.6, 2.4, z=0, c=K.d), tor(2.6, 0.7, 0, 8, 0, K.a, seg=8)]


def fo_ingots(K, R):
    return [row(3, 5.6, lambda x, i: box(4.6, 3, 16, x, 0, 0, K.l, t=0.24)), row(2, 5.6, lambda z, i: box(16, 3, 4.6, 0, 3, z, K.a, t=0.24)), box(4.6, 3, 14, 0, 6, 0, K.g, 0.35, t=0.24)]


def fo_cart(K, R):
    return [both(box(1, 1, 23, 4.4, 0, 0, K.l)), box(12, 6, 12, y=2, z=1, c=K.b, t=-0.3), sph(0, y=8, z=1, c=K.d, rx=6, ry=3, rz=6, noise=0.2, s="rock"), box(8, 3, 6, y=1.4, z=-8, c=K.d), lit(1, y=5, z=-9, c=K.g)]


# ---------------------------------------------------------------------------------------------------- de: deserts
def de_dome(K, R):
    return [cyl(21, 4, c=K.b), dom(15, y=4, c=K.l, ry=13), dom(7, 15, 2, 10, K.c, ry=7), dom(6, -15, 2, 9, K.c, ry=6), box(9, 6, 12, z=-17, c=K.c), box(10, 1, 6, y=6.4, z=-20, c=K.a, pitch=-10), cyl(3, 1, y=16.6, c=K.d, seg=8), around(3, 10, lambda x, z, a: box(2, 1, 4, x, 14, z, K.g, 0.5, rot=a), 60)]


def de_truck(K, R):
    return [box(18, 5, 38, y=4, c=K.d), both(row(3, 13, lambda z, i: can(5, 4.4, 10, 5, z, "#262019", rot=90, seg=10))), box(20, 9, 22, y=8, z=7, c=K.a, t=-0.12), sph(0, y=17, z=7, c=K.b, rx=9, ry=4, rz=10, noise=0.22, s="rock"), box(16, 8, 9, y=8, z=-13, c=K.l), box(13, 1, 1.4, y=14, z=-17.6, c=K.g, e=0.8), both(lit(1.1, 6, 8, -19, K.g))]


def de_solar(K, R):
    return [row(3, 14, lambda z, i: [box(38 - (i % 2) * 8, 1, 10, (i % 2) * 4 - 2, 5, z, "#2f466c", 0.06, pitch=-22), box(38 - (i % 2) * 8, 1.4, 1.2, (i % 2) * 4 - 2, 6.6, z - 4, K.l)]), cyl(5, 7, 18, 0, 0, K.c, seg=6), dom(4, 18, 7, 0, K.l, ry=3), lit(1, 18, 11, 0, K.w)]


def de_bunker(K, R):
    return [sph(0, y=0, c=K.c, rx=22, ry=9, rz=20, noise=0.16, s="rock"), box(12, 7, 14, z=-15, c=K.b), box(8, 5, 1.4, z=-22.4, c=K.d), cyl(5, 3, y=8, z=3, c=K.l, seg=8), box(16, 1, 9, y=8, z=-18, c=K.a, pitch=-8), around(3, 13, lambda x, z, a: cyl(1.6, 8, x, 2, z, K.d, seg=6), 110)]


def de_fuel(K, R):
    return [at(K.sheet(34, 18), 0, -8, 12), both(cyl(1, 12, 14, 0, -14, K.d, seg=6)), both(cyl(1, 12, 14, 0, -2, K.d, seg=6)), row(2, 9, lambda x, i: box(4, 6, 4, x, 0, -8, K.w)), can(6, 24, 0, 6, 13, K.l, rot=90), both(box(3, 7, 10, 7, 0, 13, K.b)), box(9, 7, 9, 17, 0, 6, K.c)]


def de_rover(K, R):
    return [box(9, 3, 17, y=2.4, c=K.a, t=0.2), both(can(3, 3, 6.4, 3, 6, "#262019", rot=90, seg=8)), both(can(3, 3, 6.4, 3, -6, "#262019", rot=90, seg=8)), both(beam(3.4, 5, 5, 3, 9, -1, 1, K.l)), box(7, 1, 5, y=8.6, z=0, c=K.b), box(6, 0.8, 1.6, y=5.4, z=-5, c=K.g, e=0.6)]


def de_pipes(K, R):
    return [row(3, 1, lambda q, i: can(3, 8.6, q * 1.6, 3, q * 8, K.b if i % 2 else K.c, rot=-12, seg=8)), row(4, 6.6, lambda z, i: box(9, 3, 1.8, z * 0.18, 0, z, K.d)), tor(2.4, 0.7, 0, 7.4, 0, K.a, seg=8)]


# ---------------------------------------------------------------------------------------------------- oc: seas
def oc_rig(K, R):
    return [around(4, 28, lambda x, z, a: cyl(4.6, 14, x, 0, z, K.d), 45), box(44, 4, 44, y=12, c=K.c), legs(K, 4, 12, 2, 46, 1.8, 45, K.a), box(16, 9, 14, 13, 16, 12, K.l), cyl(9, 2, -14, 16, 13, K.b), tor(6, 0.7, -14, 18, 13, K.a), beam(14, 20, -10, 28, 26, -26, 2, K.a), K.top(47)]


def oc_buoy(K, R):
    return [around(3, 13, lambda x, z, a: [cyl(5.4, 4, x, 0, z, [K.b, K.a, K.l][int(a) // 120]), cyl(3, 5, x, 4, z, K.d, r2=1, seg=8), lit(1.6, x, 10, z, K.g)]), around(3, 7, lambda x, z, a: box(16, 0.9, 0.9, x, 1.6, z, K.l, rot=a), 60)]


def oc_barge(K, R):
    return [hul(58, 26, 9, y=1, c=K.d, shape="box"), row(4, 11, lambda z, i: row(2, 10.4, lambda x, j: box(9.6, 6 + (i * 3 + j) % 2 * 5, 10, x, 4, z - 3, [K.b, K.l, K.c, K.a][(i + j * 2) % 4]))), box(18, 9, 7, y=4, z=23, c=K.l), box(14, 1, 1.4, y=12, z=19.4, c=K.g, e=0.7)]


def oc_beacon(K, R):
    return [cyl(20, 5, c=K.d, seg=8, r2=17), cyl(8, 24, y=4, c=K.l, r2=5.4), row(2, 9, lambda y, i: cyl(7 - i * 0.9, 4, 0, 13 + y, 0, K.b)), cyl(8, 1.6, y=28, c=K.d, seg=8), cyl(3.4, 5, y=29, c=K.g, e=1), cyl(4.6, 3, y=34, c=K.b, r2=0.6), box(9, 7, 9, 13, 5, 6, K.c), beam(-6, 4, 0, -22, 1, 10, 3, K.a)]


def oc_dock(K, R):
    return [box(9, 2.4, 46, y=3, c=K.b), row(3, 15, lambda z, i: box(34, 2.4, 6, 0 + (4 if i % 2 else -4), 3, z, K.b)), row(4, 13, lambda z, i: both(cyl(1.4, 6, 4, 0, z, K.d, seg=6))), hul(15, 6, 4, 15, 2, -8, K.l, shape="tear"), hul(13, 5.4, 4, -15, 2, 7, K.a, shape="tear"), box(8, 7, 8, 0, 5, 18, K.c), lit(1.3, 0, 7, -21, K.g)]


def oc_farm(K, R):
    return [around(4, 15, lambda x, z, a: [tor(9, 1.3, x, 1.4, z, K.a if int(a) % 180 else K.l), cyl(7.6, 0.6, x, 0.4, z, "#2c5a68", 0.05)], 45), at(K.hut(5, 9), 0, 0, 1), box(1.6, 1.2, 36, y=2, c=K.d, rot=45), box(1.6, 1.2, 36, y=2, c=K.d, rot=-45)]


def oc_tanker(K, R):
    return [hul(60, 24, 10, y=1, c=K.d, shape="cigar"), row(4, 9.4, lambda z, i: sph(6.4, 0, 6, z - 5, [K.l, K.b, K.l, K.b][i])), box(3, 2, 38, y=12, z=-4, c=K.a), box(17, 8, 7, y=4, z=19, c=K.l), box(12, 6, 5, y=12, z=20, c=K.c), box(12, 1, 1.2, y=17, z=17.4, c=K.g, e=0.8), lit(1.3, y=8, z=-26, c=K.w)]


def oc_platform(K, R):
    return [around(3, 18, lambda x, z, a: [cyl(11, 3, x, 6, z, K.c), dom(7.6, x, 9, z, K.l, ry=7), cyl(3, 7, x, 0, z, K.d, seg=8)]), around(3, 9, lambda x, z, a: box(6, 1.6, 18, x, 8, z, K.b, rot=a)), cyl(8, 14, y=2, c=K.d, seg=8), cyl(6, 1, y=16, c=K.g, e=0.5), at(K.mast(16), 0, 0, 17)]


def oc_trawler(K, R):
    return [hul(52, 20, 9, y=2, c=K.b, shape="tear"), box(12, 8, 12, y=6, z=-6, c=K.l), box(9, 1, 1.4, y=12, z=-12, c=K.g, e=0.8), both(beam(5, 6, 8, 26, 12, 13, 1.6, K.a)), both(plt([(8, 12), (25, 14), (18, 27), (5, 23)], 0.7, y=3, c=K.d, s="plain")), cyl(1.4, 22, z=6, y=4, c=K.l, seg=6), can(3.4, 12, 0, 8, 17, K.a, rot=90, seg=8)]


def oc_floatcrane(K, R):
    return [box(40, 6, 30, y=0, z=8, c=K.d, t=0.1), cyl(9, 6, y=6, z=10, c=K.c), box(12, 10, 12, y=11, z=13, c=K.b), both(beam(4, 17, 9, 1, 30, -28, 1.8, K.a)), row(4, 8, lambda z, i: box(6 - i * -0.9, 1, 1.2, 0, 23.4 - z * 0.36, z - 9, K.a)), box(9, 7, 7, y=1, z=-27, c=K.l), cyl(0.5, 20, y=8, z=-27, c=K.d, seg=5), both(cyl(3, 8, 17, 0, 20, K.l, seg=8))]


def oc_boat(K, R):
    return [hul(22, 9, 5, y=1.4, c=K.l, shape="tear"), box(6, 4, 6, y=3.4, z=2, c=K.b), box(4.6, 0.8, 1, y=6.4, z=-1.2, c=K.g, e=0.7), box(5, 1, 5, y=3.4, z=-5.4, c=K.d), beam(0, 4, 6, 0, 10, 10, 0.8, K.a)]


def oc_float(K, R):
    return [cyl(8, 3, c=K.b, seg=8), cyl(5, 2, y=3, c=K.l, seg=8), cyl(1, 8, y=4, c=K.d, seg=6), sph(2.4, y=12, c=K.g, e=1, seg=8), around(4, 9.4, lambda x, z, a: sph(1.6, x, 1, z, K.a, seg=8), 45)]


def oc_skiff(K, R):
    return [hul(23, 7, 4, y=1.6, c=K.a, shape="needle"), box(4, 1.4, 6, y=3.4, z=3, c=K.d), box(3.6, 0.8, 2.6, y=4.2, z=-1.4, c=K.g, e=0.4), both(can(1, 4, 2.2, 2.4, 10, K.d, seg=8)), both(hul(12, 2, 2, 5.6, 1, 3, K.l, shape="needle"))]


def oc_smallbuoy(K, R):
    return [cyl(6, 4, c=K.a, r2=8, seg=8), con(4, 9, y=8, c=K.b, pitch=90, r2=1), lit(1.8, y=13.4, c=K.w), tor(7.6, 0.8, y=2, c=K.d, seg=8)]


def oc_lifeboat(K, R):
    return [hul(20, 9.4, 7, y=2.4, c="#c8642c", shape="cigar"), box(2.4, 1, 14, y=5.6, c=K.l), box(6, 1.6, 4, y=5, c=K.l), both(box(1, 1, 12, 4.8, 2.4, 0, K.d)), lit(1.1, y=7, z=-3, c=K.g)]


# ---------------------------------------------------------------------------------------------------- ic: ice
def ic_dome(K, R):
    return [cyl(22, 3, c=K.d, seg=8), dom(16, y=3, c=mix(K.l, "#4a80a0", 0.45), ry=14), around(4, 1, lambda x, z, a: beam(x * 16, 4, z * 16, x * 3, 17.6, z * 3, 1.2, K.a), 0), cyl(3.4, 1.6, y=16.6, c=K.d, seg=8), box(10, 8, 11, z=-17, c=K.c), both(can(4, 9, 17, 5, 9, K.l, rot=60, seg=8)), lit(1.2, y=9.4, z=-20, c=K.g)]


def ic_containers(K, R):
    return [box(22, 8, 11, -8, 0, -10, K.a), box(11, 8, 26, 11, 0, 2, K.c), box(20, 8, 10, -8, 0, 8, "#3f6f8f"), box(21, 7, 10, 2, 8, 4, K.a, rot=-9), sph(0, -14, 0, 18, K.l, rx=9, ry=4, rz=6, noise=0.2), sph(0, 15, 0, -16, K.l, rx=8, ry=3.4, rz=7, noise=0.2)]


def ic_drill(K, R):
    return [legs(K, 4, 27, 5, 34, 2.6, 45), around(4, 27, lambda x, z, a: cyl(4.4, 2, x, 0, z, K.d, seg=8), 45), cyl(13, 2, c="#3a6a86", e=0.1, seg=9), con(5, 22, y=12, c=K.a, pitch=-90, r2=0.6), cyl(6, 8, y=26, c=K.c, seg=8), box(22, 10, 13, 15, 0, 22, K.b), tor(20, 1.4, y=16, c=K.d, seg=4, rot=0), K.top(36)]


def ic_igloo(K, R):
    return [dom(15, -4, 0, 4, K.l, ry=12), can(5.4, 14, -4, 1, -14, K.c, seg=10), dom(9, 13, 0, 11, K.c, ry=8), can(4, 12, 6, 1, 8, K.l, rot=110, seg=8), tor(5.8, 1.2, -4, 1, -20.6, K.a, pitch=90, seg=10), cyl(2, 5, -8, 10, 8, K.d, seg=6), around(4, 1, lambda x, z, a: box(3.6, 1, 1.4, x * 11 - 4, 7.4, z * 11 + 4, K.g, 0.7, rot=a), 45)]


def ic_hall(K, R):
    return [box(56, 5, 26, c=K.d), row(5, 11, lambda x, i: can(9, 9.6, x, 4, 0, K.l if i % 2 else K.c, rot=90, seg=12)), both(cyl(7, 11, 21, 0, 19, K.c, seg=8)), box(34, 6, 8, z=18, c=K.a), box(40, 1, 1.6, y=13, c=K.g, e=0.6), at(K.dish(8), -20, 19, 18), row(3, 9, lambda x, i: box(5, 5, 6, x, 0, -16, K.a))]


def ic_reactor(K, R):
    return [around(3, 17, lambda x, z, a: [cyl(10, 10, x, 0, z, K.c), cyl(7.6, 1, x, 10, z, K.d), cyl(5, 0.8, x, 11, z, K.g, 0.6)]), cyl(9, 24, c=K.l, r2=6), cyl(5, 1, y=24, c=K.g, e=0.8), around(3, 13, lambda x, z, a: box(4, 14, 14, x, 0, z, K.a, rot=a, t=0.3), 60), tor(27, 1.4, y=1.4, c=K.d)]


def ic_cat(K, R):
    return [both(hul(20, 5, 5, 5.6, 2.4, 0, "#20262c", round=3)), box(9, 4, 14, y=3, z=2, c=K.a), box(8.4, 4, 6, y=6, z=-3, c=K.a, t=0.2), box(7, 0.8, 1.4, y=9, z=-6, c=K.g, e=0.8), box(17, 4, 1.6, y=1, z=-10.6, c=K.l, pitch=20)]


def ic_sled(K, R):
    return [both(hul(23, 1.8, 2.4, 5, 0.8, 0, K.l, shape="cigar")), row(3, 7, lambda z, i: box(11, 1, 2, 0, 2, z, K.d)), box(8, 5, 8, y=3, z=4, c=K.a), box(7, 4, 6, y=3, z=-4, c="#3f6f8f", rot=10), beam(-4, 3, -10, 4, 3, -10, 0.9, K.b)]


# ---------------------------------------------------------------------------------------------------- ci: cities
def ci_tower2(K, R):
    return [box(48, 5, 40, c=K.d), both(box(18, 30, 26, 12, 4, 0, K.c, t=0.06)), both(box(14, 1, 20, 12, 34, 0, K.b)), box(12, 3, 7, y=22, c=K.l), both(row(4, 6, lambda z, i: box(1, 0.8, 4, 20.6, 34.4, z, K.g, 0.7))), both(box(0.8, 24, 18, 21.2, 6, 0, K.g, 0.25)), box(20, 1, 10, y=5, z=-15, c="#3f7a4a"), lit(1.3, 12, 36, 9, K.w)]


def ci_tanks(K, R):
    return [box(44, 9, 40, c=K.c), box(41, 0.8, 37, y=9, c=K.d), both(cyl(7.4, 9, 10, 12, 7, "#7a5a40")), both(cyl(8, 4, 10, 21, 7, K.l, r2=0.8)), both(cyl(1, 4, 10, 9, 7, K.d)), row(3, 9, lambda x, i: box(6, 3, 7, x - 6, 9.6, -10, K.l)), box(9, 7, 8, 15, 9, -12, K.b), box(40, 1, 1, y=10, z=-19, c=K.g, e=0.7)]


def ci_pylon(K, R):
    return [box(14, 3, 14, c=K.d), box(6, 40, 6, y=2, c=K.c, t=0.5), row(3, 9, lambda y, i: [box(38 - i * 8, 1.4, 3, 0, 24 + y, 0, K.l), both(sph(1.7, 18 - i * 4, 23 + y, 0, K.g, 0.7, seg=8))]), both(beam(18, 14, 0, 20, 13, 22, 0.6, K.d)), both(beam(18, 14, 0, 20, 13, -22, 0.6, K.d)), K.top(43)]


def ci_tower3(K, R):
    return [box(52, 5, 52, c=K.d, t=0.04), box(30, 40, 30, y=4, c=K.c, t=0.1), box(22, 7, 22, y=44, c=K.b), cyl(9, 1, y=51, c=K.d), tor(6.6, 0.7, y=52, c=K.a), around(4, 14.6, lambda x, z, a: box(1.2, 34, 1.2, x, 8, z, K.g, 0.5, rot=a)), around(4, 21, lambda x, z, a: box(11, 7, 11, x, 5, z, K.l if int(a) % 180 == 45 else K.b), 45), lit(1.4, 9, 53, 9, K.w), lit(1.4, -9, 53, -9, K.w)]


def ci_mall(K, R):
    return [box(56, 9, 44, c=K.c), box(52, 0.8, 40, y=9, c=K.d), can(9, 42, 0, 9, 0, "#4a7a94", 0.12, rot=90, seg=14, s="glass"), row(5, 9, lambda x, i: can(9.4, 1, x, 9, 0, K.l, rot=90, seg=14)), both(cyl(8, 5, 19, 9, 13, K.b)), both(box(9, 4, 8, 19, 9, -14, K.l)), box(26, 1, 3, y=9.4, z=-21, c=K.g, e=0.8), box(20, 1, 5, y=9.4, z=16, c=K.a)]


def ci_garage(K, R):
    return [box(50, 4, 42, c=K.d), box(50, 1.6, 42, y=9, c=K.c), box(50, 1.6, 42, y=16, c=K.b), both(cyl(1.6, 16, 23, 0, 18, K.l)), row(5, 9, lambda x, i: row(2, 25, lambda z, j: hul(9, 5, 3, x, 18.6, z, [K.l, "#8a3a3a", "#3a5a8a", K.a, "#3a6a4a"][(i * 2 + j) % 5], round=3) if (i + j) % 3 else None)), box(12, 1.4, 38, 29, 8, 0, K.c, pitch=22), box(44, 0.7, 1, y=17.6, c=K.g, e=0.5)]


def ci_arena(K, R):
    return [cyl(29, 8, c=K.d, r2=26), tor(23, 5, y=8, c=K.c), tor(17.6, 1.4, y=6, c=K.b), cyl(16.6, 1, y=3, c="#3f7a4a"), box(1, 0.6, 30, y=4, c=K.l), tor(5, 0.5, y=4.2, c=K.l), around(4, 25, lambda x, z, a: [cyl(1.4, 20, x, 6, z, K.l, seg=6), box(7, 1.6, 2, x, 26, z, K.g, 0.8, rot=a)], 45)]


def ci_car(K, R):
    return [hul(18, 8, 4.4, y=3, c="#a03a3a", round=3), box(6, 1.6, 7, y=4.6, z=1, c="#22303c"), box(6.6, 0.7, 1, y=3.6, z=-8.4, c=K.g, e=0.9), box(6.6, 0.7, 1, y=3.6, z=8.4, c=K.w, e=0.9), both(box(1.6, 1.4, 6, 4.2, 1, 3, K.d))]


def ci_sign(K, R):
    return [both(box(1.2, 10, 1.2, 7, 0, 0, K.d)), box(20, 7, 2, y=8, c=K.d, pitch=30), box(17, 1, 1.6, y=13.4, z=-1.4, c=K.a, e=0.9, pitch=30), box(11, 1, 1.6, y=11, z=0.8, c=K.g, e=0.9, pitch=30), box(18, 1.4, 6, c=K.b)]


def ci_kiosk(K, R):
    return [cyl(6, 6, c=K.b, seg=6), cyl(10, 1.2, y=6, c=K.a, seg=6), cyl(6, 1.4, y=7, c=K.l, seg=6), lit(1.4, y=9.4, c=K.g), box(4, 3, 3, 8, 0, 6, K.d), box(3, 2, 6, -8, 0, 5, K.l)]


def ci_bus(K, R):
    return [hul(24, 8.4, 7, y=4, c="#3a6a8a", round=4), box(6.6, 1, 16, y=7, z=1, c=K.l), row(3, 5, lambda z, i: box(4, 0.8, 2.6, 0, 8, z + 1, K.d)), box(7, 0.8, 1.2, y=6.4, z=-10.6, c=K.g, e=0.8), both(box(1.4, 1.4, 14, 4.4, 1, 0, K.d))]


# ---------------------------------------------------------------------------------------------------- ju: jungles
def ju_hut(K, R):
    return [cyl(1.6, 9, 11, 0, 11, K.d, seg=6), cyl(1.6, 9, -11, 0, 11, K.d, seg=6), cyl(1.6, 9, 11, 0, -11, K.d, seg=6), cyl(1.6, 9, -11, 0, -11, K.d, seg=6), box(29, 1.6, 32, y=8, c=K.b), box(20, 8, 20, y=9, z=2, c=K.d), gable(20, 24, 17, 9, K.c, 3), both(leaf(16, 9, 3, 2, 25, 6, K.l, drop=8, rot=12)), box(7, 1.4, 12, y=5, z=-20, c=K.b, pitch=-26), lit(1.4, 8, 14, -12, K.g)]


def ju_green(K, R):
    return [box(34, 3, 40, c=K.b), gable(32, 38, 5, 11, "#5f9a80", 0.4, t=0.8, s="glass", e=0.08), row(3, 12, lambda z, i: sph(0, (i % 2) * 6 - 3, 5, z, "#3f8a3a", rx=6, ry=5, rz=4)), box(1.6, 1.6, 40, y=15.4, c=K.l), row(4, 12, lambda z, i: both(beam(16.6, 5, z, 0.6, 16, z, 1, K.l))), both(sph(0, 20, 0, 9, "#3a6a2a", rx=5, ry=5, rz=10))]


def ju_silo(K, R):
    return [cyl(10, 26, -7, 0, 3, "#4a8a50", e=0.1), row(3, 10, lambda y, i: tor(10.4, 1, -7, 12 + y, 3, K.b)), cyl(10.6, 4, -7, 26, 3, K.b, r2=3), box(13, 9, 18, 12, 0, 4, K.b), at(gable(13, 18, 9, 6, K.c, 2), 12, 4), beam(8, 12, 0, -5, 30, 3, 2, K.d), sph(0, 5, 0, -15, "#3a6a2a", rx=9, ry=5, rz=6)]


def ju_platform(K, R):
    return [cyl(6, 22, c=K.b, r2=4, seg=8), plt(ngon(7, 20), 1.8, y=15, c=K.b), around(6, 15, lambda x, z, a: sph(0, x, 25, z, "#3f7a34" if int(a) % 120 else K.c, rx=9, ry=4, rz=9)), sph(0, y=28, c=K.l, rx=9, ry=4), beam(12, 15, -14, 21, 0, -20, 2, K.d), at(K.hut(6, 8), 12, -6, 16), lit(1.4, -14, 18, -13, K.g)]


def ju_stele(K, R):
    return [box(34, 2.4, 34, c=K.d), box(24, 2.4, 24, y=2.4, c=K.b, rot=8), box(10, 30, 5, y=4, c="#6a7260", t=0.24), box(5, 14, 1, y=12, z=-2.6, c=K.g, e=0.6, pitch=-3), around(4, 18, lambda x, z, a: box(4, 9 - int(a) % 4 * 2, 4, x, 0, z, "#6a7260", rot=a + 20, t=0.2), 45), sph(0, 9, 3, 8, "#3a6a2a", rx=8, ry=4, rz=6), sph(0, -12, 2, -9, "#3a6a2a", rx=6, ry=3, rz=8)]


def ju_lab(K, R):
    return [around(4, 1, lambda x, z, a: cyl(1.6, 8, x * 26, 0, z * 26, K.d, seg=6), 45), plt([(-28, -16), (-10, -26), (16, -24), (28, -4), (24, 20), (-2, 27), (-26, 16)], 2, y=8, c=K.b), at([box(22, 9, 24, c=K.d), gable(22, 26, 9, 9, K.c, 2.6)], -10, 2, 9), at([box(16, 7, 18, c=K.d), gable(16, 18, 7, 7, K.l, 2)], 13, 8, 9), at(K.dish(8), 13, -13, 19), cyl(1.4, 10, 13, 9, -13, K.l, seg=6), lit(1.4, 0, 14, -16, K.g)]


def ju_rover(K, R):
    return [both(row(3, 7, lambda z, i: can(2.8, 2.8, 6.4, 2.8, z, "#20241c", rot=90, seg=8))), box(9, 4, 19, y=3, c="#6a7a3a", t=0.16), box(7, 2.4, 7, y=7, z=-2, c=K.b), box(8, 1.4, 6, y=7, z=6, c=K.d), sph(0, 0, 8.4, 6, "#3f7a34", rx=3.4, ry=2), box(6, 0.8, 1, y=8, z=-5.8, c=K.g, e=0.8)]


def ju_tent(K, R):
    return [gable(15, 17, 0.6, 9, "#7a8a4a", 0.6), box(1, 1, 19, y=9.6, c=K.d), both(beam(9, 0.4, 9, 11, 0.4, 11, 0.6, K.l)), both(beam(9, 0.4, -9, 11, 0.4, -11, 0.6, K.l)), box(5, 0.8, 4, z=-10, c=K.a), lit(1.1, 5, 2, -10, K.g)]


# ---------------------------------------------------------------------------------------------------- hv: hives
def hv_pod(K, R):
    return [sph(0, y=11, c=K.c, rx=14, ry=11, rz=17), around(5, 1, lambda x, z, a: beam(x * 22, 0, z * 22, x * 9, 13, z * 11, 2.4, K.b)), row(4, 6.4, lambda z, i: tor(13.4 - abs(i - 1.5) * 1.6, 1, 0, 11, z, K.l, pitch=90)), sph(0, y=19, z=-6, c=K.g, e=0.5, rx=4, ry=3, rz=6)]


def hv_node(K, R):
    return [sph(8, y=11, c=K.a), around(6, 1, lambda x, z, a: [beam(0, 11, 0, x * 17, 6 + int(a) % 7, z * 17, 3, K.b), sph(4.6, x * 19, 6 + int(a) % 7, z * 19, K.c if int(a) % 120 else K.l)], 15), sph(3, y=19, c=K.g, e=0.9, seg=8)]


def hv_hut(K, R):
    return [cyl(14, 10, c="#4a5058", seg=6), box(10, 7, 12, z=-14, c="#4a5058"), sph(0, 4, 9, 4, K.c, rx=14, ry=7, rz=11), sph(0, -10, 6, -4, K.b, rx=8, ry=6, rz=9), around(4, 17, lambda x, z, a: horn(2.6, 15, x, 3, z, K.b, rot=a + 40), 50), box(6, 4, 1, y=1, z=-20.4, c=K.g, e=0.5), sph(3, 6, 16, 3, K.g, 0.8, seg=8)]


def hv_mound(K, R):
    return [sph(0, c=K.b, rx=28, ry=11, rz=27), con(17, 30, y=17, c=K.c, pitch=90, r2=6), con(9, 20, 15, 10, 9, K.c, pitch=84, r2=3.4, rot=20), con(8, 17, -15, 9, 6, K.l, pitch=84, r2=3, rot=-30), cyl(4.4, 1, y=31.6, c=K.g, e=0.7), around(3, 13, lambda x, z, a: sph(3, x, 16, z, K.g, 0.7, seg=8), 40), around(4, 24, lambda x, z, a: horn(3, 14, x, 3, z, K.b, rot=a), 45)]


def hv_vent(K, R):
    return [sph(0, c=K.b, rx=20, ry=6), around(3, 9, lambda x, z, a: [con(7, 15, x, 8, z, K.c, pitch=90, r2=4.4), cyl(3.6, 0.8, x, 15.4, z, K.g, 0.7)]), around(6, 19, lambda x, z, a: sph(0, x, 1, z, K.l, rx=3.6, ry=4, rz=5, rot=a), 30)]


def hv_chrysalis(K, R):
    return [hul(40, 17, 16, y=12, c=K.c, shape="cigar"), row(5, 6.4, lambda z, i: tor(8.4 - abs(i - 2) * 1.4, 1.3, 0, 12, z, K.l, pitch=90)), both(beam(20, 0, -14, 4, 14, -10, 1.8, K.b)), both(beam(20, 0, 14, 4, 14, 10, 1.8, K.b)), box(2, 1, 26, y=20, c=K.g, e=0.6), sph(0, c=K.b, rx=16, ry=4, rz=18)]


def hv_anemone(K, R):
    return [cyl(13, 8, c=K.b, r2=10), sph(0, y=9, c=K.a, rx=9, ry=4), around(10, 1, lambda x, z, a: beam(x * 10, 9, z * 10, x * 22, 13 - int(a) % 5 * 2, z * 22, 2.4, K.c if int(a) % 72 else K.l)), around(5, 6, lambda x, z, a: lit(1.6, x, 13, z, K.g))]


def hv_eggs(K, R):
    return [around(4, 5.4, lambda x, z, a: sph(0, x, 3.6, z, K.l if int(a) % 180 else K.c, rx=3.8, ry=5, rz=3.8)), sph(0, y=6, c=K.a, rx=3.6, ry=5), cyl(10.4, 1.2, c=K.b, seg=9), lit(1.4, y=11, c=K.g)]


def hv_bulb(K, R):
    return [sph(5.6, y=6, c=K.g, e=0.55), around(5, 6.6, lambda x, z, a: sph(0, x, 2.6, z, K.c, rx=3, ry=1.6, rz=5.4, rot=a, pitch=-20))]


def hv_spines(K, R):
    return [around(7, 5, lambda x, z, a: horn(1.7, 13, x, 5, z, K.c if int(a) % 2 else K.l, rot=a, pitch=36)), sph(0, y=2, c=K.b, rx=5, ry=4), lit(1.3, y=7, c=K.g)]


# ---------------------------------------------------------------------------------------------------- la: the lattice
def la_spire(K, R):
    return [cyl(20, 3, c=K.d, seg=3), cry(8, 46, y=22, c=K.c, seg=6, pitch=88), around(3, 12, lambda x, z, a: cry(4, 22, x, 9, z, K.l, 0.1, seg=5, pitch=76, rot=a), 60), around(3, 18, lambda x, z, a: box(1.4, 1.2, 12, x * 0.7, 3, z * 0.7, K.g, 0.7, rot=a))]


def la_relay(K, R):
    return [cyl(22, 2.4, c=K.d, seg=6), tor(15, 1.6, y=12, c=K.l, seg=6), tor(9, 1.4, y=20, c=K.a, seg=6, rot=30), around(3, 15, lambda x, z, a: beam(x, 2, z, x * 0.6, 20, z * 0.6, 1.8, K.c)), cry(5, 22, y=15, c=K.g, e=0.45, seg=6, pitch=90)]


def la_shrine(K, R):
    return [around(9, 20, lambda x, z, a: cyl(2.6, 9 + int(a) % 3 * 3, x, 0, z, K.c if int(a) % 120 else K.l, seg=3, rot=a)), cyl(14, 1.4, c=K.d, seg=9), tor(11, 1.2, y=2, c=K.g, e=0.8), cry(3.4, 12, y=9, c=K.l, seg=6, pitch=90)]


def la_gate(K, R):
    return [both(cyl(11, 36, 20, 0, 0, K.c, seg=3, r2=4, rot=90)), box(42, 4, 6, y=30, c=K.l), box(30, 1, 1.6, y=34, c=K.g, e=0.9), box(26, 1.4, 34, c=K.d), row(4, 8, lambda z, i: box(20, 0.6, 1.4, 0, 1.4, z, K.g, 0.6)), both(cry(3, 18, 20, 38, 0, K.a, 0.3, seg=6, pitch=90))]


def la_prism(K, R):
    return [row(3, 14, lambda x, i: row(3, 14, lambda z, j: cyl(6.4, 7 + (i * 2 + j * 5) % 4 * 4, x, 0, z, [K.c, K.l, K.b][(i + j) % 3], seg=3, rot=(i + j) % 2 * 60, r2=5))), row(2, 14, lambda x, i: lit(1.8, x, 14, x * (1 if i else -1), K.g))]


def la_column(K, R):
    return [cyl(17, 3, c=K.d, seg=6), row(5, 7, lambda y, i: cyl(9 - i, 6.4, 0, 17 + y, 0, [K.c, K.l][i % 2], seg=3, rot=i * 60 + i * 12)), around(3, 18, lambda x, z, a: [cyl(4, 8, x, 0, z, K.b, seg=3, rot=a), lit(1.3, x, 9, z, K.g)], 60), sph(2.4, y=39, c=K.g, e=1, seg=8)]


def la_core(K, R):
    return [cyl(29, 4, c=K.d, seg=6), around(6, 21, lambda x, z, a: cyl(7, 14, x, 3, z, K.c if int(a) % 120 else K.b, seg=3, rot=a + 90)), cyl(11, 20, y=3, c=K.l, seg=6), cyl(8, 1, y=23, c=K.g, e=0.7, seg=6), tor(26, 1.2, y=4, c=K.g, e=0.6, seg=6), around(3, 13, lambda x, z, a: beam(x * 1.6, 16, z * 1.6, x * 0.6, 22, z * 0.6, 2, K.a))]


def la_mirrors(K, R):
    return [around(6, 15, lambda x, z, a: [cyl(8, 1, x, 7, z, mix(K.l, K.g, 0.25), seg=3, rot=a, pitch=0), cyl(1, 7, x, 0, z, K.d, seg=3)], 0), cry(4, 24, y=12, c=K.a, e=0.2, seg=6, pitch=90), cyl(7, 2, c=K.d, seg=6)]


def la_node(K, R):
    return [cyl(8, 5, c=K.c, seg=3), cyl(8, 5, y=1, c=K.b, seg=3, rot=60), sph(2.8, y=8, c=K.g, e=1, seg=8), around(3, 9.6, lambda x, z, a: lit(1, x, 2, z, K.g), 30)]


def la_cable(K, R):
    return [row(3, 1, lambda q, i: box(3, 2, 22, q * 4.4, 1, 0, [K.c, K.l, K.c][i], roll=45)), row(3, 8, lambda z, i: cyl(4.4, 4.4, 0, 0, z, K.d, seg=6, rot=30)), box(1, 0.8, 22, y=3.2, c=K.g, e=0.8)]


# ---------------------------------------------------------------------------------------------------- co: the corona
def co_spire(K, R):
    return [around(4, 1, lambda x, z, a: at(fin(38, 22, 2, 0, 0, -11, K.c if int(a) % 180 else K.b, sweep=18, t=2.4), rot=a), 0), around(4, 1, lambda x, z, a: at(fin(22, 13, 2, 0, 0, -11, K.l, sweep=9, t=2), rot=a), 45), sph(3, y=38, c=K.g, e=1, seg=8), cyl(6, 6, c=K.d, seg=8)]


def co_shrine(K, R):
    return [tor(16, 3.4, y=4, c=K.b), tor(16, 1.2, y=8, c=K.g, e=0.8), around(8, 20, lambda x, z, a: at(fin(14, 8, 3, 0, 0, -2, K.a if int(a) % 90 else K.c, sweep=4, t=1.8), x, z, rot=a)), sph(6, y=6, c=K.g, e=0.4), cyl(12, 1.4, c=K.d)]


def co_relay(K, R):
    return [cyl(12, 10, c=K.b, seg=8, r2=7), around(5, 13, lambda x, z, a: box(12, 1.4, 14, x, 15, z, K.c if int(a) % 144 else K.l, rot=a, pitch=24)), cyl(3, 24, c=K.d, seg=8), tor(6, 1, y=22, c=K.a), sph(2.6, y=25, c=K.g, e=1, seg=8)]


def co_mirrors(K, R):
    return [row(3, 15, lambda x, i: row(2, 20, lambda z, j: [box(13, 1, 15, x, 9 + i * 2, z, K.a if (i + j) % 2 else K.l, pitch=20), box(2, 9, 2, x, 0, z, K.d)])), sph(4, y=22, c=K.g, e=0.8), both(beam(6, 0, 0, 0, 22, 0, 1.6, K.c))]


def co_fins(K, R):
    return [row(7, 6.4, lambda x, i: at(fin(20 - abs(i - 3) * 3, 38 - abs(i - 3) * 6, 26 - abs(i - 3) * 6, 0, 2, 0, K.c if i % 2 else K.b, sweep=6, t=1.8), x)), box(44, 4, 14, c=K.d), can(4, 44, 0, 5, 0, K.a, rot=90, seg=8), both(sph(3, 22, 5, 0, K.g, 0.8, seg=8))]


def co_gate(K, R):
    return [both(at(fin(34, 32, 12, 0, 0, 0, K.c, sweep=10, t=5), 19)), both(at(fin(24, 22, 8, 0, 0, 0, K.l, sweep=7, t=3), 26)), tor(17, 2, y=22, c=K.a, pitch=90), box(34, 2, 26, c=K.d), box(3, 0.8, 26, y=2, c=K.g, e=0.7), both(lit(1.8, 19, 36, 6, K.g))]


def co_core(K, R):
    return [cyl(28, 5, c=K.d, r2=24), sph(12, y=12, c=K.g, e=0.35), tor(17, 2.4, y=12, c=K.a), around(8, 21, lambda x, z, a: at(fin(26, 14, 5, 0, 0, 0, K.c if int(a) % 90 else K.b, sweep=6, t=2.4), x, z, rot=a)), around(4, 17, lambda x, z, a: beam(x * 1.3, 4, z * 1.3, x * 0.7, 20, z * 0.7, 2, K.l), 22)]


def co_node(K, R):
    return [cyl(8, 3, c=K.b, seg=8), sph(4, y=5, c=K.g, e=0.7), around(4, 7, lambda x, z, a: at(fin(8, 6, 2, 0, 0, 0, K.c, sweep=2, t=1.4), x, z, rot=a), 45)]


def co_cable(K, R):
    return [can(3, 22, 0, 3, 0, K.b, seg=8), row(5, 4.6, lambda z, i: tor(3.8, 0.9, 0, 3, z, K.a if i % 2 else K.c, pitch=90, seg=8)), box(1.2, 0.8, 20, y=6, c=K.g, e=0.8)]


# ---------------------------------------------------------------------------------------------------- v6: Vael's clouds
def _bag(K, l, w, h, x, y, z, c, rot=0):
    return at([hul(l, w, h, 0, y, 0, c, shape="cigar"), box(w * 0.12, 0.8, l * 0.8, y=y + h * 0.48, c=K.d)], x, z, rot=rot)


def v6_skiff(K, R):
    return [_bag(K, 38, 15, 11, 0, 14, 0, K.l), both(leaf(13, 13, 5, 5, 13, 7, K.a, sweep=6, drop=2)), hul(16, 6, 5, 0, 6, 1, K.b, shape="tear"), box(12, 1, 6, y=13, z=17, c=K.a), box(1, 9, 7, y=13, z=17, c=K.a), lit(1.4, y=8, z=-17, c=K.g)]


def v6_buoy(K, R):
    return [sph(0, y=22, c=K.l, rx=14, ry=12), tor(14.2, 1, y=22, c=K.a), around(3, 1, lambda x, z, a: beam(x * 12, 20, z * 12, x * 20, 4, z * 20, 0.8, K.d)), around(3, 20, lambda x, z, a: cyl(3.6, 4, x, 1, z, K.b, seg=8)), cyl(4, 3, y=33, c=K.c, seg=8), K.top(37.4)]


def v6_aerostat(K, R):
    return [_bag(K, 44, 15, 13, -8, 18, 0, K.l), _bag(K, 44, 15, 13, 8, 18, 0, K.c), box(16, 5, 14, y=5, c=K.b), box(28, 1.2, 7, y=22, z=16, c=K.a), both(box(1.2, 9, 7, 13, 22, 16, K.a)), row(3, 8, lambda z, i: box(20, 1, 1.4, 0, 25, z, K.d)), lit(1.4, y=9, z=-9, c=K.g)]


def v6_scoop(K, R):
    return [con(9, 34, 0, 13, -10, K.c, r2=20), tor(20, 1.8, 0, 13, -27, K.a, pitch=90), can(9.4, 18, 0, 13, 14, K.l), both(_bag(K, 40, 11, 10, 21, 20, 4, K.b)), box(40, 2, 5, y=19, z=2, c=K.d), cyl(5, 0.8, y=22, z=14, c=K.g, e=0.5, seg=8), row(3, 6, lambda z, i: tor(9.8, 0.8, 0, 13, z + 13, K.d, pitch=90))]


def v6_dock(K, R):
    return [tor(23, 4, y=12, c=K.c), around(3, 23, lambda x, z, a: [sph(8, x, 16, z, K.l), box(5, 7, 5, x, 4, z, K.d, rot=a)]), around(3, 13, lambda x, z, a: box(3, 1.6, 20, x, 11, z, K.b, rot=a), 60), cyl(8, 4, y=9, c=K.a, seg=8), cyl(5.4, 0.8, y=13, c=K.g, e=0.6, seg=8), around(6, 27, lambda x, z, a: lit(1.2, x, 13, z, K.g), 30)]


def v6_tanker(K, R):
    return [_bag(K, 58, 18, 15, 0, 20, 0, K.c), row(3, 14, lambda z, i: both(sph(6.6, 12.6, 12, z - 2, K.l if i % 2 else K.b))), box(30, 2, 42, y=9, z=-2, c=K.d), box(9, 6, 12, y=3, z=-20, c=K.b), box(26, 1.2, 8, y=20, z=26, c=K.a), box(1.4, 12, 9, y=20, z=26, c=K.a), lit(1.6, y=14, z=-28, c=K.g)]


def v6_trawler(K, R):
    return [_bag(K, 40, 16, 12, 0, 20, -6, K.l), both(beam(5, 14, 0, 27, 12, 4, 1.8, K.d)), both(plt([(3, 6), (26, 5), (17, 27), (3, 22)], 0.7, y=10, c=K.b, s="plain")), row(3, 6, lambda z, i: both(box(18, 0.8, 0.8, 13, 10.4, z + 13, K.a, rot=8))), box(8, 5, 12, y=7, z=-6, c=K.c), lit(1.4, y=12, z=-25, c=K.g)]


def v6_floatcrane(K, R):
    return [both(sph(0, 17, 20, 12, K.l, rx=11, ry=10, rz=14)), box(42, 3, 12, y=8, z=12, c=K.d), cyl(7, 7, y=10, z=10, c=K.b, seg=8), beam(0, 16, 14, 0, 24, -28, 3, K.a), beam(0, 30, 10, 0, 24, -26, 0.8, K.d), cyl(0.5, 16, y=8, z=-26, c=K.d, seg=5), box(8, 6, 8, y=2, z=-26, c=K.c, rot=15), box(1.6, 14, 2, y=16, z=10, c=K.a)]


def v6_boat(K, R):
    return [_bag(K, 20, 8, 7, 0, 8, 0, K.l), hul(12, 4, 3, 0, 3, 0, K.b, shape="tear"), box(10, 0.8, 3, y=8, z=8, c=K.a), box(1, 5, 3.4, y=8, z=8, c=K.a), lit(1, y=5, z=-7, c=K.g)]


def v6_float(K, R):
    return [sph(5.4, y=10, c=K.a), cyl(0.7, 6, c=K.d, seg=5), spinning(around(3, 7, lambda x, z, a: box(4.4, 0.9, 7, x, 16, z, K.l, rot=a + 20)), 90), lit(1.3, y=17, c=K.g), cyl(5, 1.6, c=K.b, seg=8)]


def v6_drift(K, R):
    return [sph(0, y=6, c=K.b, rx=6, ry=5, rz=9), around(3, 6, lambda x, z, a: beam(x, 5, z + 4, x * 1.3, 1, z + 9, 0.9, K.d)), tor(6.4, 0.8, y=6, z=-1, c=K.l, pitch=90), lit(1.5, y=11, z=-3, c=K.g)]


def v6_smallbuoy(K, R):
    return [around(3, 5.6, lambda x, z, a: sph(4, x, 7, z, [K.l, K.a, K.b][int(a) // 120])), cyl(1, 9, c=K.d, seg=5), lit(1.6, y=12, c=K.w)]


def v6_cluster(K, R):
    return [around(6, 1, lambda x, z, a: cry(4.4, 24 - int(a) % 7 * 2, x * 9, 9, z * 9, K.b if int(a) % 120 else "#8ff0ff", 0.15, seg=6, pitch=52, rot=a)), cry(5.4, 30, y=14, c="#8ff0ff", e=0.3, seg=6, pitch=88), tor(17, 1.4, y=2, c=K.c), sph(0, c=K.d, rx=11, ry=5)]


def v6_pod(K, R):
    return [around(3, 11, lambda x, z, a: [sph(0, x, 12, z, K.b, rx=8, ry=10, rz=8), sph(0, x, 21, z, K.g, 0.5, rx=3, ry=2, rz=3)]), around(6, 17, lambda x, z, a: beam(x * 1.3, 0, z * 1.3, x * 0.7, 9, z * 0.7, 1.6, K.d), 30), tor(12, 1.2, y=12, c=K.a)]


def v6_anemone(K, R):
    return [cyl(9, 14, c=K.b, r2=13), around(12, 1, lambda x, z, a: horn(1.6, 13, x * 16, 15, z * 16, K.l if int(a) % 60 else "#8ff0ff", 0.2, rot=a, pitch=14)), cyl(11, 1, y=14, c=mix(K.g, K.d, 0.4), e=0.4), sph(4, y=16, c=K.a)]


def v6_vent(K, R):
    return [around(5, 11, lambda x, z, a: [cyl(5, 10 + int(a) % 5 * 3, x, 0, z, K.c if int(a) % 144 else K.b), cyl(3.4, 0.8, x, 10 + int(a) % 5 * 3, z, "#8ff0ff", 0.6)]), cyl(5.4, 26, c=K.l), cyl(3.8, 0.8, y=26, c="#8ff0ff", e=0.7), cyl(20, 1.8, c=K.d)]


def v6_spire(K, R):
    return [sph(0, c=K.d, rx=16, ry=6), beam(-6, 0, 4, 2, 26, 0, 7, K.b), beam(2, 24, 0, -3, 42, -3, 4, K.b), beam(1, 16, 0, 16, 28, -6, 3.4, K.a), beam(-3, 14, 2, -17, 25, 9, 3.4, K.a), sph(3.4, 17, 29, -6, K.l), sph(3.4, -18, 26, 9, K.l), sph(3, -3, 43, -3, K.g, 1, seg=8), around(4, 17, lambda x, z, a: horn(2, 10, x, 3, z, K.b, rot=a, pitch=20), 45)]


def v6_mound(K, R):
    return [around(7, 1, lambda x, z, a: [cyl(6.4, 12 + int(a * 7) % 5 * 5, x * 18, 0, z * 18, K.b if int(a / 51) % 2 else K.c, r2=4.6), cyl(3.4, 0.8, x * 18, 12 + int(a * 7) % 5 * 5, z * 18, "#8ff0ff", 0.5)]), cyl(9, 34, c=K.l, r2=6), cyl(4.6, 1, y=34, c="#8ff0ff", e=0.7), sph(0, c=K.d, rx=28, ry=7)]


def v6_column(K, R):
    return [cyl(16, 3, c=K.d), row(5, 7, lambda y, i: [cyl(7, 5, 0, 17 + y, 0, K.c), cyl(10 - i % 2 * 1.6, 1.4, 0, 21 + y, 0, K.l)]), tor(20, 0.9, y=8, c="#8ff0ff", e=0.5), tor(16, 0.8, y=20, c="#8ff0ff", e=0.5), sph(4, y=40, c=K.a)]


def v6_eggs(K, R):
    return [around(5, 6, lambda x, z, a: sph(0, x, 4, z, "#8a7ab8" if int(a) % 144 else K.l, rx=3.4, ry=4.4, rz=3.4)), tor(9.6, 1.2, y=1, c=K.b, seg=9), lit(1.5, y=6, c="#8ff0ff")]


def v6_bulb(K, R):
    return [sph(0, y=9, c=K.b, rx=6, ry=5), cyl(1.4, 7, c=K.d, seg=6), tor(6.6, 0.8, y=9, c="#8ff0ff", e=0.6), around(3, 7, lambda x, z, a: beam(x * 1.3, 0, z * 1.3, 0, 6, 0, 0.8, K.l))]


def v6_spines(K, R):
    return [around(6, 6, lambda x, z, a: horn(1.4, 14, x, 6, z, K.b if int(a) % 120 else "#8ff0ff", 0.2, rot=a, pitch=52)), cyl(6, 2, c=K.d, seg=9), sph(3, y=3, c=K.a, seg=8)]
