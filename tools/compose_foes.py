"""Puts the enemies of data/enemies/foes.txt into the missions: each mission gets three to six of them, in waves that
take the place of the kinds seen most often. What a new wave is worth goes out of the mission in old waves, so the
credits stay as they were; a kind's first appearance stands alone, with time to look at it.

    python tools/compose_foes.py --base DIR [--write] [--only e3]

DIR holds the missions as they were before (levels/ and episodes/, copied from data/): the result is made from them
anew each time, so the tables below can be changed and the script run again. Without --write it only reports. The same
file serves every part; part/Part.h says which one this is.
"""
import argparse
import collections
import glob
import math
import os
import random
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PART = int(re.search(r'Number = (\d)', open(ROOT + '/part/Part.h', encoding='utf-8').read())[1])

# ------------------------------------------------------------------------------------------------ how a kind comes
# One line for each variant; {x} is a place with a little chance in it. "ground" kinds take ground lines.
HOVER = ['x=360', 'x={l}', 'x={r}', 'n=2 form=line x=360 spacing=330']
SINGLE = ['x=360', 'x={l}', 'x={r}']
STRAFE = ['side=1 y=130', 'side=-1 y=165', 'side=1 y=205', 'n=2 form=column gap=4.5 side=-1 y=125', 'mirror=1 side=1 y=150']
SNIPE = ['x={l}', 'x={r}', 'x=360', 'n=2 form=line x=360 spacing=430']
PLUNGE = ['x=360', 'n=2 form=line x=360 spacing=300', 'x={l}', 'n=3 form=column x=360 gap=1.5', 'x={r}']
LATCH = ['n=2 form=line x=360 spacing=320', 'n=3 form=random range=520 gap=0.9', 'n=2 form=sides x=70 gap=0.6', 'n=4 form=random range=560 gap=1.1']
STEAL = ['x={l}', 'x={r}', 'n=2 form=sides x=120 gap=0.4']
MIMIC = ['x={l}', 'x={r}', 'n=2 form=line x=360 spacing=280', 'x=360']
TETHER = ['n=2 form=line x=360 spacing=250', 'n=2 form=column x={x} gap=1.4', 'n=2 form=column x=360 gap=3.7 path=orbit cx=360 cy=250 r=130 dur=9 speed=110',
          'n=4 form=line x=360 spacing=150', 'n=2 form=line x=360 spacing=380']
WORM = ['x=360', 'x=360 phase=3.14', 'x={l} amp=130 freq=0.14', 'x={r} amp=130 freq=0.14 phase=3.14']
TRAIL = ['x={l}', 'x={r}', 'path=swoop side=1 x=-50 y=60 cx=360 cy=360 dur=4.6', 'n=2 form=line x=360 spacing=270',
         'n=2 form=sides x=170 gap=0.1 path=zigzag amp=110 freq=0.25 speed=175', 'path=swoop side=-1 x=770 y=60 cx=360 cy=330 dur=4.4']
DIG = ['x={l}', 'x={r}', 'n=2 form=line x=360 spacing=300', 'x=360']
MOOR = ['x={l}', 'n=2 form=line x=360 spacing=300', 'x={r}', 'n=3 form=line x=360 spacing=215']
LIGHT = ['x={l}', 'x={r}', 'n=2 form=line x=360 spacing=390', 'x=360']
HOUSE = ['x={l}', 'x={r}', 'n=2 form=line x=360 spacing=290']
DRIFT = ['n=2 form=line x=360 spacing=270', 'n=3 form=random range=520 gap=1.2', 'x=360', 'n=4 form=random range=580 gap=1.0']
SWING = ['x={l}', 'x={r}', 'n=2 form=line x=360 spacing=280']
# The swarm fliers as a set piece of the mission.
SFLOW = ['n=14 form=random range=420 gap=0.12', 'n=12 form=grid cols=4 x=360 spacing=44 dy=36', 'n=9 form=column x=200 gap=0.16 mirror=1']
SBOUNCE = ['n=8 form=sides x=60 gap=0.25', 'n=5 form=column x=300 gap=0.22 dir=58 mirror=1', 'n=9 form=column x=360 gap=0.2 dir=-40']
SBLINK = ['n=8 form=line x=360 spacing=80', 'n=6 form=column x=360 gap=0.25', 'n=10 form=random range=560 gap=0.2']
SSWING = ['n=7 form=line x=360 spacing=92', 'n=8 form=column x=360 gap=0.24', 'n=5 form=line x=360 spacing=130 mirror=1']
SPHASE = ['n=8 form=v x=360 spacing=58', 'n=10 form=sides x=130 gap=0.22', 'n=9 form=random range=540 gap=0.2']
SPLUNGE = ['n=6 form=line x=360 spacing=105', 'n=8 form=random range=560 gap=0.35', 'n=5 form=column x=200 gap=0.4 mirror=1']
STRAIL = ['n=4 form=line x=360 spacing=150', 'n=6 form=column x=360 gap=0.35', 'n=5 form=random range=520 gap=0.3']


class Kind:
    """A new enemy: how it comes (variants), where it may (needs: any ground,
    solid ground, earth to dig in, road (even enough to drive on), sea, houses, or ''), its convoy."""

    def __init__(self, name, how, needs='', guard=None):
        self.name, self.how, self.needs, self.guard = name, how, needs, guard


K = Kind
# An episode: its kinds, the mission that shows each first, the swarm flier, the mini-bosses (mission: enemy, share of
# the way).
TABLE = {
    1: {
        1: dict(kinds=[K('e1_cartloco', WORM), K('e1_ladle', HOVER), K('e1_burrower', DIG, 'earth'), K('e1_truck', None, 'road', 'e1_halftrack')],
                first={'e1_01': ['e1_cartloco'], 'e1_02': ['e1_ladle'], 'e1_03': ['e1_burrower'], 'e1_04': ['e1_truck']},
                swarm=('e1_sshoal', SFLOW), boss={'e1_09': ('e1_rollmill', 0.5)}),
        2: dict(kinds=[K('e2_blimp', MOOR, 'any'), K('e2_chainlayer', STRAFE), K('e2_huntersub', DIG, 'sea'), K('e2_mirrorcrab', HOVER)],
                first={'e2_01': ['e2_blimp', 'e2_chainlayer'], 'e2_02': ['e2_mirrorcrab'], 'e2_03': ['e2_huntersub']},
                swarm=('e2_sskip', SBOUNCE), boss={'e2_04': ('e2_trawler', 0.55)}),
        3: dict(kinds=[K('e3_pilferer', STEAL), K('e3_snare', TETHER), K('e3_decoy', MIMIC), K('e3_lens', HOVER)],
                first={'e3_01': ['e3_pilferer', 'e3_snare'], 'e3_02': ['e3_decoy'], 'e3_03': ['e3_lens']},
                swarm=('e3_sflick', SBLINK), boss={'e3_04': ('e3_scrapmagnet', 0.5)}),
        4: dict(kinds=[K('e4_centipede', WORM), K('e4_burr', LATCH), K('e4_domebeetle', HOVER), K('e4_firebomber', STRAFE, 'ground'), K('e4_lurkhut', HOUSE, 'houses')],
                first={'e4_01': ['e4_centipede', 'e4_burr'], 'e4_02': ['e4_domebeetle', 'e4_lurkhut'], 'e4_03': ['e4_firebomber']},
                swarm=('e4_sseed', SSWING), boss={'e4_06': ('e4_joinery', 0.5)}),
        5: dict(kinds=[K('e5_scribe', TRAIL), K('e5_marksman', SNIPE), K('e5_fork', SINGLE), K('e5_praetor', SINGLE), K('e5_ammotug', SINGLE)],
                first={'e5_01': ['e5_scribe', 'e5_ammotug'], 'e5_02': ['e5_marksman'], 'e5_03': ['e5_fork'], 'e5_04': ['e5_praetor']},
                swarm=('e5_sgutter', SPHASE), boss={'e5_07': ('e5_mirrorqueen', 0.55)}),
        6: dict(kinds=[K('e6_breaker', PLUNGE), K('e6_diver', HOVER), K('e6_mortar', SINGLE), K('e6_sounder', SINGLE), K('e6_weathereye', LIGHT)],
                first={'e6_01': ['e6_diver', 'e6_breaker'], 'e6_02': ['e6_mortar'], 'e6_03': ['e6_weathereye'], 'e6_04': ['e6_sounder']},
                swarm=('e6_srain', SPLUNGE), boss={'e6_07': ('e6_stormcell', 0.55)}),
    },
    2: {
        1: dict(kinds=[K('e1_cometrider', TRAIL), K('e1_searchmast', LIGHT, 'ground'), K('e1_auger', DIG, 'earth'), K('e1_clingglass', LATCH)],
                first={'e1_01': ['e1_searchmast', 'e1_cometrider'], 'e1_02': ['e1_clingglass'], 'e1_03': ['e1_auger']},
                swarm=('e1_sflurry', SFLOW), boss={'e1_09': ('e1_shardking', 0.5)}),
        2: dict(kinds=[K('e2_dusktrain', DIG, 'road'), K('e2_kite', MOOR, 'ground'), K('e2_blackburner', STRAFE, 'ground'), K('e2_headsman', SNIPE), K('e2_baggage', SINGLE)],
                first={'e2_01': ['e2_headsman', 'e2_baggage'], 'e2_02': ['e2_kite'], 'e2_03': ['e2_dusktrain'], 'e2_04': ['e2_blackburner']},
                swarm=('e2_sricochet', SBOUNCE), boss={'e2_07': ('e2_minecruiser', 0.55)}),
        3: dict(kinds=[K('e3_chainlink', TETHER), K('e3_smithy', HOVER), K('e3_urchin', DRIFT), K('e3_drophammer', PLUNGE), K('e3_magcrane', SINGLE)],
                first={'e3_01': ['e3_chainlink', 'e3_urchin'], 'e3_02': ['e3_smithy'], 'e3_03': ['e3_drophammer'], 'e3_04': ['e3_magcrane']},
                swarm=('e3_sember', SBLINK), boss={'e3_07': ('e3_wiredrawer', 0.5)}),
        4: dict(kinds=[K('e4_fileserpent', WORM), K('e4_mirrorfile', HOVER), K('e4_copyist', SINGLE), K('e4_topiary', HOUSE, 'houses'), K('e4_domekeeper', HOVER)],
                first={'e4_01': ['e4_fileserpent', 'e4_mirrorfile'], 'e4_02': ['e4_topiary'], 'e4_03': ['e4_copyist'], 'e4_04': ['e4_domekeeper']},
                swarm=('e4_sblot', SPHASE), boss={'e4_07': ('e4_shredder', 0.5)}),
        5: dict(kinds=[K('e5_assessor', SINGLE), K('e5_mortarscow', SINGLE), K('e5_distrainer', STEAL), K('e5_polarlens', HOVER), K('e5_sealedwagon', None, 'road', 'e5_outrider')],
                first={'e5_01': ['e5_mortarscow', 'e5_distrainer'], 'e5_02': ['e5_sealedwagon'], 'e5_03': ['e5_polarlens'], 'e5_04': ['e5_assessor']},
                swarm=('e5_sseal', SSWING), boss={'e5_06': ('e5_drydock', 0.5)}),
        6: dict(kinds=[K('e6_vaultkraken', SINGLE), K('e6_cellarghost', HOVER), K('e6_blankcheque', MIMIC), K('e6_patcher', SINGLE)],
                first={'e6_01': ['e6_cellarghost', 'e6_vaultkraken'], 'e6_02': ['e6_patcher'], 'e6_03': ['e6_blankcheque']},
                swarm=('e6_swax', SPLUNGE), boss={'e6_07': ('e6_paragraph', 0.5)}),
    },
    3: {
        1: dict(kinds=[K('e1_berthchain', WORM), K('e1_gleaner', STEAL), K('e1_cargotrap', MIMIC), K('e1_hatch', HOVER)],
                first={'e1_01': ['e1_berthchain', 'e1_gleaner'], 'e1_02': ['e1_cargotrap'], 'e1_03': ['e1_hatch']},
                swarm=('e1_smotes', SFLOW), boss={'e1_09': ('e1_lockkeeper', 0.5)}),
        2: dict(kinds=[K('e2_icemole', DIG, 'earth'), K('e2_lampcart', None, 'road', 'e2_lampguard'), K('e2_sporeballoon', MOOR, 'any'), K('e2_clingcap', LATCH)],
                first={'e2_01': ['e2_icemole', 'e2_clingcap'], 'e2_02': ['e2_sporeballoon'], 'e2_03': ['e2_lampcart']},
                swarm=('e2_scap', SPLUNGE), boss={'e2_07': ('e2_mushroomking', 0.5)}),
        3: dict(kinds=[K('e3_harpoon', SNIPE), K('e3_chaindog', STRAFE), K('e3_fencer', STRAFE), K('e3_colossus', SINGLE), K('e3_fence', SINGLE)],
                first={'e3_01': ['e3_chaindog', 'e3_fence'], 'e3_02': ['e3_colossus'], 'e3_03': ['e3_harpoon'], 'e3_04': ['e3_fencer']},
                swarm=('e3_sweld', STRAIL), boss={'e3_08': ('e3_breaker', 0.5)}),
        4: dict(kinds=[K('e4_countchain', WORM), K('e4_mirrorwarden', HOVER), K('e4_starlens', HOVER), K('e4_repeater', SINGLE), K('e4_shade', HOVER)],
                first={'e4_01': ['e4_countchain', 'e4_starlens'], 'e4_02': ['e4_shade'], 'e4_03': ['e4_mirrorwarden'], 'e4_04': ['e4_repeater']},
                swarm=('e4_sbead', SBLINK), boss={'e4_07': ('e4_reckoner', 0.5)}),
        5: dict(kinds=[K('e5_staticdrum', SINGLE), K('e5_foreman', SINGLE), K('e5_torchcrane', STRAFE, 'ground'), K('e5_ram', PLUNGE), K('e5_floodlight', LIGHT, 'ground')],
                first={'e5_01': ['e5_ram', 'e5_staticdrum'], 'e5_02': ['e5_floodlight'], 'e5_03': ['e5_torchcrane'], 'e5_04': ['e5_foreman']},
                swarm=('e5_srivet', SBOUNCE), boss={'e5_06': ('e5_twindock', 0.5)}),
        6: dict(kinds=[K('e6_sleeper', HOUSE, 'houses'), K('e6_ashdiver', HOVER), K('e6_embermortar', SINGLE), K('e6_flamescript', TRAIL), K('e6_censer', SWING)],
                first={'e6_01': ['e6_censer', 'e6_ashdiver'], 'e6_02': ['e6_flamescript'], 'e6_03': ['e6_sleeper'], 'e6_04': ['e6_embermortar']},
                swarm=('e6_sghost', SPHASE), boss={'e6_07': ('e6_torso', 0.5)}),
    },
}
# How many new waves a mission gets: one for so many seconds of it.
EVERY = {1: 19.0, 2: 15.0, 3: 15.0}
# What the new kinds pay over what enemies as strong as they usually pay, by episode: they are harder to catch (measured
# with the autopilot, so that a mission's credits stay what they were). Their old waves are reckoned without it.
PAY = {1: {1: 1.677, 2: 1.482, 3: 1.754, 4: 1.765, 5: 1.0, 6: 1.144}, 2: {1: 1.754, 2: 1.38, 3: 1.066, 4: 1.435, 5: 0.72, 6: 0.789}, 3: {1: 2.628, 2: 1.417, 3: 2.031, 4: 1.162, 5: 1.193, 6: 1.0}}
SHARE = 0.55   # ... and at most this share of what the mission's enemies are worth
KEEP, LAST = 0.6, 0.8   # of a kind's waves in a mission go as long as there is another to take, and at most
MOST = 4        # times one kind comes in a mission
# Missions whose first throw of the dice put something new right beside the worst of the old: thrown again.
AGAIN = {(2, 'e1_06'): 1}
# Old kinds with a single wave in the whole part: it stays.
STAY = {(2, 'e5_relaymast')}


# ------------------------------------------------------------------------------------------------ the data
def read_enemies():
    out, cur = {}, None
    for path in sorted(glob.glob(ROOT + '/data/enemies/*.txt')):
        for line in open(path, encoding='utf-8'):
            m = re.match(r'enemy\s+(\S+)', line)
            if m:
                cur = out[m[1]] = dict(name=m[1], hp=10.0, score=50.0, worth=1.0, drops=0.0, brings=[], kind='air')
                pay = PAY[PART].get(int(m[1][1]), 1.0) if path.endswith('foes.txt') else 1.0
            elif cur and line.startswith(' ') and line.strip():
                w = line.split()
                if w[0] in ('hp', 'score', 'worth'):
                    cur[w[0]] = float(w[1]) / (pay if w[0] == 'score' else 1.0)
                elif w[0] == 'kind':
                    cur['kind'] = w[1]
                elif w[0] == 'drop' and w[1] == 'credits' and 'mode=arcade' not in line:
                    v = re.search(r'value=(\d+)', line)
                    cur['drops'] += float(w[2]) * float(v[1] if v else 50)
                elif w[0] in ('worm', 'gather', 'flock', 'split'):
                    cur['brings'].append((w[1], int(float(w[2]))))
                elif w[0] == 'moor':
                    cur['brings'].append((w[1], 1))
                elif w[0] == 'part':
                    cur['brings'].append((w[1], 1))
    return out


def worth(e, name):
    """Credits one of these brings: its score, most of its drops, and all it brings along."""
    d = e[name]
    return d['score'] * d['worth'] + 0.8 * d['drops'] + sum(n * worth(e, b) for b, n in d['brings'])


# What the grounds are (a theme's `style`): no footing at all, open water, wild earth and ice, too rough to drive on.
AIR = {'-', 'clouds', 'sunface', 'corona'}
WATER = {'reef', 'swell', 'floes', 'kelp', 'drowned', 'lilies', 'pontoon', 'port', 'island'}
EARTH = {'ice', 'packice', 'needles', 'tundra', 'shards', 'glass', 'columns', 'geodes', 'regolith', 'quarry', 'canyon', 'gorge', 'rock', 'sand',
         'slag', 'springs', 'saltpan', 'bones', 'mudflat', 'ruins', 'scrap'}
ROUGH = {'needles', 'columns', 'geodes', 'tangle', 'jungle', 'folds', 'comb', 'mould', 'caps', 'gorge', 'shards', 'bones', 'wrecks', 'pods', 'lattice', 'hive'}


def read_themes():
    """The themes resolved along `like`: space, style, the water's level and whether it glows."""
    raw = {}
    for path in sorted(glob.glob(ROOT + '/data/themes*.txt')):
        cur = None
        for line in open(path, encoding='utf-8'):
            m = re.match(r'theme\s+(\S+)', line)
            if m:
                cur = raw[m[1]] = []
            elif cur is not None and line.startswith(' ') and line.split():
                cur.append(line.split())
            elif line.strip() and not line.startswith('#'):
                cur = None

    def resolve(name, seen=()):
        d = {}
        for w in raw[name]:
            if w[0] == 'like' and w[1] in raw and w[1] not in seen:
                d.update(resolve(w[1], seen + (name,)))
        d.update({w[0]: w[1:] for w in raw[name] if w[0] in ('space', 'style', 'water')})
        return d

    out = {}
    for name in raw:
        d = resolve(name)
        water = d.get('water', [])
        out[name] = dict(space='space' in d and (not d['space'] or float(d['space'][0]) > 0), style=d.get('style', ['-'])[0],
                         level=float(water[0]) if water else -9.0, glows=len(water) > 2 and float(water[2]) > 0.4)
    return out


class Event:
    def __init__(self, line):
        self.raw = line
        m = re.match(r'(\s+at\s+)(\S+)(\s+)(\S+)\s*(.*)$', line.rstrip('\n'))
        self.t = float(m[2]) if m else None
        self.type = m[4] if m else None
        self.rest = m[5] if m else ''
        self.enemy = self.rest.split()[0] if self.type in ('wave', 'ground', 'obstacle', 'boss') and self.rest else None
        self.kv = dict(re.findall(r'(\w+)=("[^"]*"|\S+)', self.rest)) if m else {}
        self.new = False

    def count(self):
        n = int(self.kv.get('n', 1)) * (2 if self.kv.get('mirror', '0') != '0' else 1)
        return n * max(1, int(self.kv.get('repeat', 1)))

    def hard(self):
        """Only on the harder difficulties."""
        return int(re.match(r'\d+', self.kv.get('diff', '0'))[0]) >= 3

    def loot(self):
        d = self.kv.get('drop', '')
        return d not in ('', 'credits') or 'item' in self.kv


WIDTH = [6]   # how wide a mission writes its times


def made(t, text, new=True):
    e = Event('  at %s%s\n' % (('%.1f' % t).rstrip('0').rstrip('.').ljust(WIDTH[0] - 1) + ' ', text))
    e.new = new
    return e


# ------------------------------------------------------------------------------------------------ a mission
def allowed(kind, theme):
    """Whether a kind can stand on, or come out of, or drive over a ground."""
    if kind.needs == '':
        return True
    style = theme['style']
    solid = not theme['space'] and style not in AIR and style not in WATER
    return {'any': not theme['space'] and style not in AIR, 'ground': solid, 'houses': solid, 'earth': solid and style in EARTH,
            'road': solid and style not in ROUGH, 'sea': style in WATER and theme['level'] >= 0.0 and not theme['glows']}[kind.needs]


def grounds_of(text, length):
    """The mission's grounds in the order they come: (from when on, theme), as Data.cpp reads them."""
    out = [(-99.0, re.search(r'^\s+theme\s+(\S+)', text, re.M)[1])]
    for m in re.finditer(r'(?m)^\s+journey\s+(\S+)\s+at=(\S+)', text):
        at = float(m[2])
        out.append((at * length if at <= 1.0 else at, m[1]))
    for m in re.finditer(r'(?m)^\s+at\s+(\S+)\s+(?:theme|shift)\s+(\S+)', text):
        out.append((float(m[1]), m[2]))
    return sorted(out)


def fits(kind, t, grounds, themes):
    """Whether the ground that comes in at the top suits it, from its first to its last ship (a border takes a while)."""
    before, after = (18.0, 3.0) if kind.needs == 'houses' else (1.0, 11.0) if kind.how is None else (1.0, 8.0) if kind.how is STRAFE else (1.0, 3.0)
    over = [g for i, g in enumerate(grounds) if g[0] <= t + after and (i + 1 == len(grounds) or grounds[i + 1][0] > t - before)]
    return all(allowed(kind, themes[g[1]]) for g in over)


def waves_of(kind, t, k, rng, events, enemies, tail=''):
    """The lines of one appearance; k counts its appearances in the episode."""
    if kind.how is None:
        # A convoy: a guard, the rich ones, a guard.
        n = 2 if k == 0 else 2 + k % 2
        x = rng.choice([200, 360, 520])
        out = [made(t, 'ground %s x=%d%s' % (kind.guard, x, tail)), made(t + 2.4, 'ground %s n=%d form=column gap=2.6 x=%d%s' % (kind.name, n, x, tail))]
        if k % 3 != 2:
            out.append(made(t + 2.4 + 2.6 * n, 'ground %s x=%d%s' % (kind.guard, x, tail)))
        return out
    how = kind.how[k % len(kind.how)]
    how = how.format(l=rng.randrange(150, 270, 10), r=rng.randrange(450, 580, 10), x=rng.randrange(200, 530, 10))
    kindword = 'ground' if enemies[kind.name]['kind'] == 'ground' else 'wave'
    if kind.how is STEAL:
        # A thief comes where there is something to steal.
        near = [e.t for e in events if e.type == 'pickup' and e.rest.split()[0] in ('credits', 'shield', 'armor') and abs(e.t - t) < 9]
        if near:
            t = max(1.0, min(near, key=lambda q: abs(q - t)) + 0.8)
    return [made(t, '%s %s %s%s' % (kindword, kind.name, how, tail))]


def compose(name, text, ep, state, enemies, themes, usage):
    again = AGAIN.get((PART, name), 0)
    rng = random.Random('%d %s%s' % (PART, name, ' %d' % again if again else ''))
    lines = text.splitlines(keepends=True)
    events = [Event(l) for l in lines]
    length = float(re.search(r'^\s+length\s+(\S+)', text, re.M)[1])
    music = re.search(r'^\s+music\s+(\S+)', text, re.M)
    grounds = grounds_of(text, length)
    timed = [e for e in events if e.t is not None]
    WIDTH[0] = max(len(m) for m in re.findall(r'(?m)^\s+at (\S+\s+)\S', text)[:12])
    boss_t = min([e.t for e in timed if e.type in ('boss', 'warn')] or [length - 10])
    others = [e.t for e in timed if e.type == 'theme']
    span = min([boss_t - 5] + ([others[0] - 6] if others else []))
    table = TABLE[PART][ep]
    kinds = {k.name: k for k in table['kinds']}
    ways = [8.0 + q for q in range(int(max(1.0, span - 20.0)))]

    def share(k):
        return sum(fits(k, q, grounds, themes) for q in ways) / len(ways)

    # First appearances: this mission's, and those that found no fitting ground when it was their turn.
    first = state['late'] + table['first'].get(name, [])
    fresh = [kinds[f] for f in first if share(kinds[f]) > 0.0][:2]
    state['late'] = [f for f in first if kinds[f] not in fresh]
    pool = [kinds[f] for f in state['known'] if share(kinds[f]) > 0.12] + fresh
    state['known'] += [k.name for k in fresh]
    rest = sorted([k for k in pool if k not in fresh], key=lambda k: (state['used'][k.name], rng.random()))
    want = 5 if len(pool) > 4 else len(pool)
    cast = fresh + rest[:want - len(fresh)]
    total = sum(worth(enemies, e.enemy) * e.count() for e in timed if e.enemy and e.type != 'boss' and not e.hard())
    added, clear = [], []
    mini = table['boss'].get(name)
    if mini:
        # The mini-boss: its own quiet before it, and the mission's music again behind it.
        t = round(span * mini[1])
        added += [made(t - 4, 'music boss'), made(t - 3, 'warn'), made(t, 'boss %s' % mini[0])]
        if music:
            added.append(made(t + 1, 'music %s' % music[1]))
        clear.append((t - 6.5, t + 4.0))
    n = max(5, int(round(span / EVERY[PART])))
    if mini:
        n = max(4, n - 2)
    slots = [8.0 + (span - 14.0) * (i + 0.5) / n + rng.uniform(-2.0, 2.0) for i in range(n)]
    slots = [t for t in slots if not any(a - 6 < t < b for a, b in clear)]
    spent = sum(worth(enemies, e.enemy) for e in added if e.type == 'boss')
    order, queue = [], []
    shown, here_used = set(), collections.Counter()
    turn = 0
    for i, t in enumerate(slots):
        k = None
        for d, f in enumerate(fresh):
            # A first appearance goes to the first slot from which on its ground is there.
            if f not in shown and (d == 0 or i >= 2 or fresh[0] in shown) and fits(f, t, grounds, themes):
                k = f
                break
        if not k:
            ready = [q for q in cast if (q not in fresh or q in shown) and here_used[q] < MOST and fits(q, t, grounds, themes)]
            if not ready:
                continue
            k = min(ready, key=lambda q: (here_used[q], (cast.index(q) - turn) % len(cast)))
            turn += 1
        here_used[k] += 1
        alone = k in fresh and k not in shown
        shown.add(k)
        order.append(k)
        new = waves_of(k, t, state['used'][k.name], rng, timed, enemies)
        cost = sum(worth(enemies, e.enemy) * e.count() for e in new)
        if not alone and spent + cost > SHARE * total:
            # Too rich for what is left: the first way it comes is the smallest.
            new = waves_of(k, t, 0, rng, timed, enemies)
            cost = sum(worth(enemies, e.enemy) * e.count() for e in new)
            if spent + cost > SHARE * total * 1.12:
                continue
        state['used'][k.name] += 1
        spent += cost
        added += new
        if alone:
            clear.append((t - 3.0, t + ( 8.5 if k.how is None else 7.0 )))
    # The swarm flier as a set piece, once or twice.
    sname, show = table['swarm']
    for frac in ([0.3, 0.78] if span > 120 else [0.55]):
        t = span * frac + rng.uniform(-3, 3)
        while any(a - 1 < t < b for a, b in clear):
            t += 3.0
        if t < span:
            added.append(made(t, 'wave %s %s' % (sname, show[state['used'][sname] % len(show)])))
            state['used'][sname] += 1
            spent += worth(enemies, sname) * added[-1].count()
    # Two more for the harder difficulties, if there is as much to take away again.
    extra = 0.0
    room = sum(worth(enemies, e.enemy) * e.count() for e in timed if e.hard() and e.enemy and e.type in ('wave', 'ground', 'obstacle') and not e.loot() and 'hold' not in e.kv and e.t < boss_t)
    for frac in (0.42, 0.86):
        ready = [k for k in cast if k in shown and k.how is not None]
        if not ready or name.endswith(('_01', '_02')) and ep == 1:
            continue
        k = ready[(turn + int(frac * 10)) % len(ready)]
        t = span * frac + rng.uniform(-3, 3)
        while any(a - 1 < t < b for a, b in clear) or ( t < span and not fits(k, t, grounds, themes) ):
            t += 3.0
        if t < span:
            new = waves_of(k, t, state['used'][k.name] + 1, rng, timed, enemies, ' diff=3')
            cost = sum(worth(enemies, e.enemy) * e.count() for e in new)
            if extra + cost > room * 1.05:
                new = waves_of(k, t, 0, rng, timed, enemies, ' diff=3')
                cost = sum(worth(enemies, e.enemy) * e.count() for e in new)
            if extra + cost > room * 1.05:
                continue
            extra += cost
            added += new
    # What goes: first all that would stand beside a first appearance, then the most common kinds near the new waves.
    gone, cut = set(), collections.Counter()

    def can(e):
        return e.enemy and (PART, e.enemy) not in STAY and e.type in ('wave', 'ground', 'obstacle') and not e.loot() and 'hold' not in e.kv and e.t < boss_t

    freed = {False: 0.0, True: 0.0}
    for e in timed:
        if can(e) and any(a < e.t < b for a, b in clear):
            gone.add(e)
            cut[e.enemy] += 1
            freed[e.hard()] += worth(enemies, e.enemy) * e.count()
    here = collections.Counter()
    for e in timed:
        if e.enemy:
            here[e.enemy] += 1
    news = [e.t for e in added if e.enemy]

    def weight(e):
        near = min([abs(e.t - t) for t in news] or [99])
        # None of the old kinds is to vanish: when most of its waves here are gone, others go first.
        worn = 1.0 if cut[e.enemy] >= KEEP * here[e.enemy] else 0.0
        return usage[e.enemy] * 3.0 - worn + here[e.enemy] / max(1, sum(here.values())) * 1.5 - min(near, 12.0) / 40.0

    for hard, goal in ((False, spent), (True, extra)):
        rest = [e for e in timed if can(e) and e not in gone and e.hard() == hard]
        dice = {e: rng.uniform(0, 0.12) for e in rest}
        while rest:
            e = max(rest, key=lambda q: weight(q) + dice[q])
            rest.remove(e)
            if here[e.enemy] > 3 and cut[e.enemy] + 1 > LAST * here[e.enemy]:
                continue
            c = worth(enemies, e.enemy) * e.count()
            if freed[hard] >= goal * 0.97:
                break
            if freed[hard] + c > goal * 1.12 + 30:
                continue
            # No empty sky: something new or old within reach of the hole.
            left = [o.t for o in timed if o.enemy and o not in gone and o is not e and not o.hard()] + [o.t for o in added if o.enemy and not o.hard()]
            before, after = max([q for q in left if q <= e.t] or [0.0]), min([q for q in left if q > e.t] or [boss_t])
            if not hard and after - before > (17.0 if ep == 6 else 13.0):
                continue
            gone.add(e)
            freed[hard] += c
            cut[e.enemy] += 1
    # Together again, in the order of time; comments and heads stay where they were.
    out = []
    added.sort(key=lambda e: e.t)
    for e in events:
        if e.t is not None:
            while added and added[0].t < e.t:
                out.append(added.pop(0).raw)
        if e in gone:
            continue
        out.append(e.raw)
    out += [e.raw for e in added]
    return ''.join(out), dict(spent=spent, freed=freed[False], hard=extra, hfreed=freed[True], total=total, cast=[k.name for k in cast], n=len(order), gone=len(gone))


def main():
    a = argparse.ArgumentParser()
    a.add_argument('--base', required=True)
    a.add_argument('--write', action='store_true')
    a.add_argument('--only', default='')
    o = a.parse_args()
    enemies, themes = read_enemies(), read_themes()
    for ep in range(1, 7):
        if o.only and o.only != 'e%d' % ep:
            continue
        files = sorted(glob.glob('%s/levels/e%d/*.txt' % (o.base, ep)))
        texts = {}
        for f in files:
            text = open(f, encoding='utf-8', newline='').read().replace('\r\n', '\n')
            m = re.search(r'^level\s+(\S+)', text, re.M)
            if m:
                texts[m[1]] = (f, text)
        # The main line in its order, a secret mission after the ones it hangs on.
        names = sorted(texts, key=lambda n: (4.5 if n.endswith('s1') else 8.5) if '_s' in n else float(n[3:]))
        ships = collections.Counter()
        for n in names:
            for l in texts[n][1].splitlines():
                e = Event(l)
                if e.enemy and e.type != 'boss':
                    ships[e.enemy] += e.count()
        usage = {k: v / max(1, sum(ships.values())) for k, v in ships.items()}
        state = dict(known=[], late=[], used=collections.Counter())
        for n in names:
            f, text = texts[n]
            if len(re.findall(r'^level\s', text, re.M)) != 1:
                print(n, 'several missions in a file: left alone')
                continue
            new, info = compose(n, text, ep, state, enemies, themes, usage)
            print('%-7s new %2d for %6.0f, %2d gone for %6.0f of %6.0f; hard %5.0f / %5.0f  %s' % (n, info['n'], info['spent'], info['gone'], info['freed'], info['total'], info['hard'], info['hfreed'], ' '.join(info['cast'])))
            if o.write:
                open(ROOT + '/data/levels/e%d/%s' % (ep, os.path.basename(f)), 'w', encoding='utf-8', newline='\n').write(new)
        # The swarm between the waves.
        for f in glob.glob('%s/episodes/*.txt' % o.base):
            text = open(f, encoding='utf-8', newline='').read()
            if not re.search(r'^episode\s+%d\b' % ep, text, re.M):
                continue
            s = TABLE[PART][ep]['swarm'][0]
            text = re.sub(r'(?m)^(  swarm every=[^\r\n]*)', lambda m: m[1] if s in m[1] else m[1] + ' ' + s, text, count=1)
            if o.write:
                open(ROOT + '/data/episodes/' + os.path.basename(f), 'w', encoding='utf-8', newline='').write(text)
        print('     ', dict(state['used']))


if __name__ == '__main__':
    main()
