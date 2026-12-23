"""Part one, Solenne: the Directorate's fleet, the trade of its worlds, the raiders of the belt, the Tessellate."""
import math
from .kit import Model, Set, around, star

WHITE, NAVY, GOLD, STEEL, DARK = "#b4bcc8", "#2c3a5e", "#c89a3c", "#7c8696", "#3a4250"


def ships(s):
    # ------------------------------------------------------------------------------- the Directorate's fleet
    m = Model("cap_carrier", "Fleet carrier of the Directorate: an angled flight deck over a broad hull, the island to starboard")
    m.hull(0, 0, 0, 410, 84, 34, "hex", WHITE, round=4)
    m.hull(0, -6, 10, 360, 110, 20, "box", STEEL, round=3)
    m.plate([(-46, -196), (26, -204), (50, -160), (50, 40), (64, 74), (64, 182), (-46, 190), (-66, 120), (-66, -40)], 18, 6, "#454e66")
    m.box(-14, 21, -10, 3, 1, 350, GOLD, emit=0.3).box(12, 21, -30, 2, 1, 300, "#8f97a6")
    for i in range(9): m.box(-14, 21.2, -170 + 40 * i, 16, 0.8, 3, "#c6ccd6")
    m.box(-34, 21, 30, 3, 0.8, 250, "#8f97a6", rot=9)
    for z in (-120, -20, 110): m.box(34, 20.6, z, 24, 1, 30, "#2c3446")
    for i in range(7): m.plate([(0, -9), (7, 6), (0, 3), (-7, 6)], 23, 2.4, "#aab2c0", x=38 if i % 2 else 26, z=-160 + 27 * i, rot=-30)
    m.box(52, 20, 64, 20, 22, 86, WHITE, taper=0.12).box(52, 42, 54, 16, 12, 40, "#c4cad4", taper=0.2).box(52, 48, 32, 12, 3, 4, "#ffd890", emit=0.7)
    m.cyl(52, 54, 72, 3, 26, STEEL, seg=6).cyl(52, 60, 72, 11, 2, "#aab2c0", seg=12)
    for x, z in ((-62, -30), (-62, 100), (62, -120), (62, 150)): m.turret(x, 12, z, 9, WHITE, DARK)
    for x in (-42, -15, 15, 42): m.engine(x, 0, 206, 11, 28, "#ffc070", DARK, mirror=0)
    m.grb(0, 14, 196, 90, 24, 20, 6, STEEL)
    m.light(-46, 22, -192, 2.5, "#ff5040").light(48, 22, -168, 2.5, "#60ff90").light(52, 88, 72, 2.5, "#ff5040").light(-46, 22, 188, 2.5, "#ffc040", mirror=1).light(-66, 22, 40, 2.2, "#ffc040")
    s.capital(m, "fleet", "war", 18, 0.6, guns="#a8ccff", turrets=[(-62, -40, 20), (-62, 90, 20), (62, -130, 20), (62, 140, 20)])

    m = Model("cap_cruiser", "Cruiser of the Directorate: a hammer bow, three great turrets on its line, short wings")
    m.hull(0, 0, 0, 324, 82, 32, "hammer", WHITE, round=3)
    m.hull(0, 10, 40, 220, 44, 26, "box", NAVY, round=4)
    m.box(0, 16, -118, 74, 5, 34, NAVY).box(0, 15, -140, 60, 3, 6, GOLD, emit=0.3)
    m.wing(24, 2, 88, 56, 104, 44, 34, NAVY, thick=7, stripe=GOLD)
    m.turret(0, 18, -96, 15, WHITE, DARK, n=3).turret(0, 22, -44, 14, WHITE, DARK, n=3).turret(0, 24, 94, 14, WHITE, DARK, n=3, back=True)
    m.box(0, 22, 26, 34, 20, 56, "#c4cad4", taper=0.25).box(0, 42, 16, 22, 12, 24, WHITE, taper=0.2).box(0, 46, 5, 16, 3, 3, "#ffd890", emit=0.7)
    m.cyl(0, 54, 30, 2, 26, STEEL, seg=6).box(0, 66, 30, 20, 2, 4, STEEL)
    m.box(27, 12, -10, 5, 3, 170, GOLD, emit=0.22, mirror=1)
    m.grb(0, 22, 130, 40, 50, 26, 5, STEEL).grb(0, 15, -20, 50, 120, 24, 4, STEEL)
    m.engine(0, 2, 166, 14, 28, "#ffc070", DARK).engine(28, 0, 160, 10, 24, "#ffb050", DARK)
    m.light(38, 10, -140, 2.5, "#ffc040", mirror=1).light(78, 6, 108, 2.4, "#ff5040").light(-78, 6, 108, 2.4, "#60ff90").light(0, 82, 30, 2.2, "#ff5040")
    s.capital(m, "fleet", "war", 22, 1.0, guns="#a8ccff", turrets=[(0, -122, 30), (0, -70, 32), (0, 120, 34), (30, 20, 20), (-30, 20, 20)])

    m = Model("cap_frigate", "Frigate of the Directorate: a slender hull between two outrigger pods")
    m.hull(0, 0, 0, 236, 38, 24, "needle", WHITE, round=3, seg=10)
    m.hull(40, -2, 34, 116, 18, 16, "cigar", NAVY, mirror=1)
    m.wing(10, 0, 30, 34, 54, 40, 8, STEEL, thick=5).wing(10, 0, 74, 34, 30, 20, 10, STEEL, thick=4)
    m.box(0, 10, 10, 16, 8, 90, NAVY, taper=0.2).box(0, 17, 0, 12, 9, 26, "#c4cad4", taper=0.3).box(0, 22, -11, 8, 2, 2, "#ffd890", emit=0.7)
    m.turret(0, 9, -52, 9, WHITE, DARK).turret(0, 16, 62, 8, WHITE, DARK, back=True)
    m.box(0, 10, -84, 10, 2, 5, GOLD, emit=0.3).grb(0, 10, 90, 16, 40, 14, 3.4, STEEL)
    m.engine(0, 0, 118, 9, 20, "#ffc070", DARK).engine(40, -2, 96, 6, 14, "#ffb050", DARK)
    m.light(49, 0, -20, 2, "#ff5040").light(-49, 0, -20, 2, "#60ff90").light(0, 28, 12, 2, "#ffc040")
    s.capital(m, "fleet", "escort", 26, guns="#a8ccff", turrets=[(0, -68, 16), (0, 76, 20), (40, 0, 8), (-40, 0, 8)])

    # -------------------------------------------------------------------------------- the trade of the worlds
    m = Model("cap_freighter", "Container freighter: a spine full of boxes between the bridge and the drives")
    m.box(0, -8, 4, 14, 14, 330, "#5a544c").hull(0, 0, -172, 70, 56, 34, "hex", "#8c8474", round=4)
    m.box(0, 14, -168, 34, 12, 30, "#a09682", taper=0.25).box(0, 20, -184, 24, 3, 3, "#ffe0a0", emit=0.7)
    tones = ["#7a4630", "#35606a", "#94783c", "#6c7078", "#5a3a34", "#48684c", "#8a8272"]
    for i in range(9):
        for sx in (-1, 1):
            if m.r.random() < 0.08: continue
            m.box(sx * 22, -8 + m.r.choice((0, 0, 3)), -118 + 27 * i, 27, 24, 25, m.r.choice(tones))
            if m.r.random() < 0.7: m.box(sx * 47, -8, -118 + 27 * i, 20, 17, 25, m.r.choice(tones))
    m.box(0, 7, -10, 6, 4, 250, "#3c3832").box(0, -8, 150, 92, 34, 46, "#7a7264", taper=0.12).box(0, 26, 150, 44, 14, 30, "#5a544c")
    for i in range(3): m.cyl(-26 + 26 * i, 20, 160, 5, 26, "#4a443c", seg=8)
    m.engine(0, 6, 184, 14, 30, "#ffa050", "#3c3832").engine(32, 4, 182, 11, 26, "#ffa050", "#3c3832")
    m.light(28, 12, -196, 2.2, "#ff5040").light(-28, 12, -196, 2.2, "#60ff90").light(46, 28, 134, 2.4, "#ffb040", mirror=1).light(0, 14, 0, 2, "#ffb040")
    s.capital(m, "trade", "cargo", 16)

    m = Model("cap_gastanker", "Gas tanker from Vael: five pressure spheres on an open frame")
    m.box(20, -10, 6, 7, 8, 290, "#6a7078", mirror=1).box(0, -10, 6, 47, 5, 270, "#40464e")
    for i in range(5):
        z = -98 + 48 * i
        m.ball(0, 6, z, 25, "#a89c84", seg=14).ring(0, 7, z, 25.6, 1.8, "#8a5a34", seg=24).box(0, 28, z, 7, 5, 7, "#5a6068").box(0, 29, z + 24, 4, 3, 44, "#8a5a34")
    m.hull(0, 0, -148, 56, 52, 26, "wedge", "#8a909a", round=4).box(0, 11, -140, 26, 10, 18, "#a4aab2", taper=0.3).box(0, 16, -150, 18, 2.5, 2.5, "#ffe0a0", emit=0.7)
    m.box(0, -8, 150, 70, 30, 40, "#6a7078", taper=0.15).grb(0, 22, 150, 50, 30, 16, 6, "#8a909a")
    m.engine(20, 4, 180, 12, 26, "#ffa050", "#40464e")
    m.light(0, 36, -98, 2.2, "#ff5040").light(0, 36, 94, 2.2, "#ff5040").light(28, 4, -120, 2, "#ffb040", mirror=1)
    s.capital(m, "trade", "cargo", 17, 0.8)

    m = Model("cap_colony", "Colony ship, now a hospital: a white spindle through a turning wheel with gardens")
    m.hull(0, 0, 0, 440, 44, 36, "cigar", "#c0c4c0", round=3, seg=12)
    m.hull(0, 6, -140, 90, 62, 26, "blob", "#a8b0b0", seg=12).box(0, 20, -160, 26, 6, 14, "#c0c4c0", taper=0.3).box(0, 22, -168, 18, 2.5, 2.5, "#ffe0a0", emit=0.7)
    m.ring(0, 0, 0, 104, 11, "#b0b6b6", seg=36, group="spin", spin=5)
    m.ring(0, 9, 0, 104, 3.4, "#ffe6b0", seg=36, emit=0.32, group="spin", spin=5)
    for x, z, a in around(6, 58): m.box(x, -4, z, 9, 8, 84, "#8a9294", rot=a, group="spin", spin=5)
    for x, z, a in around(6, 104, 30): m.dome(x, 7, z, 17, "#4c7a52", ry=12, group="spin", spin=5)
    m.cyl(0, 10, 0, 28, 16, "#c0c4c0", seg=16).box(0, 26, 0, 30, 1.5, 9, "#4aa070", emit=0.25).box(0, 26, 0, 9, 1.5, 30, "#4aa070", emit=0.25)
    m.box(0, -14, 160, 76, 28, 60, "#8a9294", taper=0.2).grb(0, 14, 158, 56, 46, 18, 6, "#a8b0b0")
    m.engine(0, 0, 214, 13, 30, "#9fd8ff", "#5a6264").engine(27, 0, 206, 10, 26, "#9fd8ff", "#5a6264")
    m.light(0, 24, -196, 2.4, "#ff5040").light(38, 16, 180, 2.4, "#ffb040", mirror=1)
    s.capital(m, "trade", "cargo", 15, 0.35)

    # ------------------------------------------------------------------------------------- the belt's raiders
    m = Model("cap_corsair", "Raider of the belt: two hulls of different wrecks welded together behind a ram")
    m.hull(-14, 0, 0, 236, 56, 30, "wedge", "#6e3426", round=3).hull(26, 2, 34, 164, 40, 28, "cigar", "#7a6a48", round=3)
    m.add("cone", "#8a8a88", r=13, len=62, x=-14, z=-138, y=-1, seg=8).ring(-14, 0, -112, 15, 3, "#5a5a58", seg=12, pitch=90)
    m.plate([(-52, -30), (-26, -46), (-20, 10), (-44, 26)], 15, 3, "#8c4a32").plate([(8, -20), (40, -28), (46, 24), (12, 30)], 17, 3, "#4c5450").plate([(-34, 40), (2, 34), (6, 80), (-30, 88)], 16, 3, "#94602c")
    m.wing(-34, 0, 60, 58, 60, 22, 30, "#5a2a20", thick=5, mirror=0, rot=180, stripe="#a8a498")
    m.box(62, 0, 20, 44, 6, 8, "#4c5450", rot=-20).box(82, 0, 4, 8, 6, 46, "#4c5450", rot=-20).box(86, 2, -22, 18, 8, 10, "#94602c", rot=-20)
    m.box(-12, 14, 30, 26, 16, 44, "#8a5038", taper=0.25).box(-12, 24, 9, 18, 3, 3, "#ffb050", emit=0.7).cyl(-20, 28, 44, 1.8, 30, "#5a5a58", seg=6)
    m.turret(-14, 14, -44, 13, "#8a5038", "#2c2824").turret(28, 17, 0, 10, "#7a6a48", "#2c2824", n=1).turret(26, 17, 78, 10, "#7a6a48", "#2c2824", back=True)
    m.grb(-14, 13, 84, 40, 60, 26, 5, "#5a5a58")
    m.engine(-30, 0, 122, 13, 26, "#ff7a38", "#2c2824", mirror=0).engine(-4, 0, 124, 9, 22, "#ff7a38", "#2c2824", mirror=0).engine(28, 2, 120, 15, 28, "#ffb060", "#2c2824", mirror=0)
    m.light(-14, 6, -104, 2.4, "#ff4030").light(86, 12, -26, 2.2, "#ffb040").light(-88, 4, 66, 2.2, "#ff4030").light(-20, 60, 44, 2, "#ff4030")
    s.capital(m, "raiders", "war", 23, guns="#ffb070", turrets=[(-14, -66, 22), (28, -20, 24), (26, 96, 24), (-40, 30, 16)])

    m = Model("cap_reaver", "Raiding cutter: an arrow under two ragged plate sails")
    m.hull(0, 0, 0, 212, 44, 22, "arrow", "#5c4a3a", round=3)
    m.wing(10, 6, 6, 70, 76, 26, 62, "#7e3a28", thick=4, stripe="#b0a48c").wing(10, 2, 70, 40, 40, 16, 26, "#3c6460", thick=4)
    m.box(38, 9, 24, 26, 2, 16, "#94602c", rot=30).box(-44, 9, 34, 20, 2, 22, "#4c5450", rot=-38)
    m.box(0, 9, 20, 14, 11, 40, "#7a6248", taper=0.3).box(0, 15, 1, 9, 2.5, 2.5, "#ffb050", emit=0.7).turret(0, 9, -26, 9, "#7a6248", "#2c2824")
    m.cyl(0, 6, 62, 11, 10, "#4c5450", seg=8).engine(12, 0, 106, 9, 24, "#ff7a38", "#2c2824")
    m.light(82, 6, 66, 2, "#ff4030", mirror=1).light(0, 8, -96, 2, "#ffb040")
    s.capital(m, "raiders", "escort", 28, guns="#ffb070", turrets=[(0, -44, 14), (30, 0, 10), (-30, 0, 10)])

    # ------------------------------------------------------------------------------------------ the Tessellate
    m = Model("cap_weaver", "Weaver of the Tessellate: hexagon frames strung along a gold crystal, still being built")
    m.crystal(0, 0, 0, 24, 300, "#b08c4c", seg=6, emit=0.12).crystal(0, 6, -30, 13, 210, "#ff70d8", seg=4, emit=0.4)
    for i, (z, r) in enumerate(((-86, 40), (-30, 72), (34, 94), (96, 62))):
        m.ring(0, 0, z, r, 5, "#8a7448", seg=6, rot=30).ring(0, 3, z, r * 0.8, 2, "#ff70d8", seg=6, emit=0.3)
        for x, q, a in around(6, r * 0.5): m.box(x, -2, z + q, 4, 4, r, "#6a5a80", rot=a)
        for x, q, a in around(6, r, 30): m.crystal(x, 4, z + q, 6, 26, "#d0b070", seg=4, rot=a, emit=0.2)
    m.engine(0, 0, 138, 8, 18, "#ff80e0", "#6a5a80")
    m.light(0, 14, -140, 2.6, "#ff90e8").light(94, 8, 34, 2.4, "#ffd080", mirror=1).light(62, 6, 96, 2.2, "#ffd080", mirror=1)
    s.capital(m, "swarm", "war escort", 20, guns="#ff90e0", turrets=[(0, -120, 10), (72, -30, 8), (-72, -30, 8), (94, 34, 8), (-94, 34, 8)])


def sights(s):
    # -------------------------------------------------------------------------------- a cruiser that came down
    m = Model("lm_wreck", "A cruiser of the Directorate that came down here and broke in two")
    m.hull(-8, 6, -84, 150, 70, 34, "hammer", "#7e8490", round=3, rot=-9, roll=11).box(-10, 22, -112, 62, 4, 26, NAVY, rot=-9, roll=11).turret(-6, 24, -78, 14, "#8e94a0", "#24282e", n=3)
    m.hull(22, 4, 88, 126, 66, 36, "box", "#747a86", round=4, rot=17, roll=-9).box(22, 20, 74, 34, 18, 48, "#8e94a0", rot=17, roll=-9, taper=0.25).box(24, 21, 84, 30, 8, 90, NAVY, rot=17, roll=-9)
    for i, z in enumerate((-14, 0, 14, 27)): m.ring(4 + 3 * i, -2, z, 31 - 2 * (i % 2), 2.2, "#4a4e58", seg=16, pitch=90, rot=5 * i)
    m.box(6, 2, 8, 9, 6, 60, "#3a3e46", rot=8)
    m.wing(-52, 2, 66, 62, 80, 36, 30, "#3a4668", thick=6, mirror=0, rot=200).box(96, 0, -30, 40, 5, 58, "#565c68", rot=38, roll=8).box(-104, 0, -20, 26, 6, 40, "#565c68", rot=-24)
    for x, z, r in ((14, 156, 12), (40, 150, 9)): m.cyl(x, 0, z, r, 22, "#30343a", seg=10, pitch=70)
    m.grb(0, 1, 10, 210, 190, 46, 6, "#4e525c").grb(30, 1, -20, 120, 60, 26, 8, "#30343a")
    m.light(-12, 27, -124, 2, "#ff5040")
    s.sight(m, "Wrack der Unbeugsam", "Wreck of the Unbending", 156, "bare", ["scorch len=170 alpha=0.75", "fire x=8 y=10 z=6 size=13 every=0.16", "steam x=2 y=16 z=2 size=20 every=0.22 rise=16 color=#3a3634 alpha=0.6",
            "steam x=26 y=24 z=96 size=13 every=0.34 color=#4a4644 alpha=0.5", "spark x=-14 y=24 z=-70 size=16 rate=0.3 color=#b8d8ff", "beacon x=-12 y=28 z=-124 size=14 rate=0.4 color=#ff5040"])

    # ------------------------------------------------------------------------------------------ the rocket
    m = Model("lm_launchpad", "Launch complex: the pad with its tower, tanks, the assembly hall and the crawler's way between")
    m.cyl(0, 0, -30, 48, 7, "#6a6a68", seg=20).cyl(0, 7, -30, 30, 1, "#2c2a28", seg=16).box(0, 0.5, -96, 26, 2, 90, "#24221f")
    for x in (-18, 18): m.box(x, 0, 62, 12, 3, 140, "#7c7a72")
    m.box(0, 0, 118, 92, 46, 52, "#8a8c90").box(0, 46, 118, 94, 5, 54, "#565c64").box(0, 0, 91, 40, 40, 3, "#2c3440").box(-30, 51, 118, 3, 3, 40, "#c89a3c", emit=0.2).box(30, 51, 118, 3, 3, 40, "#c89a3c", emit=0.2)
    m.box(-40, 0, -30, 15, 104, 15, "#a0482c", taper=0.25).grb(-40, 104, -30, 12, 12, 8, 4, "#a0482c")
    for y in (40, 62, 84): m.box(-24, y, -30, 24, 4, 6, "#8a8c90")
    for x, z in ((56, -88), (-62, -92), (66, 26)): m.box(x, 0, z, 4, 112, 4, "#8a8c90", taper=0.6).light(x, 114, z, 2, "#ff5040")
    for x, z in ((94, -58), (94, -14)): m.ball(x, 20, z, 21, "#a4a8ac").ring(x, 20, z, 21.5, 1.3, "#565c64", seg=20).box(x, 0, z, 26, 6, 26, "#565c64")
    m.box(64, 3, -36, 40, 4, 4, "#c89a3c").box(-96, 0, 30, 34, 14, 26, "#7c7a72", taper=0.3).box(-98, 0, -20, 26, 10, 20, "#7c7a72", taper=0.3).cyl(-100, 0, 76, 15, 18, "#8a8c90", seg=14)
    m.grb(-96, 1, 40, 40, 120, 18, 5, "#565c64").light(20, 9, 0, 2, "#ffe0a0", mirror=1).light(26, 9, -66, 2, "#ffe0a0", mirror=1)
    s.sight(m, "Startrampe", "Launch Complex", 140, "pad", ["launch model=lm_rocket x=0 y=8 z=-30 high=40 at=0.3", "steam x=8 y=10 z=-30 size=9 every=0.35 pulse=5 alpha=0.35", "beacon x=0 y=54 z=118 size=16 rate=0.6 color=#ff5040",
            "beacon x=-40 y=108 z=-30 size=14 rate=0.6 phase=0.5 color=#ff5040"])
    m = Model("lm_rocket", "The rocket of the launch complex (its nose forwards; the act stands it up)")
    m.engine(0, 0, 6, 10, 62, "#ffb060", "#b8bcc2", r2=11, seg=14).add("cone", "#9a4a30", r=10, len=24, z=-37, seg=14).ring(0, 0, -8, 10.6, 1, "#30343a", seg=16, pitch=90).ring(0, 0, 16, 11, 1, "#30343a", seg=16, pitch=90)
    for x, y in ((14, 0), (-14, 0), (0, 14), (0, -14)): m.engine(x, y, 16, 4.6, 40, "#ffb060", "#a0a4aa", mirror=0).add("cone", "#9a4a30", r=4.6, len=12, x=x, y=y, z=-10, seg=10)
    m.wing(8, 0, 30, 18, 20, 9, 10, "#9a4a30", thick=2).fin(0, 8, 30, 18, 20, 9, 10, "#9a4a30", thick=2)
    s.sights.append(m)

    # ------------------------------------------------------------------------------------------- the giant dish
    m = Model("lm_dish", "A radio dish as wide as a village, its feed turning over it")
    m.ring(0, 6, 0, 120, 7, "#6a6458", seg=40).cyl(0, 0, 0, 118, 5, "#4a4640", seg=36)
    for i, (r, y) in enumerate(((106, 27), (92, 21), (77, 16), (62, 12), (46, 9), (30, 7.5), (14, 7))): m.ring(0, y, 0, r, 8.6, "#9a9c98" if i % 2 == 0 else "#7e807e", seg=36)
    for x, z, a in around(16, 66): m.box(x, 14, z, 1.6, 2, 92, "#54565a", rot=a)
    for x, z, a in around(12, 122, 15): m.box(x, 0, z, 7, 34, 9, "#5c5850", rot=a, taper=0.4)
    for x, z, a in around(3, 52): m.box(x, 52, z, 3, 3, 108, "#8c6a3c", rot=a, group="spin", spin=9)
    m.box(0, 52, 0, 20, 16, 20, "#a88040", taper=0.4, group="spin", spin=9).cyl(0, 68, 0, 5, 12, "#5a5e62", seg=8).light(0, 82, 0, 2.4, "#ff5040")
    m.box(-92, 0, 104, 40, 14, 24, "#7c7a72", taper=0.2, rot=-40).box(98, 0, 100, 26, 18, 26, "#7c7a72", taper=0.2, rot=40)
    s.sight(m, "Das große Ohr", "The Great Ear", 134, "round", ["ring x=0 y=30 z=0 from=118 len=8 rate=0.22 color=#90c8ff alpha=0.3", "beacon x=0 y=84 z=0 size=20 rate=0.5 color=#ff5040"])

    # ---------------------------------------------------------------------------------------------- the stadium
    m = Model("lm_stadium", "A city's stadium under floodlights, the match long broken off")
    m.disk(138, 114, 1, 2, "#4a4c54", n=36).disk(74, 52, 5, 2, "#33602e", n=30)
    for i in range(6): m.box(-56 + 22.4 * i, 6, 0, 11, 0.6, 66 if i in (0, 5) else 84, "#3e7236")
    m.ring(0, 7, 0, 13, 0.8, "#c8d0c0", seg=24).box(0, 6.6, 0, 1.2, 0.8, 84, "#c8d0c0").box(-60, 6.6, 0, 3, 3, 14, "#c8d0c0").box(60, 6.6, 0, 3, 3, 14, "#c8d0c0")
    for t, (f, y, c) in enumerate(((0.62, 6, "#6a5a4c"), (0.74, 13, "#75808e"), (0.86, 22, "#8a5648"), (0.965, 32, "#7c8696"))):
        for x, z, a in around(30, 132 * f, 6, rz=108 * f): m.box(x, 0, z, 30 * f, y, 14, c, rot=a)
    for i, (x, z, a) in enumerate(around(30, 134, 0, rz=110)):
        if i % 2 == 0: m.box(x, 30, z, 20, 4, 24, "#9aa2ac", rot=a)
    for sx in (-1, 1):
        for sz in (-1, 1): m.box(sx * 108, 0, sz * 90, 6, 72, 6, "#5a6068", taper=0.3).box(sx * 106, 70, sz * 88, 24, 9, 5, "#f0f4ff", rot=sx * sz * 45, emit=0.6)
    s.sight(m, "Arena von Corvina", "Corvina Arena", 140, "ring", ["run x=0 y=38 z=0 len=112 n=18 rate=0.05 size=9 color=#a0c8ff alpha=0.4"] +
            ["beacon x=%d y=80 z=%d size=34 rate=-0.01 color=#e8f0ff alpha=0.32" % (sx * 104, sz * 86) for sx in (-1, 1) for sz in (-1, 1)])

    # ---------------------------------------------------------------------------------------------- the reactor
    m = Model("lm_reactor", "A power works: four cooling towers round the reactor, their steam over the whole valley")
    m.box(0, 0, 0, 236, 3, 208, "#4a4440")
    for x, z in ((-70, -58), (70, -58), (-70, 58), (70, 58)):
        m.cyl(x, 0, z, 41, 34, "#8c8478", r2=30, seg=22).cyl(x, 34, z, 30, 34, "#a09888", r2=27, seg=22).cyl(x, 68, z, 27, 20, "#8c8478", r2=30, seg=22).cyl(x, 88, z, 27, 0.8, "#2a2624", seg=20).ring(x, 88, z, 29, 2, "#b04a30", seg=26)
    m.cyl(0, 0, 0, 32, 32, "#7c7870", seg=20).dome(0, 32, 0, 32, "#a09888", ry=22, seg=18).ring(0, 33, 0, 33, 2.4, "#ff9040", seg=28, emit=0.35)
    for x, z, a in around(4, 60): m.box(x, 4, z, 9, 9, 66, "#8c5a34", rot=a)
    m.box(0, 0, -86, 60, 24, 30, "#6e6a64", taper=0.1).box(0, 24, -86, 50, 2, 6, "#ffb050", emit=0.25).box(0, 0, 88, 84, 16, 22, "#6e6a64")
    for x in (-18, 18): m.cyl(x, 0, -98, 5, 74, "#b04a30", seg=10).ring(x, 62, -98, 5.4, 1.4, "#c8c0b4", seg=14)
    m.grb(0, 3, 88, 180, 26, 26, 6, "#5a5650").light(18, 76, -98, 2.2, "#ff5040", mirror=1).light(112, 5, -98, 2, "#ffb040", mirror=1).light(112, 5, 98, 2, "#ffb040", mirror=1)
    s.sight(m, "Kraftwerk", "Power Works", 142, "pad", ["steam x=%d y=90 z=%d size=28 every=0.34 rise=20 alpha=0.34" % (x, z) for x in (-70, 70) for z in (-58, 58)] +
            ["beacon x=0 y=54 z=0 size=46 rate=-0.18 color=#ff9040 alpha=0.35", "beacon x=-18 y=78 z=-98 size=14 rate=0.5 color=#ff5040"])

    # --------------------------------------------------------------------------------------------- the memorial
    m = Model("lm_memorial", "The memorial of the Quiet Flare: a sun of stone in a round basin, a needle in its middle")
    m.cyl(0, 0, 0, 122, 3, "#6c6e74", seg=44).cyl(0, 3, 0, 98, 1.4, "#1e3c56", seg=40).cyl(0, 3, 0, 70, 4, "#7e8086", seg=36)
    m.plate(star(16, 34, 66), 8, 2.4, "#a08648").cyl(0, 8, 0, 30, 5, "#8c8e94", seg=28).ring(0, 13, 0, 30, 1.6, "#a08648", seg=32)
    m.box(0, 13, 0, 20, 128, 20, "#9a9ca2", taper=0.75).box(0, 13, 0, 30, 10, 30, "#7e8086", taper=0.3).light(0, 143, 0, 3, "#ffe0a0")
    for x, z, a in around(4, 84, 45): m.box(x, 3, z, 18, 3, 34, "#7e8086", rot=a)
    for x, z, a in around(12, 110, 15): m.box(x, 3, z, 8, 5, 8, "#8c8e94", rot=a).cyl(x, 8, z, 3.4, 20, "#9a9ca2", seg=8, r2=2.6).ball(x, 31, z, 3.6, "#a08648")
    s.sight(m, "Denkmal der Stillen Flamme", "Memorial of the Quiet Flare", 126, "ring", ["beacon x=0 y=142 z=0 size=44 rate=-0.12 color=#ffd890 alpha=0.42"] +
            ["fire x=%d y=14 z=%d size=8 every=0.24 alpha=0.6" % (x, z) for x, z, a in around(4, 48, 0)])

    # ------------------------------------------------------------------------------------------ the sea fortress
    m = Model("lm_platform", "A sea fortress of the dockers: three decks on legs, bridges, the flare at the end of its boom")
    m.box(-34, 26, -40, 112, 10, 92, "#6a6e70").box(-34, 36, -40, 106, 2, 86, "#4e5254")
    for x in (-82, 14):
        for z in (-78, -2): m.cyl(x, 0, z, 8, 28, "#9a7a30", seg=10)
    m.box(-62, 38, -58, 36, 30, 42, "#8c9294").box(-62, 68, -58, 30, 10, 34, "#747a7c").box(-62, 48, -36.5, 30, 3, 1.5, "#ffe0a0", emit=0.5).box(-62, 58, -36.5, 30, 3, 1.5, "#ffe0a0", emit=0.5)
    m.box(-6, 38, -44, 26, 84, 26, "#a04c30", taper=0.8).grb(-10, 38, -14, 50, 30, 16, 7, "#8c9294")
    m.cyl(82, 24, -52, 40, 6, "#5a5e60", seg=6).ring(82, 31, -52, 27, 1.6, "#d0c060", seg=26, emit=0.15).box(75, 30, -52, 4, 1.4, 22, "#c8ccc8").box(89, 30, -52, 4, 1.4, 22, "#c8ccc8").box(82, 30, -52, 16, 1.4, 4, "#c8ccc8")
    m.cyl(82, 0, -52, 10, 25, "#9a7a30", seg=10).box(36, 27, -48, 40, 4, 10, "#747a7c")
    m.box(30, 22, 66, 86, 9, 70, "#5e6466").cyl(8, 31, 58, 17, 22, "#8c9294", seg=16).cyl(48, 31, 58, 17, 22, "#8c9294", seg=16).cyl(28, 31, 86, 12, 16, "#747a7c", seg=14)
    for x in (-4, 64):
        for z in (40, 92): m.cyl(x, 0, z, 7, 24, "#9a7a30", seg=10)
    m.box(-2, 26, 20, 9, 4, 36, "#747a7c").box(98, 26, 88, 66, 4, 5, "#a04c30", rot=-24).box(-88, 38, -4, 6, 40, 6, "#c0a030").box(-88, 74, 22, 5, 5, 76, "#c0a030").box(-88, 40, 58, 1, 34, 1, "#30343a")
    m.hull(-86, 2, 84, 74, 22, 12, "wedge", "#7c3a2c", round=3).box(-86, 8, 96, 14, 9, 20, "#a4a8a4").light(-6, 124, -44, 2.6, "#ff5040").light(-88, 80, 58, 2, "#ff5040")
    for x, z in ((-88, -84), (20, -84), (70, 100), (-10, 100)): m.light(x, 38, z, 2, "#ffe0a0")
    s.sight(m, "Seefeste Barkassen-Eck", "Sea Fort Longboat Corner", 140, "bare", ["fire x=126 y=36 z=76 size=14 every=0.12", "steam x=128 y=48 z=76 size=15 every=0.3 rise=14 color=#3c3a38 alpha=0.45",
            "beacon x=-6 y=126 z=-44 size=18 rate=0.5 color=#ff5040"], afloat=True)

    # ----------------------------------------------------------------------------------------------- the dry dock
    m = Model("lm_drydock", "A dry dock: a frigate half plated on its slip, two gantries over it, welders at work")
    m.box(0, 0.5, 0, 116, 2, 284, "#5a5c62").box(0, 2.6, 0, 84, 1, 270, "#25272c")
    for x in (-52, 52): m.box(x, 0, 0, 14, 16, 284, "#6e7078")
    m.hull(0, 14, 34, 176, 54, 34, "box", "#7c8696", round=3, nose=0.6).box(0, 30, 58, 22, 10, 70, "#8e98a8", taper=0.2).grb(0, 30, 40, 34, 120, 26, 5, "#5a6272")
    for i in range(7): m.ring(0, 12, -62 - 11 * i, 26 - 2.6 * i, 1.8, "#a05a34", seg=16, pitch=90)
    m.box(0, 4, -98, 6, 5, 90, "#a05a34")
    for z in (-64, 46):
        for x in (-62, 62): m.box(x, 0, z, 12, 76, 14, "#b08a30", taper=0.2)
        m.box(0, 74, z, 142, 9, 15, "#c09a38").box(18 if z > 0 else -14, 66, z, 18, 10, 20, "#5a5c62").box(18 if z > 0 else -14, 40, z, 1.5, 28, 1.5, "#30343a")
    m.box(96, 0, -70, 46, 22, 84, "#62666e").box(96, 22, -70, 48, 3, 86, "#8a5040").box(98, 0, 60, 40, 5, 46, "#7c8696").box(100, 5, 56, 30, 5, 34, "#a05a34").box(-94, 0, 30, 32, 18, 110, "#62666e").box(-94, 18, 30, 10, 2, 100, "#ffd890", emit=0.25)
    m.grb(-94, 1, -80, 40, 70, 22, 7, "#7c7a72").light(62, 78, -64, 2, "#ff5040", mirror=1).light(62, 78, 46, 2, "#ff5040", mirror=1)
    s.sight(m, "Trockendock", "Dry Dock", 148, "pad", ["spark x=14 y=30 z=-58 size=20 rate=0.24 color=#b8dcff alpha=0.7", "spark x=-18 y=26 z=-92 size=18 rate=0.31 phase=0.6 color=#b8dcff alpha=0.7",
            "spark x=20 y=34 z=20 size=16 rate=0.19 phase=0.3 color=#ffd0a0 alpha=0.7", "beacon x=0 y=84 z=46 size=15 rate=0.7 color=#ffb040", "beacon x=0 y=84 z=-64 size=15 rate=0.7 phase=0.5 color=#ffb040"])

    # ------------------------------------------------------------------------------------------------ the ring gate
    m = Model("lm_ringgate", "A gate of the Tessellate, a ring lying in the lattice; its inner ring turns")
    m.cyl(0, 0, 0, 92, 3, "#120e1c", seg=36).ring(0, 12, 0, 112, 13, "#4c4264", seg=48).ring(0, 22, 0, 112, 3, "#ff60d8", seg=48, emit=0.3)
    for x, z, a in around(12, 112): m.box(x, 0, z, 26, 34, 34, "#6a5c44", rot=a, taper=0.25).box(x, 34, z, 10, 3, 20, "#d0a860", rot=a, emit=0.15)
    m.ring(0, 16, 0, 80, 5, "#8a744c", seg=40, group="spin", spin=14)
    for x, z, a in around(6, 80): m.crystal(x, 18, z, 9, 44, "#d8b468", seg=4, rot=a, emit=0.2, group="spin", spin=14)
    for x, z, a in around(3, 40): m.box(x, 14, z, 4, 4, 74, "#6a5c80", rot=a, group="spin", spin=14)
    m.ball(0, 20, 0, 12, "#ff90e8", emit=0.45).ring(0, 20, 0, 22, 2, "#60e8ff", seg=24, emit=0.35)
    for x, z, a in around(4, 128, 45): m.crystal(x, 24, z, 11, 100, "#8a7a9c", seg=5, pitch=82, rot=a)
    s.sight(m, "Das Gittertor", "The Lattice Gate", 136, "round", ["ring x=0 y=22 z=0 from=100 len=10 rate=0.3 color=#ff80e0 alpha=0.34", "arc x=0 y=24 z=0 x2=78 y2=26 z2=8 rate=0.6 size=9 color=#a0f0ff alpha=0.5",
            "arc x=0 y=24 z=0 x2=-60 y2=26 z2=-52 rate=0.43 phase=0.4 size=9 color=#ffa0f0 alpha=0.5", "run x=0 y=26 z=0 len=112 n=12 rate=0.06 size=11 color=#ffd890 alpha=0.4"])

    # -------------------------------------------------------------------------------------------- the crystal colossus
    m = Model("lm_colossus", "A crystal colossus: the swarm's growth shot up out of the ground in one night")
    m.disk(84, 84, 4, 6, "#3a3250", n=22, wob=0.2)
    m.crystal(0, 60, 0, 32, 210, "#9a88c8", seg=6, pitch=88, emit=0.1).crystal(0, 66, 0, 17, 214, "#ff80e0", seg=4, pitch=88, emit=0.3)
    for i, (x, z, a) in enumerate(around(9, 46, 12)):
        l = 92 + 26 * ((i * 5) % 4) / 3.0
        m.crystal(x * 1.25, 20 + l * 0.18, z * 1.25, 13 + (i % 3) * 3, l, "#7c6cac" if i % 2 else "#c0a468", seg=5, rot=a, pitch=34 + (i * 7) % 18, emit=0.1)
    for i, (x, z, a) in enumerate(around(14, 92, 5)): m.crystal(x, 8, z, 6, 40 + (i * 11) % 24, "#a894d8" if i % 3 else "#ff80e0", seg=4, rot=a, pitch=42, emit=0.16)
    s.sight(m, "Kristallkoloss", "Crystal Colossus", 124, "bare", ["scorch len=150 alpha=0.5", "beacon x=0 y=120 z=0 size=90 rate=-0.14 color=#e080ff alpha=0.3", "arc x=0 y=110 z=0 x2=84 y2=20 z2=30 rate=0.5 size=9 share=0.3 color=#c0e8ff alpha=0.5",
            "arc x=0 y=110 z=0 x2=-50 y2=20 z2=-80 rate=0.37 phase=0.5 share=0.3 size=9 color=#ffb0f0 alpha=0.5"])

    # ------------------------------------------------------------------------------------------------- the giant tree
    m = Model("lm_worldtree", "One of the Choir's elder trees, a village in its crown, its fruit alight")
    m.cyl(0, 0, 0, 30, 30, "#4a3826", r2=20, seg=14).cyl(0, 30, 0, 20, 40, "#54422c", r2=16, seg=14)
    for i, (x, z, a) in enumerate(around(11, 74, 8)): m.add("cone", "#4a3826", r=10 - i % 3, len=112 + 9 * (i % 4), x=x, y=2, z=z, rot=a, seg=6)
    greens = ["#2e5a26", "#3c6e2c", "#26502a", "#4c7c34", "#2a6238"]
    for ring, (n, r, y, q) in enumerate(((11, 98, 44, 31), (9, 66, 66, 33), (6, 34, 84, 31))):
        for i, (x, z, a) in enumerate(around(n, r, 13 * ring)):
            w = m.r.uniform(0.8, 1.18)
            m.dome(x * w, y + m.r.uniform(-6, 8), z * w, q * m.r.uniform(0.82, 1.18), greens[(i * 3 + ring) % 5], ry=q * 0.5, seg=10)
    m.dome(0, 98, 0, 30, "#568a3a", ry=18, seg=12)
    for i, (x, z, a) in enumerate(around(7, 82, 20)): m.cyl(x, 68, z, 13, 3, "#7a5c38", seg=10).dome(x, 71, z, 8.4, "#a07c4c", ry=7, seg=8).light(x + 8, 74, z, 1.8, "#ffd080")
    for i, (x, z, a) in enumerate(around(7, 82, 20)): m.box(x * 0.72, 69, z * 0.72, 3, 1.4, 44, "#7a5c38", rot=a)
    s.sight(m, "Der Älteste", "The Eldest", 146, "bare", ["beacon x=%.0f y=%d z=%.0f size=26 rate=-%.2f color=%s alpha=0.4" % (x, 92 - 3 * i, z, 0.11 + 0.02 * i, c) for i, ((x, z, a), c) in
            enumerate(zip(around(6, 52, 40), ["#a0ffc0", "#ffe090", "#a0ffc0", "#80f0ff", "#ffe090", "#a0ffc0"]))] + ["steam x=30 y=100 z=-20 size=20 every=0.7 rise=9 color=#a8e0a0 alpha=0.16"])

    # ------------------------------------------------------------------------------------------------ the brood tower
    m = Model("lm_broodtower", "The Choir's great brood tower: ledges in a spiral, sacs that breathe, roots all round")
    for i in range(9): m.cyl(4 * math.sin(i * 0.9), 13 * i, 4 * math.cos(i * 0.9), 76 - 7.4 * i, 14, "#4c2a50" if i % 2 else "#5e3660", r2=70 - 7.4 * i, seg=16)
    for i in range(26):
        a, r = 0.62 * i, 80 - 2.5 * i
        m.ball(r * math.sin(a), 6 + 4.4 * i, -r * math.cos(a), 9.5 - 0.18 * i, "#7a9a4c" if i % 3 else "#a4d868", ry=8, seg=8, emit=0.08 if i % 3 else 0.3)
    m.ring(0, 119, 0, 12, 4, "#86508a", seg=16).dome(0, 116, 0, 9, "#a4ff80", emit=0.45)
    for i, (x, z, a) in enumerate(around(9, 98, 10)):
        for q in range(5): m.ball(x * (0.78 + 0.13 * q) + 8 * math.sin(q * 1.3 + i), 9 - 1.6 * q, z * (0.78 + 0.13 * q) + 8 * math.cos(q * 1.3 + i), 10 - 1.6 * q, "#55305a", ry=8 - 1.4 * q, seg=8)
    s.sight(m, "Brutturm", "Brood Tower", 126, "round", ["beacon x=0 y=122 z=0 size=52 rate=-0.2 color=#90ff80 alpha=0.36", "steam x=0 y=122 z=0 size=16 every=0.4 rise=16 color=#88b070 alpha=0.25"] +
            ["beacon x=%.0f y=30 z=%.0f size=22 rate=-0.23 color=#a0ff80 alpha=0.32" % (x, z) for x, z, a in around(5, 62, 25)])

    # -------------------------------------------------------------------------------------------- the cave's mushrooms
    m = Model("lm_mushrooms", "Giant fungi of the deep caves, older than the stations above them")
    caps = [(0, 0, 62, 74), (76, -44, 34, 44), (-70, 46, 40, 52), (58, 72, 28, 36), (-64, -66, 30, 40), (4, -98, 22, 28), (-108, -8, 18, 22), (106, 26, 19, 24)]
    for i, (x, z, r, h) in enumerate(caps):
        m.cyl(x, 0, z, r * 0.26, h, "#5a6a70", r2=r * 0.18, seg=10).cyl(x, h - 3, z, r * 0.97, 3, "#2a8a98", seg=20, emit=0.2).dome(x, h, z, r, "#2c4c5c" if i % 2 else "#3a3c62", ry=r * 0.4, seg=18)
        for q, (a, b, t) in enumerate(around(7, r * 0.62, 17 * i)): m.ball(x + a, h + r * 0.31, z + b, r * 0.1, "#70e0e0", ry=r * 0.05, seg=8, emit=0.3)
        m.ball(x, h + r * 0.4, z, r * 0.15, "#90ffc0", ry=r * 0.05, seg=8, emit=0.3)
    for i, (x, z, a) in enumerate(around(16, 100, 4)): m.cyl(x, 0, z, 1.6, 10, "#5a6a70", seg=6).dome(x, 10, z, 6.5, "#48a0a0", ry=4, seg=8, emit=0.16)
    s.sight(m, "Die Alten der Tiefe", "The Old Ones of the Deep", 120, "bare", ["scorch len=150 alpha=0.5"] + ["beacon x=%d y=%d z=%d size=%d rate=-%.2f color=#60e0e0 alpha=0.26" % (x, h + 24, z, r * 2, 0.1 + 0.02 * i) for i, (x, z, r, h) in enumerate(caps[:5])] +
            ["steam x=0 y=104 z=0 size=16 every=0.6 rise=8 color=#80d0c0 alpha=0.18"])

    # ----------------------------------------------------------------------------------------- Vael's aerostat town
    m = Model("lm_aerostat", "An aerostat town of Vael's gas miners: hexagon decks between three great balloons")
    for x, z, a in around(3, 84, 0):
        m.ball(x, 26, z, 50, "#8a6a44", ry=30, seg=18).ring(x, 27, z, 50.5, 2.2, "#54422e", seg=30)
        for q in range(4): m.ring(x, 27, z, 49.5, 1.4, "#a88a5c", seg=26, pitch=90, rot=45 * q)
        m.dome(x, 52, z, 12, "#54422e", ry=9)
    for x, z, a in around(3, 58, 60): m.cyl(x, 26, z, 34, 8, "#6a6862", seg=6).grb(x, 34, z, 44, 44, 20, 9, "#8a8478").box(x, 34, z, 16, 24, 16, "#9a9284", rot=a, taper=0.15).box(x, 58, z, 10, 3, 10, "#ffe0a0", emit=0.35)
    m.cyl(0, 28, 0, 30, 10, "#5a5852", seg=6).cyl(0, 38, 0, 15, 40, "#9a9284", r2=11, seg=10).ring(0, 64, 0, 19, 2.6, "#c0a060", seg=20).light(0, 82, 0, 2.6, "#ff5040")
    for x, z, a in around(3, 118, 60): m.ring(x, 26, z, 15, 2.4, "#54422e", seg=20).box(x, 25, z, 27, 2, 4, "#a4a090", rot=a).box(x, 25, z, 4, 2, 27, "#a4a090", rot=a).box(x * 0.82, 26, z * 0.82, 6, 5, 34, "#6a6862", rot=a)
    s.sight(m, "Schwebestadt", "Aerostat Town", 138, "bare", ["beacon x=0 y=84 z=0 size=20 rate=0.5 color=#ff5040"] + ["beacon x=%.0f y=60 z=%.0f size=26 rate=-0.02 color=#ffe0a0 alpha=0.3" % (x, z) for x, z, a in around(3, 58, 60)] +
            ["run x=0 y=60 z=0 len=134 n=6 rate=0.04 size=9 color=#a0d8ff alpha=0.4", "steam x=0 y=20 z=0 size=24 every=0.8 rise=-4 color=#c0a070 alpha=0.2"])


def more(s):
    """The landmarks of the grounds that are places of their own (tools/arch/places.py has their houses)."""
    # ------------------------------------------------------------------------------------- the lightning catcher
    m = Model("lm_stormcrown", "The lightning catcher of the storm sea: a limpet as big as a town, a crown of rods round its coil")
    m.cyl(0, 0, 0, 118, 12, "#39434c", r2=96, seg=32).dome(0, 10, 0, 96, "#4c5862", ry=40, seg=26).ring(0, 12, 0, 110, 5, "#6c7a84", seg=40)
    for x, z, a in around(16, 74): m.box(x, 26, z, 5, 5, 62, "#5e6c76", rot=a, pitch=22)
    for i, (x, z, a) in enumerate(around(12, 98)): m.cyl(x, 10, z, 7, 16, "#2c343c", seg=8).cyl(x, 26, z, 2.4, 62 + 14 * (i % 2), "#b08a50", seg=6, r2=1).ball(x, 90 + 14 * (i % 2), z, 4, "#c8a868", seg=8)
    for i in range(4): m.ring(0, 52 + 10 * i, 0, 34 - 5 * i, 5, "#a06a38" if i % 2 else "#c09050", seg=26)
    m.cyl(0, 44, 0, 14, 58, "#2c343c", seg=12, r2=8).ball(0, 104, 0, 12, "#a0d0ff", emit=0.5)
    for x, z, a in around(4, 132, 45): m.box(x, 0, z, 16, 10, 40, "#4c5862", rot=a, taper=0.3).box(x * 0.94, 8, z * 0.94, 4, 4, 30, "#b08a50", rot=a)
    A = around(12, 98)
    s.sight(m, "Blitzkrone", "Storm Crown", 138, "bare", ["beacon x=0 y=106 z=0 size=50 rate=-0.2 color=#a0d0ff alpha=0.36"] + ["arc x=0 y=106 z=0 x2=%.0f y2=%d z2=%.0f rate=%.2f phase=%.1f size=9 share=0.25 color=#c0e0ff alpha=0.55" % (
        A[i][0], 90 + 14 * (i % 2), A[i][1], 0.31 + 0.05 * q, 0.23 * q) for q, i in enumerate((1, 5, 8, 11))], afloat=True)

    # ---------------------------------------------------------------------------------------------- the comb dome
    m = Model("lm_combdome", "Maren's cathedral after the hive: combs in a rosette burst out of the nave, the towers still stand")
    m.box(0, 0, 0, 78, 34, 214, "#6a625c", taper=0.06).box(0, 0, -12, 190, 30, 58, "#6a625c", taper=0.06).plate([(-42, -110), (42, -110), (42, 110), (-42, 110)], 35, 3, "#4a3c44").box(0, 32, -12, 184, 3, 50, "#4a3c44")
    for x in (-34, 34): m.box(x, 0, 104, 30, 70, 30, "#7c746c").cyl(x, 70, 104, 19, 26, "#4a3c44", seg=4, rot=45, r2=2)
    cells = [(0, 0)] + [(x, z) for x, z, a in around(6, 34, 30)] + [(x, z) for x, z, a in around(12, 66, 15)]
    for i, (x, z) in enumerate(cells):
        h = 58 - 9 * (0 if i == 0 else 1 if i < 7 else 2) + (i * 7) % 9
        m.cyl(x, 8, z - 12, 18.5, h, "#8a6a3c" if i % 3 else "#a4824c", seg=6).cyl(x, 8 + h, z - 12, 13, 1.6, "#2c1c22" if i % 4 else "#c89a40", seg=6, emit=None if i % 4 else 0.35)
    for x, z, a in around(9, 96, 10): m.ball(x, 4, z - 12, 11, "#5e3660", ry=8, seg=8).ball(x * 1.2, 2, z * 1.2 - 12, 7, "#5e3660", ry=5, seg=8)
    s.sight(m, "Der Wabendom", "The Comb Cathedral", 134, "pad", ["beacon x=0 y=70 z=-12 size=52 rate=-0.17 color=#ffc860 alpha=0.32", "steam x=30 y=60 z=-40 size=16 every=0.5 rise=12 color=#c0a060 alpha=0.2",
        "steam x=-44 y=54 z=16 size=14 every=0.6 rise=12 color=#c0a060 alpha=0.2"])

    # ----------------------------------------------------------------------------------------- the dripstone lake
    m = Model("lm_dripcrown", "A lake in a crown of dripstones, a village on them, rope bridges across")
    m.disk(116, 112, 0, 6, "#4a4c44", n=26, wob=0.08).disk(76, 72, 6, 1.6, "#1e4c58", n=26, wob=0.07)
    for i, (x, z, a) in enumerate(around(11, 90, 8)):
        h = 46 + (i * 17) % 40
        m.cyl(x, 2, z, 22 - (i * 5) % 7, h, "#7a7664" if i % 2 else "#8c8670", r2=8, seg=10).cyl(x, 2 + h, z, 11, 5, "#6a5236", seg=8).cyl(x, 7 + h, z, 9, 9, "#94603a", seg=6, r2=1.5).light(x * 0.86, h * 0.7, z * 0.86, 2.4, "#ffd890")
    m.cyl(8, 6, -6, 26, 74, "#8c8670", r2=7, seg=12).cyl(-34, 6, 26, 12, 34, "#7a7664", r2=4, seg=9).cyl(36, 6, 30, 9, 24, "#7a7664", r2=3, seg=8)
    for x, z, a in around(3, 46, 20): m.box(x * 0.98, 44, z * 0.98, 6, 1.6, 74, "#7a5c38", rot=a).box(x * 0.98 + 4 * math.cos(math.radians(a)), 47, z * 0.98 + 4 * math.sin(math.radians(a)), 0.8, 0.8, 74, "#b09a70", rot=a)
    for i, (x, z, a) in enumerate(around(8, 58, 22)): m.dome(x, 7, z, 6, "#48a0a0", ry=2.4, seg=8, emit=0.2)
    s.sight(m, "Der Tropfsteinsee", "The Dripstone Lake", 124, "bare", ["beacon x=8 y=82 z=-6 size=40 rate=-0.12 color=#80e0e0 alpha=0.28", "ring x=0 y=9 z=30 from=2 len=36 rate=0.24 color=#80e0f0 alpha=0.3", "ring x=-20 y=9 z=-34 from=2 len=28 rate=0.31 color=#80e0f0 alpha=0.26"])

    # ------------------------------------------------------------------------------------------ the open-cast mine
    m = Model("lm_openpit", "Heap Seven's open pit: benches in a spiral down into the dark, the bucket wheel at its rim")
    # (Each bench lies a little above the last and is darker: from straight above that is a hole.)
    for i in range(6): m.disk(118 - 17 * i, 112 - 16 * i, 1 + i * 0.8, 2, ["#6a5846", "#4c3e34", "#5c4a3a", "#42352c", "#50402f", "#1c1512"][i], n=30, wob=0.03, x=3 * i, z=-2 * i)
    for i in range(9):
        a = math.radians(200 + 26 * i)
        m.box((104 - 7 * i) * math.sin(a), 2.6 + i * 0.5, -(98 - 7 * i) * math.cos(a), 10, 1.6, 44, "#8a7458", rot=200 + 26 * i + 90)
    m.box(74, 4, 66, 34, 14, 40, "#a87430", rot=-42, taper=0.1).box(48, 26, 42, 7, 6, 96, "#c08a3c", rot=-42).box(82, 18, 74, 12, 20, 14, "#8a8a84", rot=-42)
    m.ring(18, 24, 14, 17, 3, "#8a8a84", seg=20, pitch=90, rot=-42)
    for x, z, a in around(8, 17): m.box(18 + x * 0.74, 24 + z, 14 + x * 0.67, 6, 6, 7, "#c08a3c", rot=-42)
    m.box(-96, 4, 40, 20, 16, 54, "#6c5a4c", rot=12).box(-96, 20, 40, 24, 2, 58, "#8a5a3c", rot=12, roll=7).cyl(-84, 4, -62, 15, 30, "#7a7468", seg=10).cyl(-84, 34, -62, 16, 9, "#8a5a3c", seg=10, r2=2)
    m.box(-88, 22, -8, 5, 3, 96, "#4a4642", rot=6).light(-96, 24, 14, 2, "#ffd080").light(82, 40, 74, 2, "#ff5040").light(30, 28, 24, 2, "#ffd080")
    s.sight(m, "Tagebau Halde Sieben", "Heap Seven Open Pit", 132, "bare", ["steam x=8 y=8 z=-4 size=30 every=0.4 rise=14 color=#6a5a48 alpha=0.3", "spark x=18 y=18 z=12 size=12 rate=0.4 color=#ffd090 alpha=0.5", "beacon x=82 y=42 z=74 size=15 rate=0.6 color=#ff5040",
        "run x=-94 y=26 z=-56 x2=-82 y2=26 z2=40 n=5 rate=0.12 size=8 color=#ffd890 alpha=0.4"])

    # --------------------------------------------------------------------------------------------- the great index
    m = Model("lm_greatindex", "The cold archive's index: three rings of steles, the middle one turning, a frozen well inside")
    m.cyl(0, 0, 0, 124, 4, "#2c3440", seg=40).ring(0, 5, 0, 118, 3, "#7c8a9a", seg=44).cyl(0, 4, 0, 34, 3, "#8cb0c0", seg=24).cyl(0, 7, 0, 22, 1.4, "#1c3a4c", seg=20)
    for i, (x, z, a) in enumerate(around(26, 104)): m.box(x, 4, z, 15, 30 + 9 * ((i * 5) % 3), 6, "#46505e" if i % 3 else "#5e6c7c", rot=a).box(x, 34 + 9 * ((i * 5) % 3), z, 11, 1.2, 2, "#a0e0ff", rot=a, emit=0.35 if i % 4 == 0 else 0.1)
    for i, (x, z, a) in enumerate(around(16, 72)): m.box(x, 4, z, 7, 44 - 8 * (i % 2), 20, "#6a7888", rot=a, group="spin", spin=6).box(x, 48 - 8 * (i % 2), z, 2, 1.4, 15, "#a0e0ff", rot=a, emit=0.3, group="spin", spin=6)
    m.ring(0, 40, 0, 72, 2.4, "#8a96a4", seg=36, group="spin", spin=6)
    for i, (x, z, a) in enumerate(around(8, 46, 22)): m.hull(x, 5, z, 26, 11, 9, "cigar", "#8c9cac", rot=a, seg=8).box(x * 0.94, 13, z * 0.94, 5, 1, 9, "#a0e0ff", rot=a, emit=0.4)
    s.sight(m, "Der Große Index", "The Great Index", 130, "round", ["beacon x=0 y=14 z=0 size=54 rate=-0.1 color=#90d8ff alpha=0.34", "run x=0 y=60 z=0 len=104 n=5 rate=0.05 size=10 color=#a0e0ff alpha=0.4", "steam x=0 y=10 z=0 size=26 every=0.7 rise=6 color=#b0d0e0 alpha=0.18"])

    # ------------------------------------------------------------------------------------------------ the reef crown
    m = Model("lm_reefcrown", "The mother reef's crown: fans of coral round a lagoon, brain corals lived in, net bridges")
    m.disk(120, 116, -6, 9, "#5c5a54", n=30, wob=0.1).disk(62, 58, 3, 1.6, "#1c6a78", n=24, wob=0.08)
    tones = ["#a05a5e", "#b08050", "#7a5a94", "#4c8a84", "#a86a80"]
    for i, (x, z, a) in enumerate(around(9, 92, 6)):
        c = tones[i % 5]
        for q in range(5):
            b = math.radians(a - 52 + 26 * q)
            m.add("cone", c, r=6.5, len=44, x=round(x + 22 * math.sin(b), 1), y=12 + 2 * (q % 2), z=round(z - 22 * math.cos(b), 1), rot=round(a - 52 + 26 * q), seg=6, pitch=16)
        m.ball(x, 9, z, 13, c, ry=10, seg=10)
    for i, (x, z, a) in enumerate(around(5, 60, 30)): m.dome(x, 2, z, 19 - i % 3 * 3, tones[(i + 2) % 5], ry=16, seg=14).ring(x, 10, z, 15 - i % 3 * 3, 1.4, "#c8b090", seg=16).cyl(x, 16, z, 5, 3, "#33302c", seg=8).light(x, 20, z, 2.2, "#ffe0a0")
    m.cyl(0, 0, 0, 11, 26, "#7a5a94", seg=8, r2=8).cyl(0, 26, 0, 18, 4, "#a06a94", seg=9).cyl(0, 30, 0, 13, 1.4, "#60e0d0", seg=9, emit=0.4)
    for x, z, a in around(5, 34, 66): m.box(x, 20, z, 5, 1.2, 44, "#b0a070", rot=a)
    s.sight(m, "Die Korallenkrone", "The Coral Crown", 132, "bare", ["beacon x=0 y=34 z=0 size=44 rate=-0.14 color=#60e8d8 alpha=0.34", "ring x=0 y=6 z=0 from=18 len=40 rate=0.2 color=#80e8e0 alpha=0.26", "run x=0 y=24 z=0 len=60 n=5 rate=0.03 size=9 color=#ffe0a0 alpha=0.4"], afloat=True)

    # ------------------------------------------------------------------------------------------------ the sun field
    m = Model("lm_sunfield", "A field of mirrors in rings, all of them turned to the tower that takes their light")
    m.cyl(0, 0, 0, 126, 2, "#6a5c48", seg=40).cyl(0, 2, 0, 24, 6, "#8a7c68", seg=16)
    for ring, (n, r) in enumerate(((10, 46), (16, 74), (24, 104))):
        for i, (x, z, a) in enumerate(around(n, r, 9 * ring)):
            m.cyl(x, 2, z, 1.6, 7, "#4c463e", seg=5).box(x, 9, z, 15, 1.4, 11, "#7c94a4" if (i + ring) % 5 else "#a4b4b8", rot=a, pitch=-24)
    m.cyl(0, 8, 0, 11, 66, "#94846c", seg=10, r2=7).cyl(0, 74, 0, 13, 10, "#5c4a3a", seg=12).cyl(0, 84, 0, 10, 3, "#ffd890", seg=12, emit=0.6).box(0, 2, 60, 7, 1, 118, "#8a7c68")
    m.box(20, 2, 112, 26, 12, 18, "#a08c70").box(20, 14, 112, 28, 2, 20, "#5c4a3a").light(20, 18, 104, 2, "#ffd080").light(0, 89, 0, 2.4, "#ff5040")
    s.sight(m, "Das Spiegelfeld", "The Mirror Field", 130, "round", ["beacon x=0 y=88 z=0 size=70 rate=-0.08 color=#ffe0a0 alpha=0.36", "beam x=0 y=86 z=0 len=96 arms=3 rate=0.02 size=9 color=#ffe8b0"])

    # ------------------------------------------------------------------------------------------- the airbase
    m = Model("lm_airbase", "Kalmar's airbase: two crossing runways, pens in a fan, the tower at the crossing")
    m.box(0, 0, 0, 34, 2.4, 268, "#40444a", rot=18).box(0, 0.4, 0, 30, 2.4, 236, "#484c52", rot=-52)
    for i in range(9): m.box((i - 4) * 28 * math.sin(math.radians(18)), 2.6, -(i - 4) * 28 * math.cos(math.radians(18)), 2, 0.8, 13, "#a4a49c", rot=18)
    for i in range(7): m.box((i - 3) * 30 * math.sin(math.radians(-52)), 3, -(i - 3) * 30 * math.cos(math.radians(-52)), 2, 0.8, 12, "#a4a49c", rot=-52)
    for i in range(5):
        a = 78 + 17 * i
        x, z = 92 * math.sin(math.radians(a)), -92 * math.cos(math.radians(a))
        m.box(x, 0, z, 30, 13, 5, "#6a6450", rot=a).box(x - 14 * math.cos(math.radians(a)), 0, z - 14 * math.sin(math.radians(a)), 4, 11, 26, "#6a6450", rot=a).plate([(0, -15), (4, -3), (15, 6), (4, 6), (5, 12), (-5, 12), (-4, 6), (-15, 6), (-4, -3)], 5, 4, "#7c8696", x=x * 0.86, z=z * 0.86, rot=a + 180)
    for i, (x, z) in enumerate(((-84, -40), (-96, -6), (-88, 30))): m.cyl(x, 0, z, 15, 3, "#4c4e4c", seg=12).add("dome", "#6c7468", x=x, y=2, z=z, r=15, ry=14, seg=12).box(x + 13, 0, z, 8, 9, 14, "#343834")
    m.cyl(-22, 0, 24, 9, 34, "#8c8c84", seg=8).cyl(-22, 34, 24, 13, 8, "#3a5a6c", seg=8, r2=15).cyl(-22, 42, 24, 14, 2, "#8c8c84", seg=8).light(-22, 47, 24, 2.4, "#ff5040").box(-40, 0, 40, 26, 10, 18, "#7c7a70", rot=18)
    s.sight(m, "Fliegerhorst Kalmar", "Kalmar Airbase", 138, "bare", ["beam x=-22 y=46 z=24 len=80 arms=2 rate=0.12 size=9 color=#e0f0ff", "beacon x=-22 y=48 z=24 size=16 rate=0.6 color=#ff5040",
        "run x=41 y=5 z=-126 x2=-41 y2=5 z2=126 n=9 rate=0.2 size=8 color=#a0f0a0 alpha=0.45"])

    # ------------------------------------------------------------------------------------------- the cloud loom
    m = Model("lm_cloudloom", "The weavers' great loom: three booms round a hub, sails of thread between them, gas bags at their ends")
    B = around(3, 104, 20)
    for i, (x, z, a) in enumerate(B):
        m.box(x * 0.5, 30, z * 0.5, 7, 6, 112, "#7a6a52", rot=a).ball(x, 30, z, 25, "#8a7a94" if i % 2 else "#a08a68", ry=19, seg=14).ring(x, 30, z, 25.4, 1.6, "#4c4256", seg=22).ball(x * 0.72, 40, z * 0.72, 12, "#6c8a94", ry=10, seg=10)
    for i in range(3):
        (x1, z1, a), (x2, z2, b) = B[i], B[(i + 1) % 3]
        for q in range(7):
            t = 0.2 + 0.11 * q
            ax, az, bx, bz = x1 * t, z1 * t, x2 * t, z2 * t
            l = math.hypot(bx - ax, bz - az)
            m.box((ax + bx) / 2, 34, (az + bz) / 2, l, 0.8, 1.5 + 0.2 * q, "#b8a8c8" if q % 2 else "#8a9ab4", rot=math.degrees(math.atan2(bz - az, bx - ax)), emit=0.12 if q % 3 == 0 else None)
        m.plate([(x1 * 0.34, z1 * 0.34), (x1 * 0.62, z1 * 0.62), (x2 * 0.62, z2 * 0.62), (x2 * 0.34, z2 * 0.34)], 31, 1, ["#5a4a72", "#4a5a7a", "#6a4a5e"][i])
    m.cyl(0, 22, 0, 24, 14, "#5c5046", seg=12).cyl(0, 36, 0, 16, 12, "#8a7a60", seg=10).ring(0, 48, 0, 18, 3, "#c0a878", seg=20, group="spin", spin=20)
    for x, z, a in around(6, 11): m.box(x, 48, z, 2.4, 2.4, 14, "#c0a878", rot=a, group="spin", spin=20)
    m.light(0, 52, 0, 3, "#ffe0a0")
    s.sight(m, "Der Wolkenwebstuhl", "The Cloud Loom", 130, "bare", ["beacon x=0 y=54 z=0 size=30 rate=-0.2 color=#ffe0b0 alpha=0.35"] + ["beacon x=%.0f y=52 z=%.0f size=15 rate=0.4 phase=%.1f color=#ff7050" % (x, z, 0.33 * i) for i, (x, z, a) in enumerate(B)] +
            ["run x=%.0f y=38 z=%.0f x2=%.0f y2=38 z2=%.0f n=4 rate=0.1 size=8 color=#d0c0ff alpha=0.4" % (B[i][0] * 0.86, B[i][1] * 0.86, B[(i + 1) % 3][0] * 0.86, B[(i + 1) % 3][1] * 0.86) for i in range(3)])

    # ------------------------------------------------------------------------------------------- the great organ
    m = Model("lm_deeporgan", "The great organ of the deep: pipes in a fan by their length, a mouth of light at their root")
    m.disk(112, 100, 0, 7, "#1e2c34", n=26, wob=0.1, z=16)
    for i in range(15):
        a = -84 + 12 * i
        l = 74 + 46 * math.sin(math.pi * i / 14.0) + 6 * (i % 2)
        x, z = (22 + l / 2) * math.sin(math.radians(a)), 46 - (22 + l / 2) * math.cos(math.radians(a))
        m.add("disc", ["#4c6a74", "#6a7a5c", "#5a4c74"][i % 3], r=7.4, h=round(l, 1), x=round(x, 1), y=16 + 3 * (i % 2), z=round(z, 1), rot=a, seg=10, pitch=90)
        x, z = (24 + l) * math.sin(math.radians(a)), 46 - (24 + l) * math.cos(math.radians(a))
        m.ring(x, 16 + 3 * (i % 2), z, 7.6, 2, "#98a878", seg=9, pitch=90, rot=a)
    m.ball(0, 10, 46, 32, "#3a5058", ry=24, seg=18).ring(0, 31, 46, 19, 5, "#98a878", seg=22).cyl(0, 33.5, 46, 15, 1.6, "#a0ffe0", seg=18, emit=0.5)
    for i, (x, z, a) in enumerate(around(9, 62, 118, 124)): m.ball(x, 6, z + 46, 13 - i % 3 * 2, "#4c3e64" if i % 2 else "#3a5058", ry=12, seg=10).cyl(x, 16, z + 46, 4, 2, "#a0ffe0", seg=8, emit=0.3)
    s.sight(m, "Die Tiefenorgel", "The Deep Organ", 128, "bare", ["beacon x=0 y=34 z=46 size=62 rate=-0.16 color=#90ffd8 alpha=0.36", "ring x=0 y=30 z=46 from=16 len=110 rate=0.14 color=#90ffd8 alpha=0.2"] +
            ["steam x=%.0f y=20 z=%.0f size=11 every=0.9 rise=8 color=#90d8c8 alpha=0.2" % ((24 + 110) * math.sin(math.radians(q)), 46 - (24 + 110) * math.cos(math.radians(q))) for q in (-24, 0, 24)])

    # ----------------------------------------------------------------------------------------- the bell of stone
    m = Model("lm_stonebell", "The bellstone itself: a slab as long as a cruiser hung between four frames, hammers along both sides")
    m.box(0, 0, 0, 176, 3, 236, "#4a4854").box(0, 3, 0, 96, 1.4, 214, "#2a2834")
    m.plate([(-26, -96), (6, -112), (30, -84), (26, 90), (4, 108), (-30, 84)], 44, 13, "#7c88a0").box(0, 58, -8, 5, 1, 158, "#b0c4e0", emit=0.2).box(0, 58, 40, 34, 1, 3, "#b0c4e0", emit=0.15).box(-2, 58, -50, 40, 1, 3, "#b0c4e0", emit=0.15)
    for z in (-78, -26, 26, 78):
        for x in (-64, 64): m.box(x, 0, z, 13, 72, 13, "#6a5a4c", taper=0.3)
        m.box(0, 70, z, 146, 7, 9, "#8a7660").box(-22, 58, z, 2, 13, 2, "#c0b090", mirror=1)
    for i in range(5):
        for x in (-1, 1): m.box(x * 50, 46, -84 + 42 * i, 34, 4, 4, "#a08a68").ball(x * 35, 48, -84 + 42 * i, 7, "#b08a50", seg=8)
    m.box(-84, 3, 0, 16, 14, 60, "#6a5a4c").box(84, 3, 30, 16, 12, 44, "#6a5a4c").light(-84, 20, -24, 2.2, "#ffe0a0").light(84, 18, 12, 2.2, "#ffe0a0")
    s.sight(m, "Der Glockenstein", "The Bellstone", 136, "pad", ["ring x=0 y=60 z=0 from=30 len=100 rate=0.22 color=#b0d0ff alpha=0.24", "beacon x=0 y=62 z=0 size=60 rate=-0.22 color=#a0c0ff alpha=0.26"])


def build():
    s = Set()
    ships(s)
    sights(s)
    more(s)
    return s
