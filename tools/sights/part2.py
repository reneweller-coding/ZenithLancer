"""Part two, Nadir: MERIDIAN's Black Fleet and its mothballed Reserve, Krenn's honest frigates, the traffic of the gate."""
import math
from .kit import Model, Set, around, star

BLACK, COAL, RED, IRON = "#2a2d33", "#40454e", "#a83238", "#565c66"
GREY, WRAP, DIRTY, ORANGE = "#74787e", "#a09c90", "#4c5056", "#c87828"


def ships(s):
    # ------------------------------------------------------------------------------------- the Black Fleet
    m = Model("cap_edict", "Dreadnought of the Black Fleet: a black slab like a judge's bench, split by a red seam, seven tall fins")
    m.plate([(-22, -212), (22, -212), (78, -96), (92, 40), (92, 150), (54, 176), (54, 206), (-54, 206), (-54, 176), (-92, 150), (-92, 40), (-78, -96)], 0, 26, BLACK)
    m.plate([(-16, -180), (16, -180), (54, -84), (62, 40), (62, 140), (-62, 140), (-62, 40), (-54, -84)], 17, 12, COAL)
    m.box(0, 22, -10, 5, 3, 330, RED, emit=0.5).box(0, 22, 84, 100, 2, 4, RED, emit=0.35).box(0, 22, -30, 86, 2, 3, RED, emit=0.3)
    for i in range(7): m.fin(-66 + 22 * i, 12, 90 - 8 * abs(i - 3), 44 - 6 * abs(i - 3), 74, 30, 26, "#343840", thick=5)
    m.box(0, 22, 40, 34, 22, 52, IRON, taper=0.4).box(0, 44, 28, 20, 9, 18, COAL, taper=0.3).box(0, 48, 18, 14, 2.4, 2.4, "#ff6a60", emit=0.7)
    for x, z in ((-36, -70), (36, -70), (-46, -10), (46, -10)): m.turret(x, 22, z, 12, IRON, "#1c1e22", n=3)
    for x in (-38, -13, 13, 38): m.engine(x, 0, 216, 11, 24, "#ff5a48", "#1c1e22", mirror=0)
    m.light(18, 16, -200, 2.6, "#ff4038", mirror=1).light(88, 16, 40, 2.4, "#ff4038", mirror=1).light(0, 78, 100, 2.4, "#ff4038")
    s.capital(m, "black", "war", 18, 0.7, guns="#ff8a78", turrets=[(-36, -96, 30), (36, -96, 30), (-46, -36, 30), (46, -36, 30)])

    m = Model("cap_writ", "Destroyer of the Black Fleet: a tuning fork, its gun between the prongs")
    m.hull(28, 0, -40, 176, 28, 22, "wedge", BLACK, mirror=1, round=4).hull(0, 0, 70, 116, 78, 26, "hex", COAL, round=4)
    m.box(0, 2, -40, 9, 9, 150, "#1c1e22").box(0, 11, -40, 3, 2, 140, RED, emit=0.5).ring(0, 6, -94, 9, 2.4, IRON, seg=14, pitch=90).ring(0, 6, -50, 9, 2.4, IRON, seg=14, pitch=90)
    m.wing(34, 0, 92, 36, 62, 30, 34, BLACK, thick=6, stripe=RED).box(0, 13, 66, 24, 15, 44, IRON, taper=0.4).box(0, 24, 47, 14, 2.4, 2.4, "#ff6a60", emit=0.7)
    m.fin(16, 12, 104, 30, 44, 18, 18, "#343840", thick=4, mirror=1).turret(28, 11, 8, 8, IRON, "#1c1e22").turret(-28, 11, 8, 8, IRON, "#1c1e22")
    m.engine(0, 0, 134, 11, 22, "#ff5a48", "#1c1e22").engine(26, 0, 130, 8, 20, "#ff5a48", "#1c1e22")
    m.light(28, 8, -124, 2.2, "#ff4038", mirror=1).light(68, 4, 116, 2.2, "#ff4038", mirror=1)
    s.capital(m, "black", "escort war", 26, guns="#ff8a78", turrets=[(0, -120, 10), (28, -8, 18), (-28, -8, 18)])

    # -------------------------------------------------------------------------------------------- the Reserve
    m = Model("cap_mothball", "Battleship of the Reserve, a century in mothballs: tarpaulins still over half its turrets")
    m.hull(0, 0, 0, 400, 94, 38, "box", GREY, round=6, nose=0.5).box(0, 16, -30, 66, 6, 280, DIRTY).hull(50, -6, 30, 220, 22, 22, "cigar", "#686c72", mirror=1)
    m.turret(0, 22, -118, 19, "#84888e", "#30343a", n=3).turret(0, 22, 116, 18, "#84888e", "#30343a", n=3, back=True)
    # Wrapped: soft lumps under cloth, tied down with orange line.
    m.dome(0, 20, -64, 27, WRAP, ry=17, seg=9).box(0, 22, -64, 56, 14, 3, ORANGE, taper=0.6).box(0, 22, -64, 3, 14, 56, ORANGE, taper=0.6)
    m.dome(30, 18, 60, 17, "#928e82", ry=12, seg=8).dome(-30, 18, 66, 17, WRAP, ry=12, seg=8).box(0, 22, 63, 84, 9, 2.4, ORANGE, taper=0.5)
    m.box(0, 22, 14, 44, 26, 60, "#84888e", taper=0.15).box(0, 48, 8, 30, 16, 34, "#686c72", taper=0.15).box(0, 57, -9.5, 24, 3, 2, "#ffc880", emit=0.45).cyl(0, 48, 34, 9, 24, DIRTY, seg=10)
    m.plate([(-22, -18), (20, -22), (24, 14), (-18, 20)], 66, 2.4, WRAP, z=8, rot=12)
    for z in (-160, 40, 160): m.box(0, 19.5, z, 92, 1.6, 5, ORANGE, emit=0.12)
    m.grb(0, 20, -20, 60, 250, 50, 6, "#686c72").engine(18, 0, 206, 13, 26, "#ff9a48", "#30343a").engine(44, -2, 198, 10, 22, "#ff9a48", "#30343a")
    m.light(38, 20, -176, 2.4, "#ff4030", mirror=1).light(46, 22, 170, 2.4, "#ff4030", mirror=1).light(0, 74, 34, 2.4, "#ff4030")
    s.capital(m, "reserve", "war", 15, guns="#ffc27a", turrets=[(0, -152, 34), (0, 150, 34), (50, 0, 14), (-50, 0, 14)])

    m = Model("cap_monitor", "Monitor of the Reserve: a floating gun carriage, broad and slow, two siege mortars")
    m.hull(0, 0, 0, 226, 88, 28, "blob", "#686c72", round=5, seg=12).box(0, -8, 92, 62, 22, 30, DIRTY, taper=0.15)
    m.cyl(0, 12, -44, 34, 9, "#84888e", seg=18).cyl(0, 21, -44, 22, 12, GREY, seg=16).cyl(0, 33, -44, 13, 1, "#1c1e22", seg=14).ring(0, 33, -44, 14, 2.4, ORANGE, seg=20)
    m.cyl(0, 12, 38, 30, 9, "#84888e", seg=18).cyl(0, 21, 38, 19, 12, GREY, seg=16).cyl(0, 33, 38, 11, 1, "#1c1e22", seg=14).ring(0, 33, 38, 12, 2.4, ORANGE, seg=20)
    m.box(0, 12, 80, 40, 18, 22, "#84888e", taper=0.2).box(0, 26, 70, 26, 2.4, 2.4, "#ffc880", emit=0.5).box(34, 6, 0, 8, 10, 130, DIRTY, mirror=1).box(34, 16.5, -10, 6, 1.4, 90, ORANGE, emit=0.1, mirror=1)
    m.grb(0, 13, 0, 70, 150, 30, 4.6, DIRTY).engine(18, 2, 112, 11, 18, "#ff9a48", "#30343a")
    m.light(0, 14, -104, 2.2, "#ff4030").light(42, 12, 40, 2.2, "#ff4030", mirror=1)
    s.capital(m, "reserve", "escort war", 17, guns="#ffc27a", turrets=[(0, -44, 36), (0, 38, 36)])

    # ---------------------------------------------------------------------------------------- Krenn's frigates
    m = Model("cap_fealty", "Krenn's frigate Fealty and her sisters: white hull, patched in three colours, the old blue band")
    m.hull(0, 0, -10, 250, 50, 28, "cigar", "#aab2be", round=4, seg=10).hull(0, 0, 80, 100, 74, 24, "box", "#8a93a2", round=4)
    m.box(0, 12, -30, 38, 3, 24, "#30497c").box(0, 13.4, 36, 40, 3, 20, "#30497c").plate([(-20, -16), (6, -20), (10, 8), (-16, 12)], 15, 2, "#6c7466", x=8, z=-66).plate([(-14, -12), (12, -8), (10, 12), (-12, 10)], 14, 2, "#7a6a54", x=-12, z=4)
    m.wing(30, -2, 70, 52, 50, 26, 22, "#30497c", thick=5, stripe="#c0c6d0").wing(18, 0, -60, 26, 26, 14, 12, "#8a93a2", thick=4)
    m.box(0, 13, 78, 28, 16, 50, "#b4bcc8", taper=0.3).box(0, 26, 57, 18, 2.4, 2.4, "#ffe0a0", emit=0.7).cyl(0, 28, 90, 1.8, 28, IRON, seg=6)
    m.turret(0, 13, -92, 11, "#b4bcc8", "#343b48").turret(-26, 11, 100, 9, "#b4bcc8", "#343b48", back=True).turret(26, 11, 100, 9, "#b4bcc8", "#343b48", back=True)
    m.engine(12, 0, 136, 10, 20, "#bfe0ff", "#343b48").engine(32, -2, 132, 7, 18, "#bfe0ff", "#343b48")
    m.light(82, 2, 84, 2.2, "#ff5040").light(-82, 2, 84, 2.2, "#60ff90").light(0, 57, 90, 2, "#ff5040").light(0, 8, -130, 2, "#ffe0a0")
    s.capital(m, "krenn", "war escort", 24, guns="#a8d0ff", turrets=[(0, -112, 20), (-26, 116, 18), (26, 116, 18), (20, 0, 14)])

    # ---------------------------------------------------------------------------------------- the gate's traffic
    m = Model("cap_hoopliner", "Hoop freighter of the gate line: cargo drums in six stabilising hoops, so the fold cannot shake it")
    m.box(0, -4, 0, 12, 10, 350, "#5a5248")
    tones = ["#8a6a3c", "#6a7268", "#7c4c34", "#5c6a7a", "#9a8a6a"]
    for i in range(6):
        z = -112 + 45 * i
        m.ring(0, 2, z, 47, 4, "#8c7a54", seg=24, pitch=90).ring(0, 2, z, 50, 1.4, "#c89a4c", seg=24, pitch=90, emit=0.15).box(0, 0, z, 92, 5, 5, "#5a5248")
        for j, x in enumerate((-29, 0, 29)): m.hull(x, 8 if x == 0 else 0, z + 22, 36, 25, 25, "box", tones[(i * 2 + j) % 5], seg=10, round=2)
    m.hull(0, 4, -160, 60, 50, 28, "blob", "#9a8a6a", seg=10).box(0, 18, -164, 20, 7, 18, "#b0a078", taper=0.3).box(0, 21, -174, 14, 2.4, 2.4, "#ffe0a0", emit=0.7)
    m.box(0, -8, 164, 76, 30, 34, "#6a6050", taper=0.2).grb(0, 22, 164, 56, 24, 14, 6, "#8c7a54").engine(0, 6, 188, 14, 24, "#ffc070", "#3a342c").engine(26, 4, 186, 9, 22, "#ffc070", "#3a342c")
    m.light(51, 4, -112, 2.2, "#ffb040", mirror=1).light(51, 4, 113, 2.2, "#ffb040", mirror=1).light(0, 22, -148, 2.2, "#ff5040")
    s.capital(m, "gate", "cargo", 17)

    m = Model("cap_orebarge", "Ore barge of Hesperos: four open holds, the ore in them still glowing from the day side")
    m.plate([(-30, -156), (30, -156), (56, -120), (56, 128), (40, 150), (-40, 150), (-56, 128), (-56, -120)], -2, 24, "#5c4434")
    for i in range(4):
        z = -92 + 58 * i
        m.box(0, 9, z, 92, 3, 50, "#241c18").grb(0, 9, z, 74, 36, 46, 11, "#6a4a38").grb(0, 11, z, 52, 22, 13, 8, "#ff7a30", emit=0.28).box(0, 8, z + 29, 104, 10, 6, "#8a6a4c")
    m.box(50, 6, -4, 7, 12, 236, "#8a6a4c", mirror=1).box(0, 8, -134, 46, 16, 24, "#a08058", taper=0.25).box(0, 19, -147, 30, 2.4, 2.4, "#ffd890", emit=0.7)
    m.box(0, 6, 140, 70, 24, 22, "#6a5040", taper=0.2).cyl(20, 28, 142, 6, 18, "#3a2c24", seg=8).cyl(-20, 28, 142, 6, 18, "#3a2c24", seg=8)
    m.engine(24, 0, 162, 12, 20, "#ffa050", "#3a2c24").light(52, 20, -118, 2.2, "#ffb040", mirror=1).light(52, 20, 120, 2.2, "#ff5040", mirror=1)
    s.capital(m, "hesper", "cargo", 15)

    m = Model("cap_courtship", "Court ship of the Audit: a white colonnade over a red keel, a pair of scales for a bow")
    m.hull(0, -4, 10, 330, 46, 22, "cigar", RED, round=3).plate([(-34, -110), (34, -110), (44, 0), (44, 128), (-44, 128), (-44, 0)], 10, 8, "#b8b4aa")
    for i in range(8):
        for sx in (-1, 1): m.cyl(sx * 34, 14, -92 + 29 * i, 5, 18, "#c4c0b6", seg=8)
    m.box(0, 32, 12, 58, 5, 210, "#a8a498").box(0, 37, 12, 30, 5, 180, "#c4c0b6").box(0, 42.5, 12, 4, 1.4, 170, "#c8a048", emit=0.2)
    m.box(0, 6, -142, 128, 5, 6, "#c8a048").cyl(-60, 0, -142, 24, 4, "#b8b4aa", seg=20).cyl(60, 0, -142, 24, 4, "#b8b4aa", seg=20).ring(-60, 4, -142, 24, 2, "#c8a048", seg=24).ring(60, 4, -142, 24, 2, "#c8a048", seg=24)
    m.dome(0, 42, 74, 18, "#c4c0b6", ry=13).light(0, 57, 74, 2.6, "#ff4040").turret(0, 14, -96, 9, "#c4c0b6", "#5a2024")
    m.engine(0, -2, 180, 11, 24, "#ff7a68", "#5a2024").engine(24, 0, 146, 8, 20, "#ff7a68", "#5a2024").light(60, 8, -142, 2.2, "#ff4040", mirror=1)
    s.capital(m, "audit", "war escort", 19, guns="#ffd0c0", turrets=[(0, -112, 24), (-60, -142, 8), (60, -142, 8), (0, 74, 56)])


def sights(s):
    ICE = "#8ca0b4"
    # ------------------------------------------------------------------------------------- the listening field
    m = Model("lm_listeners", "Listening post: seven dishes on their mounts round the tower, all turned to the same silence")
    m.cyl(0, 0, 0, 30, 10, "#4c5666", seg=8).cyl(0, 10, 0, 13, 84, "#66727f", r2=8, seg=8).cyl(0, 76, 0, 20, 8, "#8894a4", seg=8).box(0, 84, 0, 10, 24, 10, "#66727f", taper=0.6).light(0, 110, 0, 2.4, "#ff5040")
    for x, z, a in around(7, 96):
        m.cyl(x, 0, z, 13, 14, "#4c5666", seg=8).cyl(x * 1.02, 22, z * 1.02, 6, 9, "#788494", r2=35, seg=20, pitch=16).ring(x * 1.02, 31, z * 1.02 + 2.5, 35, 1.7, "#a4b0be", seg=26, pitch=16)
        for r, c in ((27, "#66727f"), (18, "#8894a4"), (9, "#66727f")): m.ring(x * 1.02, 31.5, z * 1.02 + 2.5, r, 1.2, c, seg=20, pitch=16)
        m.box(x * 1.02, 31, z * 1.02 + 2, 2, 20, 2, "#c0ccd8", pitch=16).ball(x * 1.02, 52, z * 1.02 - 3, 3, "#60e8ff", emit=0.3)
        m.box(x * 0.55, 0.5, z * 0.55, 5, 3, 58, "#3a4250", rot=a)
    s.sight(m, "Horchfeld", "Listening Field", 134, "bare", ["beacon x=0 y=112 z=0 size=18 rate=0.45 color=#ff5040", "ring x=0 y=60 z=0 from=128 len=12 rate=0.2 color=#80d8ff alpha=0.26"])

    # --------------------------------------------------------------------------------------- a hoop ship on the ice
    m = Model("lm_hoopwreck", "A hoop freighter that missed the gate: its hoops stand in the ground like ribs, the drums lie about")
    for i, (z, x, r, rot) in enumerate(((-104, -14, 40, -6), (-62, -5, 47, 5), (-18, 3, 47, -3), (28, 9, 47, 8), (76, 20, 44, 22))):
        m.ring(x, 4, z, r, 4.4, "#8c7a54", seg=26, pitch=90, rot=rot, roll=(i - 2) * 5).ring(x, 4, z, r - 6, 1.8, "#5a5248", seg=22, pitch=90, rot=rot, roll=(i - 2) * 5)
    m.box(0, 3, -20, 12, 9, 190, "#5a5248", rot=6)
    tones = ["#8a6a3c", "#6a7268", "#7c4c34", "#5c6a7a", "#9a8a6a"]
    for i in range(15):
        a, r = 2.4 * i, 34 + 6.4 * i
        m.hull(r * math.sin(a) * 0.9, 9, r * math.cos(a), 36, 25, 25, "box", tones[i % 5], seg=10, rot=57 * i, roll=20 * (i % 3))
    m.hull(-24, 12, -142, 58, 50, 28, "blob", "#9a8a6a", seg=10, rot=-24, roll=14).box(-26, 24, -146, 20, 7, 18, "#b0a078", rot=-24).hull(44, 10, 120, 60, 72, 30, "box", "#6a6050", rot=34, roll=-12)
    m.cyl(62, 6, 138, 12, 18, "#30343a", seg=10, pitch=80, rot=34).grb(0, 1, 0, 200, 230, 60, 6, "#5a5248").light(-30, 32, -150, 2.2, "#ff5040")
    s.sight(m, "Wrack des Reifenschiffs", "Wreck of the Hoop Ship", 150, "bare", ["scorch len=160 alpha=0.6", "steam x=44 y=24 z=124 size=16 every=0.35 rise=12 color=#4a4a4c alpha=0.45", "fire x=48 y=18 z=130 size=9 every=0.2",
            "beacon x=-30 y=34 z=-150 size=16 rate=0.35 color=#ff5040", "spark x=8 y=20 z=30 size=15 rate=0.2 color=#a8e0ff"])

    # ------------------------------------------------------------------------------------------- the sun mill
    m = Model("lm_sunmill", "A sun mill of the day side: three rings of mirrors turn after the light and burn it into the tower")
    m.cyl(0, 0, 0, 34, 12, "#6a4a38", seg=16).cyl(0, 12, 0, 15, 92, "#8a6a50", r2=9, seg=12).ball(0, 112, 0, 13, "#ffb060", ry=11, emit=0.4)
    for ring, (n, r, w) in enumerate(((12, 58, 20), (18, 90, 22), (24, 122, 23))):
        for i, (x, z, a) in enumerate(around(n, r, 7 * ring)):
            m.box(x, 0, z, 2.4, 9, 2.4, "#4a3428").box(x, 9, z, w, 1.6, 15, "#a8b0b4" if (i + ring) % 5 else "#7c8488", rot=a)
    for x, z, a in around(4, 90, 45): m.box(x, 0.5, z, 7, 1.4, 128, "#5a4030", rot=a)
    s.sight(m, "Sonnenmühle", "Sun Mill", 136, "round", ["beacon x=0 y=122 z=0 size=70 rate=-0.1 color=#ffb060 alpha=0.42", "beam x=0 y=100 z=0 len=118 arms=3 rate=0.02 size=9 color=#ffc880 alpha=0.22", "run x=0 y=12 z=0 len=122 n=10 rate=0.05 size=9 color=#ffe0b0 alpha=0.35"])

    # ------------------------------------------------------------------------------------------ the terraced city
    m = Model("lm_arcology", "The oldest house of Twilight City: nine terraces, a garden on each, its lamps never out")
    for i in range(7):
        w = 220 - 28 * i
        m.box(0, 13 * i, 0, w, 13, w * 0.86, "#6a5244" if i % 2 else "#7a604c", rot=0)
        for sx in (-1, 1):
            m.box(sx * (w / 2 - 6), 13 * i + 13, 0, 9, 2.6, w * 0.7, "#48582e").box(sx * (w / 2 + 0.6), 13 * i + 5, 0, 1.4, 3, w * 0.74, "#ffb060", emit=0.45)
            m.box(0, 13 * i + 13, sx * (w * 0.43 - 6), w * 0.7, 2.6, 9, "#56643a").box(0, 13 * i + 5, sx * (w * 0.43 + 0.6), w * 0.74, 3, 1.4, "#ffb060", emit=0.45)
    m.dome(0, 91, 0, 20, "#a88a5c", ry=15).box(0, 104, 0, 5, 26, 5, "#8a6a50", taper=0.6).light(0, 131, 0, 2.6, "#ffd080")
    for x, z in ((-1, -1), (1, -1), (-1, 1), (1, 1)): m.cyl(x * 104, 0, z * 90, 13, 46, "#7a604c", seg=10, r2=10).dome(x * 104, 46, z * 90, 11, "#a88a5c", ry=9)
    m.box(0, 0, 112, 26, 7, 46, "#8a6a50").box(0, 7, 104, 20, 7, 30, "#8a6a50")
    s.sight(m, "Das Haus der Dämmerung", "The House of Dusk", 144, "pad", ["beacon x=0 y=132 z=0 size=42 rate=-0.09 color=#ffc070 alpha=0.4", "steam x=60 y=60 z=30 size=11 every=0.6 rise=10 alpha=0.2", "steam x=-70 y=40 z=-40 size=11 every=0.7 rise=10 alpha=0.2"])

    # ----------------------------------------------------------------------------------------------- the crucible
    m = Model("lm_crucible", "The great crucible of the forge cities: it tips black glass into the moulds, day and night")
    for x in (-86, 86): m.box(x, 0, 0, 30, 74, 70, "#4c3a34", taper=0.35).cyl(x * 0.9, 58, 0, 14, 22, "#6e5a50", roll=90, seg=14).box(x, 74, 0, 24, 6, 40, "#8a4a34")
    m.cyl(0, 22, 0, 34, 12, "#3a2e2a", seg=22).cyl(0, 34, 0, 44, 42, "#5a4640", r2=66, seg=26).ring(0, 77, 0, 64, 6, "#7a6256", seg=36).cyl(0, 74, 0, 57, 2, "#ff6a28", seg=30, emit=0.42)
    for i, (x, z, r) in enumerate(((-20, 12, 15), (22, -18, 12), (12, 26, 9))): m.disk(r, r * 0.8, 77, 0.8, "#5a1a0c", n=10, wob=0.2, x=x, z=z)
    m.box(0, 50, -74, 22, 6, 34, "#7a6256").box(0, 24, -104, 14, 4, 74, "#ff5a20", emit=0.35, pitch=-18).box(0, 0, -130, 90, 10, 34, "#3a2e2a")
    for i in range(4): m.box(-33 + 22 * i, 10, -130, 15, 1.4, 24, "#ff5a20" if i in (1, 2) else "#1a1418", emit=0.35 if i in (1, 2) else 0)
    m.box(0, 0, 96, 130, 20, 40, "#4c3a34").grb(0, 20, 96, 110, 30, 22, 7, "#6e5a50").cyl(-44, 0, 118, 10, 70, "#5a4640", seg=10).cyl(44, 0, 118, 10, 70, "#5a4640", seg=10)
    s.sight(m, "Der große Tiegel", "The Great Crucible", 146, "pad", ["beacon x=0 y=80 z=0 size=120 rate=-0.16 color=#ff7030 alpha=0.26", "steam x=-44 y=72 z=118 size=18 every=0.32 rise=16 color=#5a4a44 alpha=0.5", "steam x=44 y=72 z=118 size=18 every=0.36 rise=16 color=#5a4a44 alpha=0.5",
            "steam x=0 y=30 z=-120 size=20 every=0.4 rise=12 pulse=6 color=#b0a098 alpha=0.35", "spark x=-10 y=20 z=-128 size=15 rate=0.35 color=#ffb070 alpha=0.6"])

    # ------------------------------------------------------------------------------------------------ the glass tree
    m = Model("lm_glasstree", "A tree of black glass, two hundred years of growth: the Prime's first seed, where it struck root")
    m.disk(60, 60, 3, 5, "#2a2230", n=16, wob=0.22)
    m.crystal(0, 58, 0, 17, 190, "#5a4a68", seg=6, pitch=88).crystal(0, 62, 0, 8, 194, "#ff5a40", seg=4, pitch=88, emit=0.22)
    for tier, (n, l, y, p, c) in enumerate(((9, 128, 28, 14, "#4a3c56"), (8, 104, 58, 26, "#645478"), (7, 74, 88, 40, "#54445f"))):
        for i, (x, z, a) in enumerate(around(n, l * 0.44, 20 * tier + 5)):
            m.crystal(x, y, z, 9 - tier, l * (0.86 + 0.07 * ((i * 3) % 5)), c, seg=4, rot=a, pitch=p)
            m.crystal(x * 1.5, y + 7 * p / 14.0, z * 1.5, 4.4, l * 0.42, "#7a688e" if i % 3 else "#c84a38", seg=4, rot=a + (24 if i % 2 else -24), pitch=p, emit=0 if i % 3 else 0.2)
    s.sight(m, "Der Glasbaum", "The Glass Tree", 126, "bare", ["scorch len=150 alpha=0.55", "beacon x=0 y=150 z=0 size=64 rate=-0.13 color=#ff6048 alpha=0.28", "arc x=0 y=120 z=0 x2=90 y2=30 z2=40 rate=0.4 share=0.25 size=8 color=#a0f0ff alpha=0.45",
            "arc x=0 y=120 z=0 x2=-70 y2=30 z2=-66 rate=0.31 phase=0.5 share=0.25 size=8 color=#ff9a88 alpha=0.45"])

    # ------------------------------------------------------------------------------------------ the founders' court
    m = Model("lm_founders", "The founders' court: seven chairs of stone round an open book, each larger than a house")
    m.cyl(0, 0, 0, 128, 3, "#7c7872", seg=44).ring(0, 3, 0, 122, 2, "#a88c44", seg=48).cyl(0, 3, 0, 62, 3, "#8c8880", seg=32)
    for x, z, a in around(7, 92):
        c, q = math.cos(math.radians(a)), math.sin(math.radians(a))
        m.box(x, 3, z, 34, 15, 30, "#96928a", rot=a).box(x + 13 * q, 3, z - 13 * c, 34, 58, 8, "#a8a49c", rot=a, taper=0.2).box(x + 15 * c, 18, z + 15 * q, 6, 11, 26, "#86827a", rot=a).box(x - 15 * c, 18, z - 15 * q, 6, 11, 26, "#86827a", rot=a)
        m.box(x + 13 * q, 60, z - 13 * c, 10, 3, 9, "#a88c44", rot=a, emit=0.2)
    m.box(-19, 8, 0, 37, 6, 52, "#c4c0b4", roll=7).box(19, 8, 0, 37, 6, 52, "#c4c0b4", roll=-7).box(0, 6, 0, 82, 4, 60, "#6a3a30")
    for sx in (-1, 1):
        for i in range(6): m.box(sx * 19, 15.5, -19 + 7.6 * i, 27 - 5 * (i % 3), 0.8, 2, "#4a4640", roll=-7 * sx)
    s.sight(m, "Der Hof der Gründer", "The Founders' Court", 132, "ring", ["beacon x=0 y=20 z=0 size=80 rate=-0.07 color=#ffe0a0 alpha=0.2", "run x=0 y=6 z=0 len=121 n=14 rate=-0.03 size=9 color=#ffd070 alpha=0.36"])

    # ------------------------------------------------------------------------------------------------ the glasshouse
    m = Model("lm_glasshouse", "A glasshouse a street wide: under its ribs the last wood of a world nobody remembers")
    m.cyl(0, 0, 0, 122, 9, "#8a8894", seg=36).cyl(0, 9, 0, 112, 1.6, "#2c3a2a", seg=32)
    greens = ["#3a5a34", "#5a6a8a", "#46683a", "#6a5a86", "#345238"]
    for i in range(34):
        a, r = 2.4 * i, 100 * math.sqrt((i + 0.5) / 34.0)
        m.dome(r * math.sin(a), 10 + 0.3 * (100 - r), r * math.cos(a), 15 + 4 * ((i * 7) % 3), greens[i % 5], ry=12 + 0.12 * (100 - r), seg=8)
    m.disk(20, 13, 32, 1.4, "#2a4a6a", n=14, wob=0.12, x=34, z=30)
    for q in range(8): m.ring(0, 8, 0, 113, 1.5, "#b8b8c8", seg=40, pitch=90, rot=22.5 * q)
    for r, y in ((104, 52), (82, 86), (50, 109)): m.ring(0, y, 0, r, 1.5, "#b8b8c8", seg=40)
    m.cyl(0, 119, 0, 9, 4, "#c8a860", seg=12).light(0, 125, 0, 2.4, "#ffe0a0")
    for x, z, a in around(4, 128): m.box(x, 0, z, 30, 20, 22, "#9a98a4", rot=a, taper=0.2).box(x, 20, z, 22, 2, 14, "#c8a860", rot=a)
    s.sight(m, "Das große Glashaus", "The Great Glasshouse", 140, "round", ["beacon x=30 y=60 z=20 size=60 rate=-0.08 color=#c0a0ff alpha=0.24", "beacon x=-40 y=60 z=-30 size=50 rate=-0.11 color=#ffe0a0 alpha=0.22", "beacon x=0 y=126 z=0 size=16 rate=0.4 color=#ffe0a0"])

    # --------------------------------------------------------------------------------------------------- the orrery
    m = Model("lm_orrery", "The orrery of the archive: every world MERIDIAN has filed goes round in it, on arms of brass")
    m.cyl(0, 0, 0, 126, 5, "#4a4854", seg=44).ring(0, 5, 0, 118, 2.4, "#a88c44", seg=48).ring(0, 5, 0, 88, 1.8, "#8a7440", seg=40).ring(0, 5, 0, 58, 1.8, "#8a7440", seg=36)
    for x, z, a in around(12, 122): m.box(x, 5, z, 5, 9, 9, "#a88c44", rot=a)
    m.cyl(0, 5, 0, 18, 40, "#6a6878", seg=12).ball(0, 58, 0, 21, "#d89a40", emit=0.24)
    for i, (l, a, r, c, y) in enumerate(((44, 20, 7, "#a8704c", 40), (66, 150, 11, "#4c7ca0", 46), (90, 260, 14, "#c0b088", 52), (112, 75, 9, "#9088b0", 58), (108, 205, 6, "#7a9a6a", 34))):
        q = math.radians(a)
        m.box(l / 2 * math.sin(q), y, -l / 2 * math.cos(q), 4, 4, l, "#a88c44", rot=a, group="spin", spin=8).ball(l * math.sin(q), y + 4, -l * math.cos(q), r, c, group="spin", spin=8, seg=14)
        if i == 2: m.ring(l * math.sin(q), y + 4, -l * math.cos(q), r + 9, 1.6, "#d8c898", seg=26, group="spin", spin=8)
    s.sight(m, "Das Weltenwerk", "The Orrery", 130, "round", ["beacon x=0 y=80 z=0 size=70 rate=-0.1 color=#ffc060 alpha=0.36", "run x=0 y=10 z=0 len=88 n=8 rate=0.05 size=8 color=#e0c0ff alpha=0.36"])

    # ------------------------------------------------------------------------------------------- the mothballed giant
    m = Model("lm_cradle", "A dock of the Reserve: a battleship asleep in its cradle under a hundred tarpaulins")
    m.box(0, 0, 0, 132, 4, 290, "#3c3e44")
    for z in range(-120, 121, 40):
        for sx in (-1, 1): m.box(sx * 56, 4, z, 14, 42, 9, "#8a5a28", taper=0.3).box(sx * 44, 22, z, 26, 5, 7, "#8a5a28")
    m.hull(0, 24, 4, 268, 78, 40, "box", "#6a6e74", round=5, nose=0.55)
    for i, (z, w, d) in enumerate(((-88, 66, 44), (-38, 74, 48), (20, 80, 58), (82, 76, 52))):
        m.disk(w / 2, d / 2, 46, 5, "#928e82" if i % 2 else "#a09c90", n=12, wob=0.1, z=z).dome(0, 45, z, w * 0.32, "#a09c90" if i % 2 else "#928e82", ry=18 + 3 * (i == 2), seg=8)
        m.box(0, 46, z, w + 10, 5, 2.6, "#c87828").box(-w * 0.22, 46, z, 2.4, 9, d + 8, "#c87828").box(w * 0.22, 46, z, 2.4, 9, d + 8, "#c87828")
    m.box(-92, 0, -40, 36, 26, 130, "#54565c", taper=0.1).box(-92, 26, -40, 26, 2, 110, "#ffb060", emit=0.2).box(96, 0, 40, 40, 12, 90, "#4a4c52").grb(96, 12, 40, 34, 80, 24, 8, "#6a6e74")
    m.box(92, 0, -92, 12, 92, 12, "#c87828", taper=0.3).box(58, 88, -92, 96, 6, 7, "#c87828").box(28, 52, -92, 1.4, 36, 1.4, "#24262a").light(92, 97, -92, 2.4, "#ff4030").light(56, 48, -120, 2, "#ff4030", mirror=1).light(56, 48, 120, 2, "#ff4030", mirror=1)
    s.sight(m, "Eingemottet", "In Mothballs", 152, "pad", ["beacon x=92 y=98 z=-92 size=18 rate=0.5 color=#ff4030", "run x=-66 y=6 z=-140 x2=-66 y2=6 z2=140 n=7 rate=0.6 size=10 color=#ffa040 alpha=0.45", "run x=66 y=6 z=-140 x2=66 y2=6 z2=140 n=7 rate=0.6 size=10 color=#ffa040 alpha=0.45",
            "spark x=20 y=50 z=112 size=17 rate=0.22 color=#c0e0ff alpha=0.6"])

    # --------------------------------------------------------------------------------------------------- the seed vault
    m = Model("lm_seedvault", "A seed vault of the Prime: a shaft in steps down into the ice, seed crystals in every niche")
    for i in range(6): m.ring(0, 42 - 8 * i, 0, 112 - 17 * i, 9, "#5a6478" if i % 2 else "#6c7890", seg=8, rot=22.5 * (i % 2))
    m.cyl(0, 0, 0, 30, 1.6, "#a070ff", seg=8, emit=0.3).crystal(0, 26, 0, 12, 76, "#c0b0f0", seg=6, pitch=88, emit=0.12)
    for i in range(6):
        for j, (x, z, a) in enumerate(around(8, 108 - 17 * i, 22.5 * (i % 2) + 22.5)):
            if (i + j) % 2 == 0: m.crystal(x, 54 - 8 * i, z, 4.6, 22, "#a8c8ff" if (i + j) % 4 else "#c078ff", seg=4, pitch=86, emit=0.2)
    for x, z, a in around(4, 128, 45): m.box(x, 0, z, 24, 46, 20, "#4a5264", rot=a, taper=0.25).box(x * 0.93, 18, z * 0.93, 12, 20, 3, "#1c2028", rot=a).light(x, 48, z, 2, "#c078ff")
    m.box(0, 38, 126, 24, 5, 34, "#4a5264")
    s.sight(m, "Saatspeicher", "Seed Vault", 138, "bare", ["beacon x=0 y=40 z=0 size=80 rate=-0.1 color=#b080ff alpha=0.34", "steam x=0 y=20 z=0 size=24 every=0.5 rise=22 color=#b0b8e0 alpha=0.2", "ring x=0 y=56 z=0 from=16 len=108 rate=0.16 color=#b090ff alpha=0.24"])

    # ------------------------------------------------------------------------------------------------- the second gate
    m = Model("lm_halfgate", "The harbour's own ring, two thirds built: scaffolds round every joint, welders on all of them")
    for i in range(16):
        a = math.radians(-112 + 15 * i)
        x, z = 108 * math.sin(a), -108 * math.cos(a)
        m.box(x, 14, z, 30, 26, 26, "#7a6a4c" if i % 2 else "#8a7a58", rot=math.degrees(a)).box(x, 40, z, 9, 3, 27, "#c89a4c", rot=math.degrees(a), emit=0.2)
        if i % 3 == 0: m.box(x * 1.16, 0, z * 1.16, 36, 58, 5, "#a89870", rot=math.degrees(a), taper=0.1).box(x * 0.84, 0, z * 0.84, 36, 58, 5, "#a89870", rot=math.degrees(a), taper=0.1)
    for a in (-122, 124):
        q = math.radians(a)
        for r in (100, 116): m.box(r * math.sin(q), 22, -r * math.cos(q), 3, 3, 30, "#c87828", rot=a + 90)
    m.box(0, 0, 104, 104, 7, 44, "#4c443a").box(-26, 7, 104, 30, 20, 26, "#7a6a4c", rot=12).box(22, 7, 108, 30, 20, 26, "#8a7a58", rot=-20)
    m.cyl(0, 0, 0, 24, 8, "#4c443a", seg=16).box(0, 8, 0, 14, 96, 14, "#c87828", taper=0.3).box(0, 104, -26, 9, 7, 128, "#c87828", group="head", pivot="0,0").box(0, 100, 40, 18, 12, 22, "#5a5248", group="head", pivot="0,0").box(0, 60, -80, 1.6, 44, 1.6, "#24221f", group="head", pivot="0,0")
    s.sight(m, "Der halbe Ring", "The Half Ring", 136, "round", ["spark x=-100 y=44 z=-40 size=18 rate=0.27 color=#c0e4ff alpha=0.7", "spark x=78 y=44 z=-76 size=18 rate=0.21 phase=0.5 color=#c0e4ff alpha=0.7", "spark x=104 y=40 z=36 size=16 rate=0.33 phase=0.2 color=#ffd0a0 alpha=0.7",
            "beacon x=0 y=112 z=0 size=16 rate=0.6 color=#ff5040", "run x=0 y=44 z=0 len=108 n=10 rate=0.04 size=8 color=#ffc060 alpha=0.3"], aimhead=True)

    # -------------------------------------------------------------------------------------------------- the storm anchor
    m = Model("lm_stormanchor", "A storm anchor of the forge cities: it drinks the lightning of the bands and feeds the furnaces")
    m.cyl(0, 16, 0, 72, 14, "#4a3028", seg=8).cyl(0, 30, 0, 50, 10, "#6a4434", seg=8).cyl(0, 6, 0, 54, 10, "#3a241e", seg=8)
    m.cyl(0, 40, 0, 18, 58, "#7a5644", r2=11, seg=10)
    for i in range(4): m.ring(0, 52 + 12 * i, 0, 25 - 3 * i, 2.6, "#c06a44", seg=22, emit=0.12)
    m.ball(0, 106, 0, 10, "#ffd0a0", emit=0.3)
    for x, z, a in around(8, 88, 22.5): m.box(x, 20, z, 7, 6, 40, "#6a4434", rot=a).cyl(x * 1.2, 14, z * 1.2, 11, 12, "#4a3028", seg=8).box(x * 1.2, 26, z * 1.2, 3.4, 62, 3.4, "#a89484", taper=0.7)
    for x, z, a in around(4, 50): m.ball(x * 1.0, 8, z, 27, "#8a5a44", ry=17, seg=14)
    for i in range(6): m.ring(0, 6 - 3 * i, 0, 9, 2.6, "#5a4a44", seg=12, pitch=90 * (i % 2))
    s.sight(m, "Sturmanker", "Storm Anchor", 126, "bare", ["arc x=0 y=106 z=0 x2=98 y2=88 z2=40 rate=0.7 share=0.3 size=11 color=#ffd8b0 alpha=0.6", "arc x=0 y=106 z=0 x2=-98 y2=88 z2=-40 rate=0.53 phase=0.3 share=0.3 size=11 color=#ffd8b0 alpha=0.6",
            "arc x=0 y=106 z=0 x2=-40 y2=88 z2=98 rate=0.61 phase=0.7 share=0.3 size=11 color=#ffb080 alpha=0.6", "beacon x=0 y=112 z=0 size=54 rate=-0.3 color=#ffb070 alpha=0.36"])

    # ------------------------------------------------------------------------------------------------------ the eye
    m = Model("lm_violeteye", "An eye of MERIDIAN: rings in rings round a violet light that follows whoever passes")
    m.cyl(0, 0, 0, 118, 4, "#1c1430", seg=44)
    for i, (r, y, c) in enumerate(((112, 8, "#4a3c78"), (92, 14, "#5c4c94"), (72, 20, "#4a3c78"))): m.ring(0, y, 0, r, 7, c, seg=48)
    for x, z, a in around(24, 112): m.box(x, 4, z, 5, 24, 13, "#8a7cb8", rot=a, taper=0.3)
    m.ring(0, 26, 0, 50, 5, "#b8a0ff", seg=36, emit=0.2, group="spin", spin=-20)
    for x, z, a in around(5, 50): m.crystal(x, 28, z, 6, 34, "#d8c8ff", seg=4, rot=a, group="spin", spin=-20, emit=0.12)
    m.ball(0, 22, 0, 32, "#8a78c0", ry=24, seg=20).cyl(0, 40, -9, 15, 5, "#e8d8ff", seg=18, group="head", pivot="0,0", emit=0.35).cyl(0, 45, -9, 6, 2, "#14081e", seg=14, group="head", pivot="0,0")
    s.sight(m, "Das Auge", "The Eye", 124, "round", ["ring x=0 y=30 z=0 from=30 len=114 rate=0.25 color=#b090ff alpha=0.3", "beacon x=0 y=48 z=0 size=80 rate=-0.12 color=#a070ff alpha=0.3"], aimhead=True)


def more(s):
    """The landmarks of the grounds that are places of their own (part one's tools/arch/places.py has their houses)."""
    # ----------------------------------------------------------------------------------------------- the wire spider
    m = Model("lm_wirespider", "The relay's heart: seven masts, wires from each to each, a drum of cabins hung in their middle")
    M = around(7, 112, 10)
    m.cyl(0, 0, 0, 30, 4, "#3a424c", seg=14)
    for i, (x, z, a) in enumerate(M):
        m.cyl(x, 0, z, 11, 5, "#4a525c", seg=6).box(x, 4, z, 6, 88, 6, "#8a5a3c", taper=0.5).box(x, 60, z, 26, 2.4, 2.4, "#8a929c", rot=a).box(x, 76, z, 18, 2.4, 2.4, "#8a929c", rot=a).light(x, 96, z, 2.2, "#ff5040")
        for j, y in ((1, 88), (2, 74), (3, 62)):
            u, v, _ = M[(i + j) % 7]
            m.box((x + u) / 2, y, (z + v) / 2, math.hypot(u - x, v - z), 1, 1.4, "#a0b0bc" if j != 2 else "#c09a60", rot=math.degrees(math.atan2(v - z, u - x)))
    for i in range(3): m.ring(0, 40 + 12 * i, 0, 34 - 6 * i, 4, ["#8a5a3c", "#7c8894", "#8a5a3c"][i], seg=26)
    m.cyl(0, 34, 0, 26, 26, "#5a6470", seg=12).cyl(0, 60, 0, 18, 12, "#7c8894", seg=12).cyl(0, 72, 0, 10, 2, "#80d8ff", seg=12, emit=0.5)
    for x, z, a in around(8, 27, 22): m.box(x, 46, z, 6, 4, 2, "#ffe0a0", rot=a, emit=0.5)
    s.sight(m, "Das Drahtnetz", "The Wire Web", 128, "round", ["beacon x=0 y=76 z=0 size=40 rate=-0.25 color=#80d8ff alpha=0.36", "ring x=0 y=74 z=0 from=10 len=112 rate=0.3 color=#80d8ff alpha=0.22"] +
            ["run x=0 y=66 z=0 x2=%.0f y2=92 z2=%.0f n=3 rate=0.3 size=9 color=#a0e8ff alpha=0.45" % (x, z) for x, z, a in M[::2]])

    # -------------------------------------------------------------------------------------------- the walking city
    m = Model("lm_walkingcity", "The walking city at rest: a deck on eight tracks, streets on it, the smoke of its engines aft")
    for i in range(4):
        for x in (-1, 1): m.box(x * 84, 0, -96 + 64 * i, 34, 20, 56, "#3a3634", taper=0.12).box(x * 84, 20, -96 + 64 * i, 28, 1.6, 50, "#5c5248").box(x * 84, 21, -96 + 64 * i, 6, 3, 44, "#8a6a40")
    m.plate([(-64, -124), (-30, -144), (30, -144), (64, -124), (68, 118), (44, 140), (-44, 140), (-68, 118)], 26, 12, "#5a5450").plate([(-54, -112), (-26, -130), (26, -130), (54, -112), (58, 108), (38, 128), (-38, 128), (-58, 108)], 33, 2, "#443f3e")
    tones = ["#8a6048", "#74685c", "#9a8060", "#64707a", "#7c5444"]
    for i in range(6):
        for j, x in enumerate((-42, -18, 18, 42)):
            if (i, j) in ((0, 0), (0, 3)): continue
            h = 12 + (i * 5 + j * 7) % 16
            m.box(x, 34, -98 + 31 * i, 18, h, 22, tones[(i * 3 + j) % 5], taper=0.08).box(x, 34 + h, -98 + 31 * i, 8, 3, 9, "#4c4644")
    for x in (-26, 0, 26): m.cyl(x, 34, 106, 9, 44, "#4c4644", seg=10, r2=7).ring(x, 78, 106, 7.4, 2, "#a06a3c", seg=14)
    m.box(0, 34, -128, 40, 16, 16, "#9a8060", taper=0.2).box(0, 44, -136, 30, 3, 2, "#ffe0a0", emit=0.6).box(0, 34.4, -10, 3, 0.8, 190, "#c0a868").light(60, 36, -112, 2.4, "#ff5040").light(-60, 36, -112, 2.4, "#60ff90")
    s.sight(m, "Die laufende Stadt", "The Walking City", 150, "pad", ["steam x=%d y=80 z=106 size=22 every=0.3 rise=18 color=#4a4440 alpha=0.36" % x for x in (-26, 0, 26)] + ["beacon x=0 y=54 z=-128 size=16 rate=0.5 color=#ffb040",
        "run x=0 y=37 z=-104 x2=0 y2=37 z2=84 n=7 rate=0.16 size=7 color=#ffe0a0 alpha=0.45"])

    # ------------------------------------------------------------------------------------------------ the old king
    m = Model("lm_kingsmound", "The king's mound of the heath: a spiral path up a green hill, standing stones, a fire on its top")
    for i in range(7): m.cyl(2 * math.sin(i), 7 * i, 2 * math.cos(i), 104 - 13.5 * i, 8, ["#4a5c38", "#5a6c40"][i % 2], r2=98 - 13.5 * i, seg=26)
    for i in range(44):
        a = 0.36 * i
        r = 98 - 1.95 * i
        m.box(r * math.sin(a), 6 + 1.05 * i, -r * math.cos(a), 0.36 * r + 4, 2.4, 9, "#9a8a68", rot=math.degrees(a))
    for i, (x, z, a) in enumerate(around(14, 122, 6)): m.box(x, 0, z, 12, 20 + (i * 7) % 12, 7, "#7c7c78" if i % 2 else "#8c8a80", rot=a + (i * 5) % 9 - 4, taper=0.35)
    m.cyl(0, 49, 0, 15, 4, "#7c7c78", seg=12)
    for x, z, a in around(5, 12): m.box(x, 52, z, 5, 11, 4, "#8c8a80", rot=a, taper=0.3)
    m.cyl(0, 53, 0, 5, 3, "#3a3028", seg=8).light(0, 57, 0, 3, "#ffa050").box(0, 6, -98, 20, 13, 10, "#6a5238").box(0, 8, -104, 9, 8, 2, "#1a1410")
    s.sight(m, "Der Königshügel", "The King's Mound", 130, "bare", ["fire x=0 y=58 z=0 size=13 every=0.12", "steam x=0 y=66 z=0 size=14 every=0.34 rise=14 color=#4a4640 alpha=0.35", "beacon x=0 y=60 z=0 size=56 rate=-0.3 color=#ffb060 alpha=0.3"])

    # ----------------------------------------------------------------------------------------------- the dreadnought
    m = Model("lm_dreadnought", "The wreck of the Verdict: a battleship broken in two, lifting bags under it, breakers at work")
    m.plate([(-10, -148), (12, -146), (36, -92), (38, -22), (22, -8), (8, -20), (-12, -4), (-34, -16), (-36, -90)], 14, 24, "#5a6474").plate([(-7, -136), (8, -134), (26, -88), (26, -34), (-26, -34), (-26, -88)], 28, 5, "#747e8c")
    m.plate([(-34, 14), (-14, 28), (6, 10), (22, 26), (40, 12), (42, 96), (28, 136), (-22, 138), (-38, 100)], 12, 24, "#525c6c", rot=9).plate([(-24, 40), (28, 38), (28, 98), (18, 122), (-14, 124), (-26, 98)], 26, 5, "#6c7684", rot=9)
    for z, q in ((-104, 0), (-66, 6)):
        m.cyl(0, 30, z, 19, 6, "#3c444e", seg=14).box(0, 35, z, 26, 9, 28, "#7c8694", rot=q, taper=0.2)
        for x in (-7, 0, 7): m.gun(x, 40, z - 26, 2.2, 32, "#3c444e", mirror=0, rot=q)
    m.box(-8, 30, 62, 28, 24, 40, "#7c8694", rot=9, taper=0.25).box(-9, 54, 58, 16, 14, 18, "#8a949e", rot=9, taper=0.3).cyl(-12, 66, 70, 2, 28, "#8a949e", seg=6).cyl(-22, 30, 104, 16, 5, "#3c444e", seg=12).box(-22, 35, 104, 22, 8, 24, "#747e8c", rot=52)
    for i in range(5): m.box(-26 + 13 * i, 14 + 3 * (i % 2), 3 + 3 * (i % 3), 3, 3, 26, "#8a5a3c", rot=(i * 23) % 40 - 20, pitch=(i * 11) % 20 - 10)
    for x, z in ((-62, -84), (64, -60), (-66, 78), (70, 88)): m.ball(x, 12, z, 23, "#8a6a50", ry=19, seg=14).ring(x, 13, z, 23.4, 1.6, "#4c3a30", seg=20).box(x * 0.7, 18, z, 24, 1.6, 2, "#a09a8a")
    m.box(66, 0, 10, 12, 60, 12, "#a87c34", taper=0.4).box(40, 58, 10, 66, 5, 6, "#b88a3c").box(12, 40, 10, 1.4, 20, 1.4, "#2c2c30").light(66, 66, 10, 2.2, "#ff5040").light(-12, 94, 72, 2.2, "#ff5040")
    s.sight(m, "Das Wrack der Verdikt", "The Wreck of the Verdict", 152, "bare", ["spark x=10 y=30 z=8 size=17 rate=0.3 color=#b8dcff alpha=0.7", "spark x=-24 y=28 z=22 size=14 rate=0.23 phase=0.5 color=#ffd0a0 alpha=0.6", "steam x=24 y=24 z=20 size=20 every=0.4 rise=14 color=#5a5a60 alpha=0.3",
        "beacon x=66 y=68 z=10 size=15 rate=0.6 color=#ff5040"])

    # -------------------------------------------------------------------------------------------- the great heart
    m = Model("lm_greatheart", "The laboratory's great heart: four chambers of enamel and copper, valves that turn, pipes to every bed")
    m.cyl(0, 0, 0, 122, 4, "#4a4448", seg=40).ring(0, 5, 0, 116, 3, "#a0785a", seg=44)
    for i, (x, z, r, c) in enumerate(((-30, 26, 42, "#8a4448"), (34, 22, 38, "#94504c"), (-24, -34, 33, "#a0645a"), (32, -36, 30, "#a86e60"))):
        m.ball(x, 16, z, r, c, ry=r * 0.86, seg=18).ring(x, 20, z, r * 0.98, 3, "#b08058", seg=28).cyl(x, 16 + r * 0.8, z, r * 0.42, 5, "#c8c0b4", seg=14)
        for q in range(3): m.box(x, 21 + r * 0.8, z, r * 0.7, 2, 3.4, "#6a5a58", rot=60 * q + 15 * i)
    for i, (x, z, a) in enumerate(around(10, 86, 18)):
        m.add("disc", "#b08058", r=5, h=54, x=round(x, 1), y=10, z=round(z, 1), pitch=90, rot=a, seg=9).cyl(x * 1.28, 4, z * 1.28, 12, 14, "#c0b8ac" if i % 2 else "#8a9a9c", seg=12).cyl(x * 1.28, 18, z * 1.28, 9, 1.6, "#ff9080" if i % 3 == 0 else "#5a3a40", seg=12, emit=0.35 if i % 3 == 0 else None)
    m.ring(0, 40, -8, 16, 6, "#b08058", seg=22, rot=0, pitch=90).ring(4, 40, 4, 20, 6, "#a0705a", seg=22, rot=60, pitch=90)
    s.sight(m, "Das Große Herz", "The Great Heart", 130, "round", ["beacon x=-30 y=54 z=26 size=60 rate=-0.9 color=#ff6060 alpha=0.26", "beacon x=34 y=52 z=22 size=54 rate=-0.9 phase=0.5 color=#ff8060 alpha=0.26", "ring x=0 y=30 z=0 from=30 len=86 rate=0.9 color=#ff8070 alpha=0.16",
        "steam x=0 y=58 z=-8 size=14 every=0.5 rise=16 alpha=0.22"])

    # ------------------------------------------------------------------------------------------------ the queen's skep
    m = Model("lm_queenskep", "The queen's skep: coils of straw as high as a tower, comb gardens round it, flowers at the paths' ends")
    for i in range(9): m.cyl(0, 9 * i, 0, 60 * math.cos(i * 0.165), 10, "#a8843c" if i % 2 else "#c0a058", r2=60 * math.cos(i * 0.165) - 3, seg=22)
    m.cyl(0, 80, 0, 12, 5, "#5a4426", seg=10).cyl(0, 85, 0, 8, 1.4, "#ffe070", seg=10, emit=0.5).box(0, 4, -58, 20, 13, 9, "#5a4426").box(0, 6, -63, 12, 8, 2, "#ffd060", emit=0.4)
    for i, (x, z, a) in enumerate(around(6, 92, 30)):
        for q, (u, v, b) in enumerate([(0, 0, 0)] + around(6, 17.5, 0)): m.cyl(x + u, 0, z + v, 9.6, 4 + (i + q * 3) % 5, ["#8a6a30", "#b08a44", "#5a7a40"][(i + q) % 3], seg=6)
    for i, (x, z, a) in enumerate(around(6, 96, 0)):
        c = ["#8a6ab0", "#b0688a", "#7078b8"][i % 3]
        m.box(x * 0.78, 0, z * 0.78, 6, 1.4, 46, "#9a8a60", rot=a)
        for u, v, b in around(6, 11, 15): m.ball(x * 1.14 + u, 9, z * 1.14 + v, 7, c, ry=2, seg=8)
        m.ball(x * 1.14, 10, z * 1.14, 5.4, "#e0b850", ry=3.4, seg=8)
    s.sight(m, "Der Königinnenkorb", "The Queen's Skep", 130, "bare", ["beacon x=0 y=90 z=0 size=40 rate=-0.24 color=#ffd870 alpha=0.36", "run x=0 y=60 z=0 len=78 n=7 rate=0.16 size=6 color=#ffe080 alpha=0.55", "run x=0 y=40 z=0 len=104 n=6 rate=-0.11 size=6 color=#ffe080 alpha=0.5"])

    # ------------------------------------------------------------------------------------------ the meridian circle
    m = Model("lm_meridian", "The meridian circle: a graduated hoop round a dark sphere, the line of noon through everything")
    m.cyl(0, 0, 0, 126, 3, "#241d36", seg=42).ring(0, 6, 0, 118, 6, "#5a4a78", seg=48).ring(0, 10, 0, 100, 2.4, "#c09a48", seg=48)
    for i, (x, z, a) in enumerate(around(48, 109)): m.box(x, 8, z, 2, 2, 16 if i % 4 == 0 else 8, "#e0c070" if i % 4 == 0 else "#9486b4", rot=a, emit=0.3 if i % 12 == 0 else None)
    m.ball(0, 34, 0, 40, "#2c2444", ry=38, seg=24).ring(0, 36, 0, 47, 3.4, "#9486b4", seg=34, pitch=90).ring(0, 36, 0, 47, 3.4, "#c09a48", seg=34, pitch=90, rot=90)
    m.ring(0, 36, 0, 62, 3, "#7c6a9c", seg=36, group="spin", spin=9)
    for x, z, a in around(3, 62): m.ball(x, 36, z, 9, ["#c09a48", "#9486b4", "#6a7ab0"][int(a) // 120], seg=10, group="spin", spin=9)
    m.box(0, 3.4, 0, 5, 1.6, 246, "#e0a0ff", emit=0.3)
    for z in (-132, 132): m.box(0, 0, z, 26, 26, 16, "#5a4a78", taper=0.3).box(0, 26, z, 8, 14, 8, "#c09a48", taper=0.5).light(0, 42, z, 2.6, "#e0a0ff")
    s.sight(m, "Der Meridiankreis", "The Meridian Circle", 142, "ring", ["run x=0 y=8 z=-120 x2=0 y2=8 z2=120 n=5 rate=0.2 size=11 color=#e0b0ff alpha=0.5", "beacon x=0 y=74 z=0 size=60 rate=-0.12 color=#c090ff alpha=0.26", "beacon x=0 y=44 z=-132 size=16 rate=0.5 color=#ffd070", "beacon x=0 y=44 z=132 size=16 rate=0.5 phase=0.5 color=#ffd070"])

    # ------------------------------------------------------------------------------------------- the examination dock
    m = Model("lm_examdock", "The examiners' dock: a trader's ship in a grid of white lines, arms with gauges over it, lamps all round")
    m.box(0, 0, 0, 196, 3, 236, "#3a3c36")
    for i in range(7): m.box(-90 + 30 * i, 3, 0, 1.6, 0.8, 226, "#a0a298")
    for i in range(8): m.box(0, 3, -105 + 30 * i, 188, 0.8, 1.6, "#a0a298")
    m.hull(0, 14, 0, 176, 46, 26, "shell", "#8a6a4c", round=3).box(0, 26, 34, 24, 10, 50, "#a08060", taper=0.2).box(0, 26, -36, 18, 8, 20, "#6a5a48", taper=0.3).box(0, 31, -46, 13, 2, 3, "#ffe0a0", emit=0.4).box(16, 24, 0, 3, 2, 92, "#6a4a34", mirror=1)
    for i, z in enumerate((-66, -14, 38)):
        x = -1 if i % 2 else 1
        m.box(x * 78, 3, z, 20, 34, 20, "#7a7c74", taper=0.15).box(x * 44, 34, z, 76, 5, 8, "#8c8e86").cyl(x * 12, 26, z, 12, 9, "#c0563a", seg=14).cyl(x * 12, 40, z, 12, 2, "#2c2e28", seg=16).box(x * 12 + 3, 42, z - 3, 2, 1, 12, "#ffd0b0", rot=40 * i + 20, emit=0.4)
    for i, (x, z) in enumerate(((-88, -108), (88, -108), (-88, 108), (88, 108))): m.box(x, 3, z, 7, 50, 7, "#565c60", taper=0.3).box(x * 0.93, 53, z * 0.95, 22, 4, 12, "#33352f", rot=45 if x * z > 0 else -45).box(x * 0.9, 57, z * 0.93, 17, 1.4, 8, "#f8ffd0", rot=45 if x * z > 0 else -45, emit=0.7)
    m.box(-78, 3, 88, 26, 12, 30, "#c0563a").box(-78, 15, 88, 22, 1.4, 26, "#33352f").box(80, 3, 80, 22, 16, 44, "#7a7c74").box(80, 19, 80, 18, 1.4, 6, "#a0a298")
    s.sight(m, "Das Prüfdock", "The Examination Dock", 144, "pad", ["run x=-60 y=30 z=-14 x2=60 y2=30 z2=-14 n=3 rate=0.3 size=10 color=#ff8060 alpha=0.5", "beam x=0 y=40 z=0 len=88 arms=1 rate=0.14 size=8 color=#f0ffd0", "beacon x=-88 y=60 z=-108 size=22 rate=-0.06 color=#f8ffd0 alpha=0.3", "beacon x=88 y=60 z=108 size=22 rate=-0.07 color=#f8ffd0 alpha=0.3"])

    # ---------------------------------------------------------------------------------------------------- the anchor
    m = Model("lm_greatanchor", "The ring's anchor in the glass: a shank with houses on it, two flukes, the chain running off into the ground")
    m.box(0, 10, -8, 24, 22, 190, "#5a5c62", taper=0.2).box(0, 32, -8, 10, 3, 176, "#8a5a3c")
    P = [(0, 104), (-34, 96), (-68, 72), (-90, 34), (-104, 38), (-96, -14), (-62, 24), (-74, 30), (-54, 54), (-28, 72), (0, 78)]
    m.plate(P + [(-x, z) for x, z in reversed(P[1:-1])], 16, 20, "#64666e").plate([(-96, 0), (-84, 26), (-98, 30)], 28, 3, "#a87040").plate([(96, 0), (84, 26), (98, 30)], 28, 3, "#a87040")
    m.box(0, 12, -80, 116, 15, 15, "#6e7078", taper=0.15).ball(-60, 20, -80, 11, "#8a5a3c", seg=10).ball(60, 20, -80, 11, "#8a5a3c", seg=10).ring(0, 20, -116, 20, 6, "#7a7c84", seg=22)
    for i, (x, z, a) in enumerate(((26, -132, 60), (54, -120, 110), (82, -110, 60), (106, -94, 130))): m.ring(x, 9, z, 14, 5, "#7a7c84" if i % 2 else "#5a5c62", seg=16, rot=a, pitch=90 if i % 2 else 0)
    for i in range(6): m.box(15 if i % 2 else -15, 24, -62 + 24 * i, 13, 14, 15, ["#7c6a58", "#8a7a68", "#6a6058"][i % 3], taper=0.15).box(22 if i % 2 else -22, 29, -62 + 24 * i, 1.4, 4, 7, "#ffd090", emit=0.6)
    for x, z in ((-70, 50), (70, 50), (0, 92)): m.box(x, 26, z, 16, 13, 16, "#7c6a58", taper=0.2).light(x, 41, z, 2, "#ffd090")
    s.sight(m, "Der Ringanker", "The Ring's Anchor", 140, "bare", ["spark x=0 y=30 z=-100 size=16 rate=0.27 color=#ffd0a0 alpha=0.6", "beacon x=0 y=44 z=92 size=18 rate=0.5 color=#ff5040", "run x=0 y=37 z=-90 x2=0 y2=37 z2=76 n=5 rate=0.14 size=8 color=#ffd090 alpha=0.4"])

    # ------------------------------------------------------------------------------------------------ the wall's crown
    m = Model("lm_wallcrown", "The wall across the gate, its crown: three teeth of concrete, a gap still open, cranes, a tide of moulds")
    for i, (x, h) in enumerate(((-92, 44), (-30, 58), (92, 36))):
        m.box(x, 0, 6, 54, h * 0.4, 92, "#4c4a4a").box(x, h * 0.4, 12, 50, h * 0.6, 58, "#7c7a78" if i % 2 else "#706e6c", taper=0.14).box(x, h, 10, 36, 3, 38, "#565452")
        for q in range(5): m.cyl(x - 16 + 8 * q, h + 2, 10, 1.2, 12, "#b0622c", seg=5)
        m.box(x, h * 0.5, -21, 40, 4, 5, "#ffe0a0", emit=0.35)
    m.box(31, 0, 6, 52, 9, 92, "#3a3838")
    for i in range(5):
        for j in range(3): m.cyl(12 + 9.5 * i, 9, -20 + 26 * j, 1.1, 20 + 6 * ((i + j) % 3), "#b0622c", seg=5)
    m.box(31, 9, 40, 48, 22, 6, "#a8683a")
    for x, z, q in ((-60, -78, 24), (62, 78, 196)):
        m.box(x, 0, z, 18, 6, 18, "#565452").box(x, 6, z, 8, 84, 8, "#c0862c", taper=0.3).box(x + 30 * math.sin(math.radians(q + 90)), 88, z - 30 * math.cos(math.radians(q + 90)), 106, 5, 7, "#c89030", rot=q).box(x - 18 * math.sin(math.radians(q + 90)), 82, z + 18 * math.cos(math.radians(q + 90)), 16, 12, 12, "#565452", rot=q).light(x, 96, z, 2.2, "#ff5040")
    for i in range(6): m.box(-100 + 26 * i, 0, 86, 20, 9 + 5 * (i % 2), 26, "#a8683a" if i % 3 else "#8a8682", rot=(i * 13) % 9 - 4)
    for i in range(5): m.cyl(-20 + 28 * i, 0, -86, 10, 3, "#8a8682", seg=3, rot=i * 40).cyl(-20 + 28 * i, 3, -86, 4, 12, "#a09c96", seg=6)
    s.sight(m, "Die Mauerkrone", "The Crown of the Wall", 142, "pad", ["spark x=24 y=30 z=-10 size=17 rate=0.25 color=#b8dcff alpha=0.65", "beacon x=-60 y=98 z=-78 size=16 rate=0.6 color=#ff5040", "beacon x=62 y=98 z=78 size=16 rate=0.6 phase=0.4 color=#ff5040", "steam x=40 y=14 z=20 size=22 every=0.6 rise=9 color=#a09a90 alpha=0.22"])

    # ------------------------------------------------------------------------------------------------ the frost ring
    m = Model("lm_frostring", "The frost people's hall: blocks of ice set up in three rings, tents between, a great fire in the middle")
    m.disk(118, 114, 0, 5, "#3a3a3e", n=28, wob=0.05)
    for ring, (n, r, h) in enumerate(((22, 106, 20), (15, 74, 30))):
        for i, (x, z, a) in enumerate(around(n, r, 6 * ring)):
            if i in ((0, 11) if ring == 0 else (0,)): continue
            m.box(x, 2, z, 25, h + (i * 7) % 11, 11, "#7fa0b4" if i % 3 else "#a0bcc8", rot=a + (i * 5) % 9 - 4, surf="crystal")
    for i, (x, z, a) in enumerate(around(9, 90, 20)): m.cyl(x, 2, z, 12, 18, ["#8a5236", "#6a5c54", "#7a6a4c"][i % 3], seg=4, rot=a + 45, r2=1).light(x * 0.86, 7, z * 0.86, 1.8, "#ffd090")
    m.cyl(0, 2, 0, 40, 3, "#55504c", seg=18)
    for x, z, a in around(8, 44, 22): m.cyl(x, 2, z, 7, 46, "#8fb0c0", seg=6, surf="crystal").box(x * 0.62, 46, z * 0.62, 3, 3, 42, "#6a5c54", rot=a)
    m.ring(0, 48, 0, 13, 3, "#6a5c54", seg=14).cyl(0, 5, 0, 16, 4, "#4a3a30", seg=10).ball(0, 9, 0, 10, "#ff9040", ry=5, seg=10, emit=0.7)
    s.sight(m, "Die Frosthalle", "The Frost Hall", 128, "bare", ["fire x=0 y=14 z=0 size=17 every=0.1", "steam x=0 y=40 z=0 size=24 every=0.3 rise=18 color=#8a8a90 alpha=0.28", "beacon x=0 y=20 z=0 size=84 rate=-0.35 color=#ffa050 alpha=0.26"])


def build():
    s = Set()
    ships(s)
    sights(s)
    more(s)
    return s
