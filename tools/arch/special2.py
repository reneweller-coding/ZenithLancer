"""What only one world has, part two's worlds (see special1.py)."""
from kit import *
from schemes import missile, spinning, legs


# ---------------------------------------------------------------------------------------------------- rs: the ash ring
def rs_mothdock(K, R):
    return [both(box(5, 12, 52, 26, 0, 0, K.d)), hul(50, 26, 15, 0, 7, 2, K.c, shape="wedge"), row(3, 14, lambda z, i: box(40, 1.2, 9, 0, 16, z, [K.b, "#7a7668", K.b][i], rot=[5, -4, 3][i], s="plain")), box(3, 2, 46, y=17, c=K.a), both(row(3, 16, lambda z, i: beam(26, 12, z, 14, 17, z, 1, K.l))), lit(1.4, 26, 14, -24, K.w)]


def rs_gantry(K, R):
    return [both(box(3, 2, 46, 18, 0, 0, K.d)), both(beam(20, 0, -8, 14, 26, -8, 2.6, K.l)), both(beam(20, 0, 8, 14, 26, 8, 2.6, K.l)), box(34, 3, 3, y=25, z=-8, c=K.a), box(34, 3, 3, y=25, z=8, c=K.a), hul(30, 13, 9, 0, 3, 2, K.b, shape="wedge"), box(8, 5, 12, 5, 28, 0, K.c), lit(1.3, 5, 34, 0, K.w)]


def rs_fuelfarm(K, R):
    return [row(4, 12.4, lambda x, i: [can(5.4, 34 - (i % 2) * 8, x, 6, 2, [K.c, K.b, K.l, K.c][i]), tor(5.8, 0.9, x, 6, -6, K.d, pitch=90), tor(5.8, 0.9, x, 6, 10, K.a, pitch=90)]), box(52, 2, 4, y=12, z=2, c=K.d), hul(18, 12, 8, 0, 1, -22, K.c, shape="wedge"), lit(1.3, 0, 7, -28, K.g)]


def rs_habitat(K, R):   # a hull laid keel up, its sides cut open for windows
    return [hul(58, 34, 26, 0, 1, 0, K.b, shape="wedge", belly=0.1), box(3, 3, 54, y=11, z=2, c=K.l), row(6, 8, lambda z, i: both(beam(17 + i * 0.4, 0, z + 4, 3, 12, z + 4, 1.6, K.d))), both(row(3, 11, lambda z, i: box(5, 1, 3, 11, 9, z + 6, K.g, 0.7, roll=-28))), box(12, 9, 8, y=0, z=28, c=K.c), cyl(1.6, 24, 8, 6, 16, K.a, seg=6)]


def rs_radar(K, R):   # a frigate's bridge set on end, its dish still on it
    return [hul(30, 18, 12, -4, 2, 6, K.c, shape="hammer"), box(13, 14, 11, -4, 4, 8, K.d, t=0.2), at(K.dish(13), -3, 6, 26), cyl(2, 10, -3, 16, 6, K.l, seg=6), beam(8, 0, -14, 14, 20, 4, 2, K.a), beam(-18, 0, -10, -10, 16, 2, 2, K.a), box(16, 2, 8, 12, 0, -14, K.b, rot=24)]


def rs_domes3(K, R):   # three thruster bells, mouth down
    return [around(3, 13, lambda x, z, a: [cyl(10.6, 12, x, 0, z, [K.c, K.b, K.l][int(a) // 120], r2=5), tor(9, 0.8, x, 4, z, K.d), cyl(3.4, 4, x, 12, z, K.a, seg=8)]), box(4, 3, 26, y=1, c=K.d, rot=30)]


# ---------------------------------------------------------------------------------------------------- po: Hesperos' pole
def po_auroramast(K, R):
    return [cyl(16, 5, c=K.b, seg=4, rot=45, r2=11), box(3, 46, 3, y=3, c=K.l, t=0.4), row(4, 8, lambda y, i: box(38 - i * 8, 1, 2, 0, 24 + y, 0, K.a if i % 2 else K.c, rot=45 + i * 90)), row(3, 8, lambda y, i: tor(8 - i * 2, 0.8, 0, 26 + y, 0, K.g, 0.7, seg=4)), legs(K, 4, 22, 1, 38, 0.8, 0, K.d), K.top(50)]


def po_heatvent(K, R):
    return [cyl(23, 5, c=K.l, seg=4, rot=45, r2=17), cyl(13, 9, y=3, c=K.c, seg=8, r2=9), cyl(7.6, 0.8, y=12, c=K.d, seg=8), row(3, 4.6, lambda x, i: box(1.6, 1, 12, x, 12.4, 0, K.g, 0.5)), around(4, 18, lambda x, z, a: cyl(4.4, 8, x, 0, z, K.a, seg=4, r2=1.4, rot=a), 0)]


def po_icebunker(K, R):
    return [cyl(33, 9, c=K.l, seg=4, rot=45, r2=22), cyl(20, 4, y=9, c=K.b, seg=4, rot=45), both(box(12, 1.4, 24, 6.6, 13, 0, K.c)), box(1.4, 1, 24, y=13.4, c=K.g, e=0.7), box(14, 9, 14, z=-22, c=K.d), box(10, 1, 1.4, y=9, z=-28, c=K.a), both(cyl(2, 18, 17, 6, 17, K.a, seg=5))]


def po_habitat(K, R):   # a ring of tents round the fire
    return [around(5, 19, lambda x, z, a: K.tent(12.4, 15 if int(a) % 144 else 19, x, z, K.c if int(a) % 144 else K.l, a + 45)[:3]), cyl(6, 2, c=K.d, seg=8), sph(3, y=3, c=K.g, e=0.8, seg=8), around(5, 11, lambda x, z, a: box(2, 1, 9, x, 0.4, z, K.b, rot=a), 36)]


def po_watertank(K, R):
    return [cyl(23, 7, c=K.b, seg=4, rot=45, r2=17), cyl(12, 14, y=6, c=K.l, seg=8), cyl(12.6, 7, y=20, c=K.a, seg=8, r2=1), around(4, 15, lambda x, z, a: beam(x * 1.2, 5, z * 1.2, x * 0.7, 20, z * 0.7, 1.4, K.d), 45), lit(1.4, y=28, c=K.g)]


# ---------------------------------------------------------------------------------------------------- cm: the cinder moons
def cm_seedsilo(K, R):
    return [around(6, 21, lambda x, z, a: [cyl(8.4, 7, x, 0, z, K.c, seg=9), cyl(6, 1.2, x, 7, z, K.a if int(a) % 120 else K.l, seg=9), box(8, 0.7, 1, x, 8.2, z, K.g, 0.8, rot=a)]), cyl(12, 13, c=K.l, seg=9, r2=9), dom(8, y=13, c=K.a, ry=4), around(6, 11, lambda x, z, a: box(2, 6, 7, x, 2, z, K.d, rot=a), 30), K.top(18)]


def cm_lander(K, R):   # it came down askew and stayed
    return [cyl(14, 14, 0, 4, 2, K.l, seg=8, roll=13), cyl(9, 6, 3.6, 17, 2, K.a, seg=8, roll=13), around(4, 14, lambda x, z, a: beam(x * 0.8, 9, z * 0.8 + 2, x * 1.8, 0.6, z * 1.8 + 2, 2, K.d), 20), around(4, 25.6, lambda x, z, a: cyl(3.6, 1.4, x, 0, z + 2, K.c, seg=8), 20), sph(0, c=K.b, rx=26, ry=3, rz=22, noise=0.2, s="rock"), box(9, 1, 13, -4, 3, -17, K.b, pitch=-22), lit(1.4, 6, 24, 2, K.w)]


def cm_frostcrown(K, R):
    return [cyl(15, 4, c=K.c, seg=9), around(9, 16, lambda x, z, a: cry(3.6, 20 + int(a) % 3 * 5, x, 8, z, K.a if int(a) % 80 else K.g, 0.12 if int(a) % 80 else 0.4, seg=5, pitch=64, rot=a)), cyl(8, 1, y=4, c=K.d, seg=9), sph(3.4, y=6, c=K.g, e=0.7)]


def cm_icebunker(K, R):
    return [around(9, 24, lambda x, z, a: sph(0, x, 0, z, K.c if int(a) % 120 else K.b, rx=11, ry=8, rz=6, rot=a, noise=0.22, s="rock")), cyl(18, 6, c=K.d, seg=9), dom(13, y=5, c=K.a, ry=6), around(3, 9, lambda x, z, a: box(1.4, 1, 10, x, 9, z, K.g, 0.7, rot=a)), box(11, 7, 9, z=-23, c=K.l), lit(1.3, 0, 8, -27, K.w)]


def cm_heatvent(K, R):
    return [around(3, 11, lambda x, z, a: [con(9, 13, x, 6, z, K.c, pitch=90, r2=5, noise=0.1), cyl(4.4, 0.8, x, 12.4, z, "#c0502c", 0.6)]), sph(0, c=K.b, rx=23, ry=4, rz=22, noise=0.24, s="rock"), box(30, 1.6, 2, y=9, c=K.l, rot=30), around(3, 20, lambda x, z, a: cyl(2.6, 5, x, 1, z, K.a, seg=6), 60)]


def cm_frostshard(K, R):
    return [cry(3.4, 20, y=7, c=K.a, e=0.2, seg=5, pitch=74, rot=20), cry(2.6, 14, 5, 4, 3, K.g, 0.4, seg=5, pitch=50, rot=110), cry(2.4, 13, -5, 4, 2, K.l, seg=5, pitch=46, rot=-120), sph(0, c=K.c, rx=8, ry=2.4, rz=7, noise=0.22, s="rock")]


# ---------------------------------------------------------------------------------------------------- kv, au: ledgers
def kv_ledgervault(K, R):
    return [cyl(29, 7, c=K.c), cyl(22, 5, y=7, c=K.d), K.lid(18, 12), tor(26, 1.6, y=7, c=K.l), around(8, 26, lambda x, z, a: cyl(2, 3, x, 7, z, K.a, seg=6), 22), box(13, 9, 12, z=-25, c=K.b), box(4, 1, 11, y=9, z=-25, c=K.g, e=0.7)]


def kv_filestacks(K, R):
    return [row(4, 11, lambda x, i: row(3, 13, lambda z, j: [box(9, 6 + (i * 5 + j * 3) % 4 * 4, 11, x, 0, z, [K.c, K.b, K.l][(i + j) % 3]), box(5, 0.6, 1.4, x, 6.2 + (i * 5 + j * 3) % 4 * 4, z - 3, K.a)])), box(1.4, 1, 40, y=0.6, c=K.g, e=0.7)]


def kv_lampcolumn(K, R):
    return [cyl(17, 3, c=K.d), cyl(5, 34, c=K.c, r2=3.4, seg=8), around(8, 1, lambda x, z, a: box(1.2, 1, 11, x * 11, 33, z * 11, K.l, rot=a)), tor(16.4, 1.2, y=33.6, c=K.a), around(8, 16.4, lambda x, z, a: lit(1.6, x, 35, z, K.g)), cyl(4.4, 3, y=34, c=K.g, e=0.6, seg=8)]


def kv_sealstone(K, R):
    return [cyl(9, 4, c=K.c, r2=8), cyl(6, 1, y=4, c=K.a, seg=8), box(1.6, 1, 8, y=5, c=K.d), box(3.4, 1, 3.4, y=5, c=K.d, rot=45), around(3, 10, lambda x, z, a: lit(1, x, 1.4, z, K.g))]


def kv_obelisk(K, R):   # a key set upright in its lock
    return [K.base(20), box(4, 36, 5, y=3, c=K.l), tor(8, 2.2, y=39, c=K.a), box(12, 3, 4, 7, 8, 0, K.l), box(9, 3, 4, 5.6, 14, 0, K.l), sph(2.4, y=39, c=K.g, e=1, seg=8), around(4, 17, lambda x, z, a: at(K.lamp(9), x, z), 45)]


def kv_radar(K, R):   # an ear like a great lid, ajar
    return [cyl(20, 6, c=K.c), cyl(17, 1, y=6, c=K.d), at([copy(p, pitch=30) for p in [cyl(18, 2.4, c=K.l), cyl(15, 3, c=K.b)]], 0, 3, 14), at(K.arm(22), 0, -4, 20, rot=90), cyl(3, 14, 0, 4, 14, K.a, seg=8), sph(2.4, 0, 22, -15, K.g, 1, seg=8)]


def au_ledgervault(K, R):
    return [box(52, 3, 52, c=K.b), box(44, 4, 44, y=2, c=K.c), box(30, 9, 30, y=6, c=K.d), cyl(18.5, 7, y=15, c=K.l, seg=4, rot=45, r2=4), around(4, 19, lambda x, z, a: [cyl(2, 10, x, 6, z, K.l, seg=8), sph(2, x, 17, z, K.a, seg=8)], 45), box(12, 1, 3, y=6.2, z=-19, c=K.a), box(7, 1, 1.4, y=6.4, z=-15.6, c=K.g, e=0.8), cyl(3, 1.4, y=22, c=K.a, seg=8)]


def au_lampcolumn(K, R):
    return [box(28, 2, 28, c=K.b), box(20, 2, 20, y=2, c=K.c), cyl(4, 34, y=2, c=K.l, r2=3, seg=10), both(box(18, 1.6, 2.4, 10, 34, 0, K.c)), both(box(1.2, 5, 1.2, 18, 30, 0, K.d)), both(sph(3, 18, 28, 0, K.g, 0.9, seg=8)), box(8, 3, 8, y=36, c=K.c), sph(2.8, y=41, c=K.a, seg=8), both(box(3, 7, 10, 12, 0, 0, K.l))]


def au_sealstone(K, R):
    return [box(18, 1.6, 18, c=K.b), box(12, 4, 12, y=1.6, c=K.c), cyl(5, 1, y=5.6, c=K.a, seg=10), box(6, 0.6, 1.2, y=6.6, c=K.l), box(1.2, 0.6, 6, y=6.6, c=K.l)]


def au_sealpillar(K, R):
    return [box(34, 2, 34, c=K.b), box(24, 2, 24, y=2, c=K.c), box(11, 30, 11, y=4, c=K.l, t=0.2), box(12, 3, 12, y=34, c=K.c), cyl(4.6, 1.4, y=37, c=K.a, seg=10), around(4, 6, lambda x, z, a: box(5, 9, 0.8, x, 16, z, K.a, rot=a)), around(4, 18.4, lambda x, z, a: [box(4, 6, 4, x, 2, z, K.d), lit(1.3, x, 9, z, K.g)], 45)]


def au_scalemonument(K, R):
    return [box(30, 2.4, 20, c=K.b), cyl(3, 34, y=2, c=K.l, seg=8, r2=2), box(42, 2, 3, y=34, c=K.c, roll=7), both(row(3, 1, lambda q, i: beam(19, 32, 0, 19 + q * 6, 18, abs(q) * 5 - 3, 0.6, K.d))), cyl(8, 2, 19, 19, 0, K.a, r2=9), cyl(8, 2, -19, 14, 0, K.l, r2=9), box(6, 6, 6, 19, 21, 0, K.d), sph(2.6, y=38, c=K.a, seg=8), lit(1.4, 0, 4, -9, K.g)]


def au_benchhall(K, R):
    return [box(56, 2, 46, c=K.b), around(7, 21, lambda x, z, a: box(12, 9, 7, x, 2, z + 5, K.c if int(a) % 30 == 0 else K.d, rot=a), -96, 192), row(3, 5.4, lambda z, i: around(5, 9 + i * 0.01, lambda x, q, a: box(5, 1.4, 2, x * (0.7 + i * 0.28), 2, q * (0.7 + i * 0.28) + 6, K.l, rot=a), -80, 160)), box(16, 7, 6, y=2, z=17, c=K.l), box(6, 11, 5, y=2, z=20, c=K.a), both(cyl(2.6, 14, 24, 2, -18, K.l, seg=8)), box(10, 0.7, 12, y=2.2, z=-17, c=K.a)]


# ---------------------------------------------------------------------------------------------------- gh: the gate harbour
def gh_scaffoldtower(K, R):
    return [row(4, 1, lambda q, i: [K.poles(20, 20, 10) if i == 0 else None, box(24 - i * 4, 1.2, 24 - i * 4, 0, 9 + i * 9, 0, [K.d, K.c, K.l, K.a][i], rot=i * 6)]), both(box(1.4, 38, 1.4, 7, 0, 7, K.l)), both(box(1.4, 38, 1.4, 7, 0, -7, K.l)), beam(-16, 0, 14, -2, 18, -8, 3, K.b), at(K.cargo(9), 14, 14), box(12, 0.8, 6, 6, 37, -4, K.a, rot=12, pitch=12), lit(1.4, 0, 40, 0, K.g)]


def gh_cargostack(K, R):
    return [box(16, 8, 38, -13, 0, 2, K.a), box(16, 8, 34, 5, 0, -2, K.b), box(38, 8, 14, -2, 8, 8, K.c, rot=-5), box(34, 8, 13, 2, 16, -4, "#8a5a8a", rot=9), box(11, 7, 18, 18, 0, 8, "#5a7a4a", rot=14), box(12, 1, 12, -10, 16.4, 8, K.l, pitch=9), lit(1.3, -20, 9, -14, K.g)]


def gh_shopfront(K, R):
    return [box(48, 11, 24, z=8, c=K.c), box(46, 1, 22, y=11, z=8, c=K.d), row(6, 7.8, lambda x, i: box(7, 0.8, 13, x, 9.6, -9, K.a if i % 2 else K.l, pitch=-18)), box(26, 6, 3, y=13, z=-1, c="#30505a", pitch=-24), box(20, 1, 1.4, y=17, z=-3, c=K.g, e=0.9), row(4, 10, lambda x, i: at(K.cargo(7), x, -20, rot=i * 25)), box(12, 7, 12, 14, 11, 12, K.b, rot=8), both(box(1.2, 10, 1.2, 22, 0, -15, K.l)), cyl(3, 9, -16, 11, 12, K.l, seg=8)]


def gh_gantry(K, R):
    return [at(K.poles(6, 40, 24), 18), at(K.poles(6, 40, 24), -18), both(box(8, 1.4, 44, 18, 23, 0, K.c)), row(2, 22, lambda z, i: box(44, 2.4, 2.4, 0, 25, z, K.a)), box(10, 6, 10, -4, 27, 4, K.b, rot=6), cyl(0.6, 16, -4, 9, 4, K.d, seg=5), box(16, 8, 9, -4, 1, 4, K.a, rot=18), at(K.cargo(9), 6, -14)]


def gh_fuelfarm(K, R):
    return [at(K.tank(13), -14, -8), at(K.tank(12), 15, 6, rot=90), can(7, 26, -12, 7, 16, K.l, rot=90), K.poles(50, 40, 14), box(50, 1.2, 1.2, y=14, z=20, c=K.l), box(50, 1.2, 1.2, y=14, z=-20, c=K.a), box(18, 0.8, 9, 14, 12, -18, K.a, pitch=-10), lit(1.4, 14, 11, -24, K.g)]


def gh_habitat(K, R):   # three crates of a freighter on top of each other, stairs, awnings
    return [box(20, 10, 46, -14, 0, 0, K.b), box(20, 10, 42, 13, 0, 3, K.c), box(48, 10, 17, 0, 10, 10, K.a, rot=4), box(42, 9, 15, 2, 10, -10, K.c, rot=-5), box(24, 8, 18, -4, 20, 4, K.b, rot=12), beam(26, 0, -20, 24, 10, 0, 3, K.l), row(3, 11, lambda z, i: box(8, 0.8, 8, -26, 9, z - 4, [K.a, K.l, K.a][i], roll=14)), at(K.mast(20), -8, 6, 28), lit(1.4, 4, 19.6, -18, K.g), lit(1.4, 14, 11, 24, K.g)]


# ---------------------------------------------------------------------------------------------------- the worlds without sights of their own
def ri_radar(K, R):   # a comb of nineteen small ears
    return [around(6, 19, lambda x, z, a: [cyl(6, 2, x, 9 - z * 0.16, z, K.l if int(a) % 120 else K.c, seg=6, rot=30, pitch=9), cyl(1.2, 9, x, 0, z, K.d, seg=6)], 30), around(6, 11, lambda x, z, a: cyl(6, 2, x, 9 - z * 0.16, z, K.b, seg=6, rot=30, pitch=9), 0), cyl(6, 2, y=9, c=K.a, seg=6, rot=30, pitch=9), cyl(4, 9, c=K.d, seg=6), lit(1.6, y=13, c=K.g)]


def ri_habitat(K, R):   # the comb: seven cells, no two of a height
    return [K.cell(10, 16, 0, 0, K.c, K.d), around(6, 17.6, lambda x, z, a: K.cell(10, [7, 12, 9, 15, 6, 11][int(a) // 60], x, z, [K.c, K.b, K.d][int(a) // 60 % 3], K.l if int(a) % 120 else K.d)), around(3, 17.6, lambda x, z, a: lit(1.5, x, [13, 16, 12][int(a) // 120], z, K.g), 60), K.top(18, 1.4)]


def ri_shuttle(K, R):
    return [cyl(27, 1.6, c=K.d, seg=6, rot=30), around(6, 24, lambda x, z, a: lit(1.1, x, 2, z, K.g)), hul(44, 17, 9, 0, 6, 0, K.l, shape="hex"), both(cyl(8, 3, 15, 4, 8, K.b, seg=6, rot=30)), cyl(6, 2, y=10, z=4, c=K.a, seg=6, rot=30), box(9, 1, 5, y=10, z=-13, c=K.g, e=0.4), both(box(3, 7, 9, 6, 6, 18, K.c))]


def ri_antennas(K, R):
    return [around(6, 15, lambda x, z, a: [cyl(1.4, 14 + int(a) // 60 * 4, x, 0, z, K.l, seg=6), cyl(4.4, 1.2, x, 14 + int(a) // 60 * 4, z, K.a if int(a) % 120 else K.b, seg=6, rot=30)]), around(6, 15, lambda x, z, a: beam(x, 3, z, x * 0.2, 3, z * 0.2, 1, K.d)), cyl(6, 7, c=K.c, seg=6, rot=30), lit(1.4, y=8, c=K.g)]


def hc_habitat(K, R):   # terraces round a stair, vaults on each
    return [box(56, 7, 50, z=2, c=K.d), box(44, 7, 36, y=7, z=8, c=K.b), box(28, 7, 22, y=14, z=14, c=K.l), row(4, 13, lambda x, i: can(5.4, 13, x, 7, -16, K.c, seg=12)), row(3, 13, lambda x, i: can(5, 11, x, 14, -5, K.a, seg=12)), row(2, 13, lambda x, i: can(5, 13, x, 21, 14, K.c, seg=12)), row(4, 13, lambda x, i: box(5, 3, 0.8, x, 7, -22.6, K.g, 0.9)), box(6, 10, 26, y=0, z=-10, c=K.l, pitch=-14)]


def hc_watertank(K, R):   # a cistern under nine small domes
    return [box(42, 6, 42, c=K.b), box(36, 1, 36, y=6, c=K.d), row(3, 12.6, lambda x, i: row(3, 12.6, lambda z, j: dom(5.6, x, 6.6, z, K.a if (i + j) % 2 else K.l, ry=4.4))), box(8, 16, 8, 18, 0, 18, K.c), dom(4, 18, 16, 18, K.a, ry=4), lit(1.3, 0, 7.6, -20, K.g)]


def hc_warehouse(K, R):
    return [row(4, 13, lambda x, i: can(6.6, 44, x, 5, 4, K.b if i % 2 else K.c, seg=14)), box(54, 5, 46, z=4, c=K.d), box(54, 6, 7, z=-22, c=K.l), row(4, 13, lambda x, i: [cyl(1.4, 7, x - 6, 0, -26, K.d, seg=6), box(6, 4, 0.8, x, 5.4, -18.6, K.g, 0.7)]), box(46, 1, 1.6, y=12, z=6, c=K.a)]


def hc_obelisk(K, R):   # an arch of terracotta one walks through
    return [box(42, 2, 16, c=K.b), both(box(11, 26, 12, 14, 2, 0, K.c, t=0.12)), can(14, 11.6, 0, 26, 0, K.b, seg=16), can(8, 12.4, 0, 25, 0, K.d, seg=14), both(can(4, 11, 14, 28, 0, K.a, seg=10)), box(9, 1, 3, y=39.6, c=K.g, e=0.7), both(at(K.lamp(9), 16, -13))]


def hd_habitat(K, R):   # a sunken court, all of it under one shade that is opened by the slat
    return [box(54, 4, 54, c=K.d), box(40, 1, 40, y=4, c="#2a1c14"), around(4, 19, lambda x, z, a: box(20, 7, 11, x, 2, z, K.b, rot=a), 0), row(9, 5.8, lambda z, i: box(54, 0.8, 3, 0, 13, z, K.l if i % 2 else K.c, pitch=(i - 4) * 6)), both(box(1.6, 13, 52, 26, 0, 0, K.d)), row(3, 12, lambda x, i: lit(1.4, x, 6, 0, K.g))]


def hd_radar(K, R):   # a sundial that listens
    return [cyl(23, 2, c=K.b), around(12, 19, lambda x, z, a: box(2, 1, 6, x, 2, z, K.l if int(a) % 90 else K.a, rot=a)), at(fin(26, 26, 3, 0, 0, -13, K.c, sweep=20, t=3), rot=20), cyl(5, 3, y=2, c=K.d), at(K.dish(8), 9, 9, 12), cyl(1.6, 10, 9, 0, 9, K.d, seg=6)]


def hd_turbine(K, R):   # a mill of slats lying on its side
    return [box(40, 3, 10, c=K.d), both(box(3, 18, 12, 21, 0, 0, K.b)), around(8, 1, lambda x, z, a: box(38, 1, 9, 0, 14.5 - z * 8, x * 8, K.l if int(a) % 90 else K.c, pitch=a)), can(2.4, 42, 0, 15, 0, K.a, rot=90, seg=8), at(K.hut(6, 8), 0, 17), lit(1.3, 21, 19, 0, K.w)]


def hd_shuttle(K, R):
    return [box(52, 1.6, 40, c=K.d), hul(46, 14, 8, 0, 6, 0, K.c, shape="needle"), row(6, 5, lambda z, i: both(box(16 - i * 1.6, 0.8, 3.4, 13 - i * 0.8, 6, 12 - z, K.l if i % 2 else K.a, roll=-6))), box(5, 1, 9, y=10, z=-10, c=K.g, e=0.35), both(box(1.4, 9, 7, 5, 6, 18, K.b))]


def hn_habitat(K, R):   # a town wall with five towers, a lamp in the court
    return [around(5, 21, lambda x, z, a: K.tower(8.6, 14 if int(a) % 144 else 20, x, z, K.b if int(a) % 144 else K.a)), around(5, 17.6, lambda x, z, a: box(18, 8, 3.4, x, 0, z, K.c, rot=a), 36), cyl(14, 1, c=K.d), at(K.lamp(13), 0, 0, 1)]


def hn_radar(K, R):   # a witch's hat that turns its brim
    return [K.tower(11, 12, 0, 0), spinning([cyl(21, 1.2, y=17, c=K.l, seg=9), around(3, 13, lambda x, z, a: box(2, 1.4, 15, x, 18, z, K.a, rot=a)), cyl(9, 12, y=17, c=K.b, r2=0.8, seg=10), lit(1.6, 0, 19, -19, K.g)], 26)]


def hn_warehouse(K, R):
    return [box(50, 9, 26, z=6, c=K.c), row(3, 17, lambda x, i: [cyl(9, 5, x, 9, 6, K.l, seg=10), cyl(9.6, 0.8, x, 13, 6, K.g, 0.7), cyl(9, 11, x, 14, 6, K.b, r2=0.8, seg=10)]), both(K.tower(6, 12, 20, -16)), box(28, 5, 9, z=-14, c=K.d), box(24, 1, 1.6, y=5, z=-16, c=K.a)]


def hn_obelisk(K, R):   # a bell under its own roof
    return [cyl(20, 2, c=K.d), around(4, 13, lambda x, z, a: cyl(2, 20, x, 2, z, K.l, seg=8), 45), cyl(18, 12, y=22, c=K.b, r2=1, seg=8), cyl(6, 9, y=8, c=K.a, r2=3), tor(6, 1, y=9, c=K.l), sph(2, y=35, c=K.g, e=1, seg=8), around(4, 19, lambda x, z, a: lit(1.4, x, 4, z, K.g))]


def dw_habitat(K, R):   # four hulls nose to nose at one mooring
    return [around(4, 15, lambda x, z, a: [hul(27, 15, 15, x, 7, z, [K.c, K.b, K.l, K.b][int(a) // 90], shape="tear", rot=a + 180), box(1.4, 8, 7, x * 1.7, 8, z * 1.7, K.a, rot=a)], 45), cyl(5, 18, c=K.d, seg=8), tor(8, 1.2, y=12, c=K.a), lit(1.8, y=19, c=K.g), around(4, 26, lambda x, z, a: beam(x * 0.4, 14, z * 0.4, x, 0, z, 0.8, K.l), 0)]


def dw_radar(K, R):   # a kite with a listening keel
    return [K.base(12), beam(0, 3, 6, 0, 24, 0, 1.2, K.d), plt([(0, -23), (20, 2), (0, 20), (-20, 2)], 1.2, y=24, c=K.a, pitch=9), box(1.6, 1.4, 42, y=25.4, c=K.l, pitch=9), box(38, 1.4, 1.6, y=25.6, z=2, c=K.l), hul(20, 7, 6, 0, 28, 0, K.c, shape="tear"), row(3, 5, lambda z, i: box(6 - i, 0.8, 2, 0, 22, z + 23, K.b)), lit(1.5, 0, 31, -8, K.g)]


def dw_trawler(K, R):
    return [hul(56, 20, 18, 0, 10, 0, K.c, shape="tear"), hul(30, 9, 9, 0, 18, -4, K.l, shape="tear"), both(beam(8, 12, 4, 27, 8, 16, 1.6, K.l)), both(plt([(6, 14), (27, 13), (21, 27), (8, 28)], 0.7, y=7, c=K.d, s="plain")), box(1.6, 14, 10, y=10, z=24, c=K.a), box(24, 1.4, 6, y=9, z=24, c=K.a), lit(1.6, 0, 16, -23, K.g)]


def dw_floatcrane(K, R):
    return [both(hul(48, 11, 11, 16, 5, 2, K.b, shape="tear")), box(36, 3, 14, y=9, z=4, c=K.d), hul(18, 9, 9, 0, 14, 6, K.l, shape="tear"), beam(0, 17, 4, 0, 27, -28, 2.4, K.a), beam(0, 26, 12, 0, 27, -26, 0.8, K.d), beam(0, 14, 12, 0, 27, 12, 1.6, K.d), hul(9, 7, 6, 0, 8, -27, K.c, shape="tear"), cyl(0.5, 17, 0, 10, -27, K.d, seg=5)]


def dw_smallbuoy(K, R):
    return [hul(19, 8, 8, 0, 5, 0, K.a, shape="tear"), box(1, 5, 5, y=5, z=8, c=K.l), box(11, 0.8, 3, y=5, z=8, c=K.l), lit(1.6, 0, 10, -3, K.g)]


def dw_spinarms(K, R):   # a wreath of small hulls chasing each other
    return [K.base(11), cyl(2.4, 15, c=K.d, seg=8), spinning([around(6, 17, lambda x, z, a: hul(15, 6, 6, x, 16, z, K.c if int(a) % 120 else K.a, shape="tear", rot=a + 90)), tor(17, 0.9, y=15, c=K.l), around(3, 8.5, lambda x, z, a: box(1.2, 1, 17, x, 15, z, K.d, rot=a))], 36), lit(1.8, y=17, c=K.g)]


def fg_habitat(K, R):   # wheels in mesh: sleepers in the small ones, the furnace in the big one
    return [K.cog(18, 12, -9, 6, 10, K.c), K.cog(12, 9, 17, 12, 8, K.b), K.cog(11, 15, 12, -17, 8, K.c), cyl(5, 8, -16, 0, -18, K.d, seg=9), cyl(2.6, 26, -16, 0, -18, K.l, seg=8), cyl(1.8, 1, -16, 26, -18, K.g, 1, seg=8)]


def fg_radar(K, R):
    return [K.cog(20, 6, 0, 0, 12, K.b), cyl(4, 12, y=6, c=K.d, seg=8), spinning([at(K.dish(13), 0, 0, 24), at(K.arm(34), 0, 8, 18)], 24)]


def fg_warehouse(K, R):   # a hall of ribs and glowing gaps
    return [box(50, 8, 44, c=K.d), row(6, 8.4, lambda x, i: box(5.6, 9, 46, x, 6, 0, K.c if i % 2 else K.b, t=0.3)), row(5, 8.4, lambda x, i: box(1.2, 0.8, 38, x, 8.4, 0, K.g, 0.7)), both(cyl(5, 22, 22, 0, 22, K.l, r2=3.4, seg=9)), box(18, 6, 8, z=-24, c=K.l), box(12, 1, 5, y=6, z=-25, c=K.a)]


def fg_obelisk(K, R):   # a hammer raised over its anvil
    return [K.cog(21, 4, 0, 0, 12, K.d), box(12, 8, 18, y=4, c=K.l, t=0.2), both(box(3, 34, 5, 11, 4, 0, K.c)), box(27, 4, 6, y=36, c=K.a), box(15, 9, 13, y=26, c=K.b), cyl(3, 8, y=28, c=K.d, seg=8), box(10, 1, 15, y=12, c=K.g, e=0.8)]


def bg_habitat(K, R):   # a burst star of black blades
    return [around(6, 13, lambda x, z, a: K.blade(11, 20 + int(a) % 7 * 2, 27, x, z, a + 90, -34, [K.c, K.l, K.d][int(a) // 60 % 3])), cyl(9, 8, c=K.d, seg=5), cyl(5, 1, y=8, c=K.g, e=0.7, seg=5), lit(1.6, 0, 14, 0, K.w)]


def bg_warehouse(K, R):
    return [row(5, 10, lambda x, i: K.blade(8, 15 + (i * 7) % 11, 46 - abs(i - 2) * 9, x, 0, 4 - i * 2, 20 if i % 2 else -20, [K.c, K.d, K.l][i % 3])), box(48, 3, 30, c=K.d, rot=4), row(4, 10, lambda x, i: lit(1.3, x, 5, -17 + i % 2 * 30, K.w))]


def bg_radar(K, R):   # a shard hung over a slit in the ground
    return [K.base(20), box(2, 1, 30, y=3.4, c=K.g, e=0.9, rot=20), legs(K, 3, 21, 9, 20, 1.6, 20), cry(8, 40, y=22, c=K.l, seg=5, rot=20, pitch=8), tor(11, 0.9, y=20, c=K.a, e=0.3, seg=5), lit(1.6, 0, 27, 0, K.w)]


def bg_watertank(K, R):
    return [around(5, 14, lambda x, z, a: K.blade(9, 17, 17, x, z, a, 0, K.c if int(a) % 144 else K.l)), cyl(13, 7, c=K.d, seg=5), cyl(11, 0.8, y=7, c=K.w, e=0.25, seg=5), around(5, 21, lambda x, z, a: cry(2.4, 12, x, 4, z, K.a, 0.3, seg=4, pitch=60, rot=a), 36)]


def ar_habitat(K, R):   # shelves round a well, one leaf pulled out
    return [box(54, 2.4, 54, c=K.d), around(4, 1, lambda x, z, a: at(row(4, 5.4, lambda q, i: box(3.4, 15 - i * 2.4, 24 - i * 2, q + 16, 2, 0, [K.c, K.l, K.b, K.c][i])), rot=a)), box(3.4, 18, 14, 0, 2, -22, K.a), cyl(8, 3, y=2, c=K.b, seg=8), cyl(6, 1, y=5, c=K.g, e=0.5, seg=8), K.top(21, 1.2, z=-22)]


def ar_radar(K, R):   # a fan of leaves opened to the sky
    return [K.base(15), around(9, 13, lambda x, z, a: box(1.4, 20, 19, x, 6, z, K.l if int(a + 80) % 40 else K.c, rot=a, pitch=-20), -80, 160), cyl(4, 14, 0, 2, 6, K.d, seg=8), sph(3, 0, 18, 6, K.g, 0.7, seg=8), box(34, 2, 3, y=2, z=9, c=K.a)]


def ar_obelisk(K, R):   # one leaf taller than all, a seam of gold through it
    return [box(40, 2, 24, c=K.b), box(30, 2, 18, y=2, c=K.d), both(box(5, 40, 14, 3.6, 4, 0, K.c, t=0.12)), box(1.4, 38, 12, y=4, c=K.g, e=0.7), both(row(3, 5, lambda x, i: box(3, 16 - i * 4, 12, 15 + x, 2, 0, K.l if i % 2 else K.b))), K.top(45)]


def ar_warehouse(K, R):   # two rows of files with a rail between them
    return [box(56, 2, 48, c=K.d), both(row(7, 6.6, lambda z, i: box(20, 10 + (i * 5) % 4 * 2.4, 4.6, 16, 2, z, [K.c, K.b, K.l][i % 3]))), box(3, 1, 46, y=2, c=K.g, e=0.6), box(16, 14, 5, y=2, z=-8, c=K.a), box(12, 3, 7, y=16, z=-8, c=K.l), lit(1.3, 0, 20, -8, K.w)]


def ga_habitat(K, R):   # a rosette: a flower within a flower
    return [K.bloom(29, 7, 6, K.c, K.l, 0.4), K.bloom(17, 6, 13, K.l, K.a, 0.44, 20), sph(5, y=17, c=K.g, e=0.5), around(7, 26, lambda x, z, a: sph(2, x, 2, z, K.b, seg=8), 25)]


def ga_obelisk(K, R):   # three stems wound about each other
    return [K.base(20), around(3, 1, lambda x, z, a: [beam(x * 8, 2, z * 8, -z * 5, 18, x * 5, 2.6, K.b), beam(-z * 5, 18, x * 5, -x * 4, 36, -z * 4, 2, K.b), sph(0, -x * 9, 28, -z * 9, K.l, rx=3, ry=1, rz=7, rot=a)]), at(K.bloom(11, 5, 0, K.c, K.l, 0.44), y=37), sph(3, y=40, c=K.g, e=0.9, seg=8)]


def ga_radar(K, R):   # a morning glory
    return [cyl(3.4, 16, c=K.b, r2=2, seg=8), con(19, 14, 0, 22, 0, K.c, pitch=-64, r2=3), tor(18, 1.4, 0, 28.6, 3, K.l, pitch=26), cyl(12, 1, 0, 28.4, 3.4, K.d, pitch=26), around(5, 12, lambda x, z, a: box(1.6, 1, 11, x, 29.4 - z * 0.45, z * 0.9 + 3, K.l, rot=a, pitch=20 if abs(z) > 6 else 0)), around(3, 1, lambda x, z, a: beam(x * 20, 0, z * 20, x * 3, 10, z * 3, 1.8, K.b), 60), beam(0, 18, 0, 0, 36, -14, 1.2, K.a), lit(1.8, 0, 37, -14, K.g)]


def ga_watertank(K, R):   # a pitcher plant
    return [around(3, 12, lambda x, z, a: [sph(0, x, 8, z, [K.c, K.b, K.l][int(a) // 120], rx=9, ry=9, rz=11, rot=a), tor(5, 1.6, x * 0.8, 16, z * 0.8, K.a), cyl(4, 0.8, x * 0.8, 15.4, z * 0.8, "#3a6a8a", 0.2)]), cyl(5, 8, c=K.b, seg=8), around(3, 21, lambda x, z, a: sph(0, x, 2, z, K.b, rx=4, ry=1.4, rz=6, rot=a), 60)]


def nc_habitat(K, R):   # an armillary with houses for planets
    return [cyl(12, 3, c=K.d), sph(11, y=15, c=K.c), tor(18, 1.8, y=15, c=K.l, pitch=12), tor(26, 1.5, y=15, c=K.a, pitch=-8, roll=6), around(3, 18, lambda x, z, a: sph(5, x, 15 - z * 0.2, z, K.b)), around(4, 26, lambda x, z, a: sph(3.4, x, 15 + z * 0.14, z, K.l), 30), box(3, 1, 14, y=25.6, c=K.g, e=0.8), around(4, 25, lambda x, z, a: beam(x, 0, z, x * 0.9, 13, z * 0.9, 1.2, K.d), 75)]


def nc_radar(K, R):
    return [cyl(10, 4, c=K.d), sph(5, y=8, c=K.b), row(5, 4.4, lambda y, i: tor(8 + i * 3.4, 1.1, 0, 12 + i * 3.6, -i * 1.6, [K.l, K.a][i % 2], pitch=18)), sph(3, y=20, c=K.g, e=0.9), around(3, 20, lambda x, z, a: beam(x, 0, z, x * 0.95, 22, z * 0.95 - 5, 1.2, K.c), 60)]


def nc_silos3(K, R):
    return [around(3, 17, lambda x, z, a: [cyl(9, 3, x, 0, z, K.d), sph(9, x, 12, z, [K.b, K.c, K.l][int(a) // 120]), tor(11.4, 1, x, 12, z, K.a, pitch=20, rot=a)]), beam(0, 12, 0, 0, 34, 0, 2.4, K.l), tor(28, 1, y=4, c=K.l), sph(2.6, y=35, c=K.g, e=1, seg=8)]


def nc_shuttle(K, R):
    return [tor(24, 1.4, y=3, c=K.l), sph(0, y=8, c=K.c, rx=9, ry=7, rz=19), tor(14, 1.6, y=8, z=5, c=K.a, pitch=90), tor(14, 1.2, y=8, z=-5, c=K.l, pitch=90), sph(3.4, 0, 14, -8, K.g, 0.5), around(3, 20, lambda x, z, a: beam(x, 2, z, x * 0.4, 7, z * 0.4, 1.4, K.d), 60)]
