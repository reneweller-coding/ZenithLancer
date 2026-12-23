# Zenith Lancer – data files

Everything the game is made of lives in `data/` as plain text. The program reads every `.txt` below `data/`
(except `data/story/<other language>/`). Run `ZenithLancer --validate` after every change: it lists errors
(the game would misbehave) and warnings (unknown values, missing models or texts).

## Syntax

```
# a comment (a "#" followed by a space, or at the start of a line)
enemy dart                       <- a block: its type and its name
  model dart                     <- lines of the block: a key, then words
  fire aimed every=1.2 speed=220 color=#ff6040   <- key=value words are named values
  title "Two words"              <- quotes keep words together
> A line of prose (story texts)  <- lines starting with ">" are prose
```

- A block's head line starts at the beginning of the line; the block's own lines are **indented** (two spaces).
  That is how `model e1_dart` inside an enemy is a value and not a new model block.
- Names are lower case ASCII with `_` (`e1_drone`, `boss_warden`). Every name is global per type: two episodes
  must not define the same enemy or model name, so prefix with the episode (`e3_borer`).
- Numbers may be ranges `a..b` where noted (guns: the value grows from the first to the last power level).
- Colours: `#rgb`, `#rrggbb`, or palette names: white black steel gunmetal graphite silver ivory sand rust crimson
  red orange amber gold yellow lime green olive teal cyan sky blue navy violet magenta pink bone flesh moss chitin
  plasma ember.

## The field and directions

- The field is 720 wide and 800 high (field units). x grows to the right, y grows **down** the screen.
- Enemies usually enter above the top (y = -40) and fly down. The pilot lives in the lower part.
- Angles are in degrees: **0 points down the screen**, 90 to the left, 180 up, -90 (or 270) to the right.
- Time in missions is in seconds from the start (the timeline stands still while a boss lives).
- Speeds are field units per second (the field is 800 high: 200 crosses it in 4 s).

## Models (`data/models/*.txt`)

A model is built from parts. Model space: x right, y up towards the camera, **-z is the nose** (forward). One unit
is one field unit; a small fighter is ~30 long, a pilot's ship ~36, a boss 150–300.

```
model dart scale=1
  part hull len=34 wid=12 hgt=7 shape=dart color=#a33
  part wing span=16 root=14 tip=4 sweep=8 z=4 thick=1.4 color=#822 stripe=#ddd
  part engine r=3 len=8 x=4 z=14 glow=#ff8030
  part dome rx=3 ry=2.5 rz=5 z=-4 y=3 color=#4cf emit=0.4
```

Every part takes `x y z` (its place), `rot` (degrees about the up axis), `pitch`, `roll`, `color`, `emit` (0..1:
how much it glows; 1 = full light, good for lamps, cockpits, cores), `noise` (facet brightness variation, default
0.06), `mirror=1` (also built mirrored at -x; wings and off-centre engines/guns mirror by default), and
`group=head` (turns towards the pilot when the enemy has `aimhead 1`; give `pivot=x,z`) or `group=spin` (spins,
`spin=` degrees/s).

| part | values |
|---|---|
| `hull` | `len wid hgt shape=dart/cigar/wedge/blob/box/needle/tear/hammer/arrow/hex seg round=2 (higher = boxier) belly=0.55 nose= tail=` — a body lofted along z |
| `wing` | `span root tip sweep thick dihedral stripe=colour` — from x=0 outwards to +x (mirrored) |
| `fin` | `h root tip sweep thick` — a vertical plate |
| `engine` | `r len r2 glow=colour seg` — a cylinder along z with a glowing nozzle at +z (exhaust is drawn there) |
| `gun` | `r len` — a barrel along z |
| `cone`, `spike` | `r len r2` — a cone, tip forwards (-z) |
| `disc` | `r h seg` — a flat cylinder about the up axis (saucers, turret bases) |
| `dome` | `r rx ry rz glass=1` — a half ellipsoid on top |
| `sphere`/`ball` | `r rx ry rz seg` |
| `light` | `r` — a small glowing ball (always full glow) |
| `box` | `w h d taper` (taper: top smaller) |
| `ring` | `r thick seg` — a torus about the up axis |
| `crystal` | `r len seg` — a double pyramid along z |
| `plate` | `pts="x,z;x,z;..." thick` — a flat star-shaped outline |
| `greeble` | `n w d size seed` — random small boxes on an area (detail); they sit on what the lines before them built, none stands beside it |

What a part is made of follows from its kind, its colour and the model's skin: engines, guns and dark greys are bare
metal, near-black is rubber, long glowing domes (`emit` 0.2 to 0.85 and `rz` well over `rx`, or `glass=1`) are canopies,
spheres with `noise` 0.15 and more are stone, everything else is painted plates. `surf=` on a part says it outright:
paint metal glass dark grown crystal rock lamp lattice plain. Round parts with `seg` 10 or more (or without `seg`) are
circles and get as many sides as their size asks for; fewer than 10 are a shape of their own (hexagon, octagon).

`skin <built|grown|crystal|rock>` as a line of the model tells what the whole of it is made of; without it the model is
built, or takes its skin from the looks (below).

Use `--gallery work/gallery.png` to see every model on one sheet, `--only "e1_*,lancer"` for some of them, `--only guns`
for every gun and every hull with its gear on, `--hurt 0.3` for their scars at that share of their strength (`--shot`
takes `--hurt`, too).

## Looks (`data/looks/*.txt`)

What only the picture needs: this folder is not part of the checksum replays carry, so it may change without making
them old.

```
skin grown                  # built | grown | crystal | rock
  of hv_* *_pod e4_beetle   # models by name, one "*" for anything; later lines count more than earlier ones

mounts lancer               # where a hull (its model's name) carries its gear
  mount front x=5 z=-9      # the front gun's outer barrels (also at -x); centre z=-14: the one in the middle
  mount rear x=6 z=9        # the rear gun's pair (also at -x)
  mount side x=14 z=2       # the sidekicks' brackets
  mount gen x=0 z=5         # generator; special x= z=; shield x= z= (a pair)
```

A hull needs no mounts: without them the front gun sits where the hull's own `gun` parts are (they make way for it) or
beside the canopy, the rest finds its place from the hull's length and span, and everything stands on its upper side.
A gun's shape follows its `sound` and its first line of shots at its level (barrels for `row`, a fan, a launcher, a
coil, rails, a lens, a mortar ...), its lights the shots' `color`; it grows at levels 4 and 8.

## Enemies (`data/enemies/*.txt`)

```
enemy e1_dart
  title "Dart"                 # shown on boss bars
  model e1_dart
  kind air                     # air | ground | boss | part | obstacle
  hp 8
  radius 14                    # hit circle (field units; ground enemies are scaled automatically)
  score 60                     # points, and credits in the campaign
  speed 200                    # path speed
  path dive turn=60            # its usual path (a wave may override any value)
  face move                    # move | down | up | player | spin | fixed
  aimhead 1                    # the model's head group turns to the pilot
  scale 1                      # model size
  fire aimed every=1.6 delay=0.8 speed=220 bullet=orb color=#ff7050
  drop credits 0.3 value=40    # what  chance  [value=] [item=] [mode=campaign|arcade]
  drop power 0.08 mode=arcade
  explode small                # small | medium | large | huge
  contact 15                   # damage when it rams the pilot
  life 40                      # seconds it may stay on the field before it is gone (long trains: more)
  part e1_turret x=-20 z=10    # parts fixed to it (their own enemy entries, kind part); x/z scale with `scale`, y lifts it
  shielded 1                   # cannot be hurt while parts live
  solid 1 / invulnerable 1     # obstacles: bullets stop / it cannot be destroyed
  scenery 1                    # a structure of the ground (kind ground): see below
  ruin ruin_metal              # what it leaves when destroyed (another enemy entry: scenery, invulnerable, solid 0)
  swarm 1                      # a swarm flier (an episode's "swarm" line sends it): not in the kill ratio
  worth 0.2                    # the share of its score paid as credits in the campaign (default 1)
  tether 15                    # tether pairs: each second of a wave binds to the first (parts: a chain); the beam
                               #   between them hurts this much a second (x4, like lasers) - kill one end to break it
  flock e1_glimmer 6 r=90      # brings this many followers that circle it; without it they dive at the pilot
  split e1_cargobit 2          # breaks into these when destroyed (a fan downwards)
  guard 120                    # degrees of shield about its facing: hits from there spark off (face spin turns it)
  mend 14 170                  # mends the hurt near it (not bosses, parts, rocks): hit points a second, range
  phase 2.2 1.4                # seconds solid, seconds faded out of reach (no hits, no ramming, no fire)
  pull 55 220                  # drags the pilots' ships towards it: field units a second (falls off), range
```

Ground enemies stand on the ground below and move with it; all guns hit them.

Structures (`scenery 1`, data/enemies/structures.txt) are the ground's silos, tanks, masts and halls, the drums,
crates, lamps and carts between them, and its guns and launch pads. The pilots' shots and beams hit them and fly on,
so they swallow no shot meant for an enemy. The kill count, the chain, the music's intensity, the mission's end and
the archive leave them alone; seeking weapons, sidekicks and the autopilot go only for those that fire (guns and pads).
At a mission's start the field is built up already (guns only in its upper half). Destroyed, they give points (at the
chain's multiplier) and a little money that grows with the episode (×1 to ×8), and they leave their `ruin`. The
game places them itself, from the theme's `structures` lines; missions do not name them. Bosses hold the timeline until
they die; give them parts and phases. Parts sit in the parent's frame: x to its right, z towards its nose.

How structures look is written by `tools/gen_architecture.py --write` (tools/arch/, the same in every part, part one's is
the source): every world has a way of building, and every function (a radar station, a store, a mast) several ways of being put
together, so no two worlds share a house. Grounds that are another place than their base theme have a people of their own,
whose buildings stand in for the base theme's one by one, as strong, as large and worth as much
(data/enemies/structures_more.txt, data/models/structures_more.txt; `# NEW stands in for OLD`), and their own `structures`
and `landmark` lines. All of it is written by the tool: change the tables in tools/arch/, not these files. A new ground
that is a place of its own: a class with its colours and thirteen simple things in tools/arch/grounds*.py, a row in
tools/arch/places.py (which base it stands in for, the names, the themes, its landmarks in `SIGHTS`), then `--propose` and
`--write`; `--sheet OUT.png KEY` shows it.

Landmarks (data/enemies/landmarks.txt) are structures too, `scenery 1`, `invulnerable 1`, `solid 0`, with a `site`; see
"Landmarks" below.

HP guide (normal difficulty): popcorn 4–12, fighters 15–40, gunships 60–150, heavy ground 80–250, mini-bosses
400–1200, bosses 2500 (episode 1) to 12000 (episode 5). The pilot's front gun does ~25 dmg/s at level 1 and
~150–250 at level 11; with rear gun and sidekicks a late ship does 300–500.

### What an enemy can do (`src/Foes.cpp`; the picture: `src/FoeFx.cpp`)

Traits are lines of an enemy entry. Each has a tell the player can read and an answer; the archive names both under
"Eigenart" (`traitsOf` in src/AppArchive.cpp). A gun, a path and one trait are usually enough for one enemy. `bay`,
`gather`, `mimic` and `dive` keep their stage in the same place: only one of the four per enemy. What an enemy brings
along (segments, what it launches, lays or calls) does not count for the kill ratio.

| line | what it does | what the player sees, and does |
|---|---|---|
| `bay <enemy> N gap=.35 every=5 shell=.3 hold=.3 z=0` | a bay that opens every `every` s and launches N; shut, only the share `shell` of a hit gets through; hits worth `hold` of its strength into the open bay jam it for good | the shutter flashes, then opens: shoot into it |
| `blast R DAMAGE near=0 warn=.6` | explodes when destroyed: hurts pilots within R, enemies four times as much; with `near` it goes off by itself after `warn` s when a pilot is that close | shoot it while it is among its own, stay away from it |
| `fuse SECONDS RANGE` | sets off the next one with a `fuse` within RANGE: chains of mines | one shot at an end burns the whole chain down |
| `worm <segment> N gap=26 cut=0` | N segments follow in its track. `cut=0`: only the last one can be hurt, and it gets faster as it gets shorter; `cut=1`: every joint can be shot, what is behind it flies on by itself | the tail glows |
| `lay <enemy> N step=60 skip=0` | leaves N behind on its way, one every `step` units, every `skip`-th left out (a gap); laid ones with `tether` are joined each to the one before: a web | shoot the layer, fly through the gap |
| `moor <winch> LENGTH damage=9` | a balloon on a cable to a winch on the ground; the cable hurts | the winch shot, it flies up and away |
| `gather <enemy> N r=36 hold=80 loose=5` | N ships join it to one: its fire lines with `parts=1` only then, those with `parts=0` only apart; `hold` damage breaks them up for `loose` s | the ring closes: break it |
| `search <enemy> N arc=34 range=420 spot=.7 sweep=50` | a light that swings; `spot` s in it and N of the enemy come from above | keep out of the cone, shoot the lamp |
| `mimic <what> NEAR` | looks like a pickup (`credits power shield armor weapon special life cube`), a building (`house`) or another enemy until a pilot is within NEAR or it is hit | the false one flickers and does not turn |
| `mirror DEGREES speed=250` | throws shots back that hit it within DEGREES about its facing (beams are cut off) | from the side, from behind, or when it turns |
| `dome R` | shots from outside die at R; the ones under it are safe | fly in |
| `lens R DEGREES` | bends the pilots' shots within R by DEGREES a second | shoot past it, or it first |
| `jam R side rear shield` | silences the named things of a pilot within R: sidekicks, rear gun, the shield's regrowth | leave the field |
| `rally FACTOR RANGE` | the enemies within RANGE fire FACTOR times as often | lines run to those it drives: it first |
| `echo SECONDS` | throws the pilots' shots back as its own after SECONDS | do not hold the trigger under it |
| `trail SECONDS DAMAGE` | a burning line behind it | do not cross its track |
| `dive UP DOWN reach=140` | UP s in reach, DOWN s out of reach (under the ground, under water, under clouds), and up to `reach` closer to the pilot | the boil shows where it comes up |
| `latch SECONDS slow=.6 shake=5` | clings to a ship, slows it to `slow` and bursts (its `blast`); `shake` turns from side to side throw it off | shoot it on its way, or shake |
| `steal N` | carries off N pickups and leaves with them; shot, it gives them back | after it |
| `panic FACTOR` | once one of its wave is hit they all flee FACTOR times as fast | the first shot has to sit |
| `pass 1` | (a flock's followers) guard the nearest other ship when their leader dies | the guards first, or not at all |
| `burns 1` | it is a fire: flames and smoke on it | wait until it is out |
| `tint #c` | the colour of its lines and fields (default: its first gun's) | |

`invulnerable 1`, `solid 0`, `life 7` and `burns 1` on a `kind ground` entry make a burning place for the `bomb`
pattern below. Spawners do not launch faster on the harder difficulties (what they launch already fires faster).

### Fire patterns

`fire <pattern> key=value ...` — several per enemy. Common values: `every` (s), `delay` (first shot), `speed`,
`n`, `spread` (degrees between bullets, or units for `down`), `dir` (degrees, 0 down), `bullet`
(orb needle big ring missile mine shard wave), `color`, `burst` (volleys in a row) + `gap`, `rot` (degrees each
volley turns: rings/spirals), `accel`, `x`/`z` (muzzle in the enemy's frame), `mirror=1` (also from -x),
`cap` (max volleys), `from`/`until` (only while hp share ≤ from and > until: boss phases), `diff=N`
(only from difficulty N; `diff=A-B` only in that span), `size`, `damage`, `life`. With `mirror=1` the second muzzle
mirrors `dir` and `rot` too (symmetric beams and fans).

| pattern | what |
|---|---|
| `aimed` | n bullets fanned by `spread` at the pilot |
| `fan` | n bullets around `dir` (for `face fixed/spin` enemies relative to their heading) |
| `ring` | n bullets all round, turning by `rot` each volley |
| `spiral` | like ring, usually small n, short `every`, `rot` 10–20 |
| `down` | n bullets side by side (`spread` = spacing in units) going `dir` |
| `rain` | n bullets randomly within ±`spread` of `dir` |
| `wall` | a row across the whole field with a gap to slip through |
| `missile` | homing bullets (`turn` degrees/s, homing stops after 2.5 s) |
| `mine` | drifting mines that burst into a ring |
| `laser` | a beam: `warn` (s of warning line), `dur`, `width`, `damage` (×4 a second while it touches: 40 costs 160/s); aimed unless `dir`/`rot` given (or `aim=1`/`aim=0` says so); `rot` sweeps (degrees/s) |
| `spawn` | launches an enemy: `spawn=e2_drone` (its own path, or `path=` and path values on the fire line); `spawn=e1_shard\|e2_lancefish\|...` takes the one of the mission's episode. Launched from a ground unit (a launch pad) it first rises from the ground for 1.4 s, out of reach, and counts like a swarm flier |
| `mortar` | shells onto the place where the pilot is now: a ring closes there for `warn` s, then they strike within `size` for `damage`; `n` with `spread` about it, `splinters=8` thrown at `speed` |
| `bomb` | drops onto the ground below (`warn` s of falling) and leaves `spawn=<ground enemy>` there, usually a fire |
| `snipe` | a sight that turns after the pilot (`turn` degrees/s) and, once it has held the line for `warn` s, fires a beam (`width`, `damage`); crossing its line quickly shakes it off |
| `radio` | says a radio line once: `fire radio e5_10_r7 from=0.5` (a boss's taunt at half strength) |

Bullet damage defaults: orb 6, needle 5, big 12, ring 8, missile 10, mine 10, shard 5, wave 7. The difficulty
scales fire rate, bullet speed and damage. Keep normal difficulty fair: telegraph big attacks, leave gaps.

## Paths

`path <name> key=value` on an enemy or `path=<name>` on a wave line. Values: `speed`, and:

| path | values | what |
|---|---|---|
| `straight` | `dir accel` | a straight line |
| `dive` | `turn` | down, leaning towards the pilot at first, accelerating |
| `sine` | `amp freq phase` | down, weaving |
| `zigzag` | `amp freq` | down in a zigzag |
| `swoop` | `side=1/-1 cx cy dur` | in from the left (1) or right (-1), a curve through (cx, cy), out the other side in `dur` s |
| `arc` | `side turn dir` | in from above, bending away to one side |
| `strafe` | `side y amp freq` | across the field at height y |
| `uturn` | `stop r` | down to `stop`, a U-turn, away up |
| `loop` | `stop r` | down to `stop`, a full loop, on down |
| `hover` | `stop wait amp freq exit` | down to `stop`, stays `wait` s swaying, leaves towards `exit` (0 down, 180 up) |
| `chase` | `turn dur dir` | follows the pilot for 2×`dur` s, then flies on |
| `orbit` | `cx cy r side dur` | circles a point for `dur` s, then down |
| `rise` | `amp freq` | from below the bottom upwards (use rarely, warn the player) |
| `drift` | `dir` (sideways drift) | slow, swaying (rocks, mines) |
| `boss` | `stop cx amp freq` | down to `stop`, then wanders across the top (faster when weak) |
| `spline` | `pts="x,y;x,y;..." dur` | through points in `dur` s (field coordinates) |
| `ground` | `dir speed` | stands on the ground; with dir/speed it drives |
| `still` | | does not move (parts) |
| `blink` | `stop wait hops` | down to `stop`, then every `wait` s a jump to another place in the upper field; after `hops` jumps it leaves upwards |
| `bounce` | `dir speed hops` | diagonally down, off the side walls `hops` times |
| `pendulum` | `cx cy r amp freq` | swings on an unseen line `r` long from a point (`cx` its own x, `cy` above the field) that sinks slowly |
| `flock` | | the followers of a `flock` leader (set by the game) |
| `road` | `speed dir` | (ground) keeps to the road of the built-up ground, round its bends |
| `plunge` | `stop wait speed` | down to `stop`, marks where the pilot is, trembles `wait` s and plunges there; give it a `blast` |
| `shy` | `stop wait speed` | at `stop` it slips out from under the pilot's guns, in a corner it dashes to the other side; after `wait` s it leaves upwards |
| `flow` | `speed` | a shoal: down together, apart where shots come up, together again |
| `steal` | `speed dur` | (with the trait) after the nearest pickup, away upwards when it has it or after `dur` s |
| `latch` | `turn dur speed` | (with the trait) after the pilot, on past them after `dur` s |

## Missions (`data/levels/<episode>/*.txt`)

```
level e1_01
  title "Glutpforte"
  episode 1
  theme lava                  # data/themes.txt
  music e1_a                  # assets/music/e1_a.ogg (missing files are silent)
  scroll 60                   # the ground's speed
  length 200                  # seconds (the mission ends after the last event and an empty field)
  next e1_02 e1_03            # the missions that may follow in the campaign (a choice when several)
  secret e1_s1 key=e1_key     # a secret mission, open when the key was picked up here
  issecret 1                  # this one is secret (map ring)
  arcade 1                    # it belongs to the arcade run (order in data/episodes/eN.txt)
  map 0.2 0.8                 # where it lies on the episode map (0..1, y down)
  fleet battle 0.7 fleet raiders   # these capital ships below it instead of the theme's ("fleet none": none)
  landmark lm_stadium      # this landmark at its middle instead of one of the theme's ("none": none)
  mood dusk                   # this change of light instead of one of the theme's ("none": none)
  briefing e1_01_brief        # story entry shown before
  debrief e1_01_after         # ... and after (optional)

  at 3   text e1_01_r1                                    # a radio line (story entry of type radio)
  at 4   wave e1_dart n=5 form=line x=360 spacing=70 path=dive
  at 9   wave e1_dart n=6 form=column x=120 gap=0.35 path=swoop side=1 cx=360 cy=300 dur=4 mirror=1
  at 20  ground e1_turret x=180
  at 20  ground e1_turret x=540
  at 30  pickup cube x=300 item=e1_c01                    # a log crystal (story entry of type cube)
  at 40  wave e1_drone n=8 form=random range=500 gap=0.4 diff=3     # only from difficulty 3 (Schwer) on
  at 50  wave e1_dart n=4 form=v x=360 repeat=3 every=6   # three times, 6 s apart
  at 170 warn
  at 173 boss e1_boss_warden
  at 175 end                                              # the end follows ~3 s after (boss dead first)
```

Events: `wave <enemy>` / `ground <enemy>` / `obstacle <enemy>` (all take the wave values below), `boss <enemy>
[x= y= hp= path values]` (`hp`: a multiplier for the boss and its parts), `pickup <credits|power|shield|armor|weapon|rear|side|life|special|cube|key|plan> x= [y=]
[value=] [item=]`, `text <story>`, `scroll <speed>`, `music <name>`, `warn` (siren + WARNUNG), `clear` (removes
enemy bullets), `end [seconds]`.

Events after a `boss` wait until it is destroyed (the timeline stands); give them `hold=0` to let them run on
the clock during the fight (radio lines, help pickups): `at 150 text e1_01_r5 hold=0`.

`theme <name>` changes the ground behind a flash of light (out of the clouds into orbit, into a cave).

**Grounds that change under way.** A mission may fly over several grounds without a flash: the next one comes in from
the top behind a border, its houses with it, and light, fog, clouds, water and foreground fade over a few seconds.

```
  theme ash_dunes                      # where it begins
  journey ash_pass at=0.33             # the border comes into view after a third of `length`
  journey sun_fields at=0.72 border=wall
```

`at` up to 1 is a share of the mission's length, above it seconds. The same as an event: `at 60 shift ash_pass
[border=...]`. Borders: `ragged` (noise, scree), `coast` (surf along a wavy line), `river`, `wall` (a built edge with
corners), `melt` (a fade, for space and open sea). Without `border` it is chosen: into or out of space and sea to sea
melt, sea to land a coast, a built ground (Town and Works below) a wall, else ragged. `ground` waves need a ground, so
none should fall into a stretch of space. The survival flight and the boss rush use the missions' grounds and journeys.

Fire lines may wait for the parts: `parts=0` fires only when all parts are destroyed, `parts=1` only while one lives.

Every event line may have `diff=N` (from difficulty N on) or `diff=A-B`, `repeat=N every=S`.

Wave values: `n`, `form` (single column line v arc random sides grid), `x` `y` (start; y defaults -40),
`spacing` (line/v/arc/grid), `gap` (seconds between the ships of column/random/sides), `range` (random: width),
`cols` `dy` (grid), `mirror=1` (a mirrored copy: x → 720 - x, side flipped), `delay`, `hp` (multiplier),
`drop=<what> [item=] [value=]` (left by the wave's last ship when all of it is shot down; without it a wave of 5 or
more leaves 10 credits a ship, or `bonus=` credits), and any path value
(`path speed amp freq stop wait dir turn cx cy r side dur pts exit accel phase`).

Pacing guide: missions of 150–240 s; something on the field all the time; a breath every 30–40 s; a mid-boss or
a set piece at the middle of longer missions; a boss at the end of the episode's key missions. 2–4 log crystals
and ~6 credit pickups per mission; plans (`pickup plan item=<good>`) and keys hidden in harder spots (reward
killing a whole wave: `drop=plan item=...`).

## Themes (`data/themes.txt`)

```
theme lava
  sky #120604               # the colour behind everything
  fog #401008 0.0015        # colour and density with depth below the field
  sun -0.4 -0.8 -0.3        # light direction
  suncolor #ffd2a0 1.3      # colour, strength
  ambient #6a4a40 #201010   # from above, from below
  relief 80                 # height of the ground's relief
  scale 0.004               # how fine the relief is
  ridge 0.5                 # 0 soft hills .. 1 sharp ridges
  ground #2a1a14 #4a3020 #6a4a34 #9a8070   # low, mid, high, peak colours
  water -0.3 #ff5010 0.9    # a level (in relief units), its colour, its glow (lava 0.6–1, water 0)
  glow #ff6020 0.5          # glowing veins
  craters 0.2               # 0..1
  city 0.3                  # buildings 0..1
  trees 0.5 #2a6030         # forest density, colour
  plates 1                  # station plating
  props #707880             # colour of buildings and hardware
  clouds #ffffff 0.5        # cloud layers between ground and field
  fore girder 0.6 #4e5664   # a layer between the camera and the field (see below); several lines stack
  space 1                   # no ground: stars (with rocks 0..1 floating rocks, nebula #a #b)
  exposure 1  bloom 0.9
  groundlight 0.5           # how brightly the ground is lit (keep it darker than ships and bullets)
  structures every=80 group=3 fo_stack fo_silo fo_hall   # destructible structures: on average a group of 1 to
                            # `group` every 80 field units of ground, drawn from these names (enemies with
                            # scenery 1; afloat 1: only on water, the others on land). The first line are the houses
                            # of a block, the next what stands by them; a line with fire is batteries of their own
```

The ground has its own shader per style; these keys shape it (all optional):

| key | values |
|---|---|
| `style` | rock sand island ice jungle plating lattice corona city foundry hive (guessed from the other keys if missing) |
| `style` (built grounds) | hull (a ship's skin) decks (a diagonal frame, half of it open) court (rings of terraces) stacks (rows of files) vaults (round lids) mirrors (a field of cells) wrecks (hulls under ash) core (rings round hubs, every fourth a channel) weave (woven arcs of streets) slips (dry docks) scrap (heaps) crucible (round furnaces) — each with its own shape and surface (src/TerrainMade.cpp), without `plates`, `channels`, `city` |
| `settle` | `town` `colony` `fleet` `loose` `[#c]` — how the structures stand (src/Settle.cpp): streets, yards and depots along a road; rings; ships on courses and at jetties, houses ashore; one here, one there. Without it by the ground: hive colony, sea fleet, space and corona loose, else town. The colour is the roads' |
| `fluid` | water lava bio none — what fills below the `water` level (animated: waves, glints, foam; lava crust; glowing ooze) |
| `glow` | `#c amount [#c2]` — glowing lines (channels, circuits, filaments), a second colour optional |
| `nebula` | `#a #b [amount]` (space themes) · `stars n` (density) · `planet #c radius x y [rings]` (x, y 0..1 of the view) |
| `rivers` | `n [width] [canyon]` — rivers along the flight (dry canyons where there is no water) |
| `leads`, `dunes`, `mesas`, `channels`, `paint` | amounts of ice leads, dunes, flat-topped mesas, molten channels, painted deck rings |
| `waves`, `windows`, `lightning`, `detail` | water motion, lit windows in cities, lightning in storm clouds, small relief |
| `mist` | `#c amount [top]` — mist in the valleys |
| `walls` | `height [corridor]` — rock walls at both sides (caves, gorges) |
| `crystals` | `n [#c1] [#c2]` — glowing crystals and fungi |
| `fore` | `kind amount [#c] [height]` — the foreground: what passes between the camera and the field, over the ships and under every bullet. Kinds: cloud smoke mist girder rock dust rain snow. `height` above the field (100–1300; by kind 300 mist … 900 rock) sets its pace: CamHeight / (CamHeight − height) of the field's, so 760 passes 1.9 times as fast as the field and 2.2 times as fast as the ground. Pieces thin out over the pilots' ships; Options > Foreground makes it weaker or turns it off |
| `fleet` | `kind amount side [other]` — the capital ships that cruise between the ground and the field; several lines take turns. See "Capital ships" |
| `landmark` | `name ...` — the great sights this ground can have, one a mission. See "Landmarks" |
| `mood` | `name ...` — how light and weather may change during a mission. See "Moods" |

More surfaces (`style`), each with its own shape, texture and small things standing on it. `form a b c d` (0..1 each)
shapes it as the table says, `turn n` lays the pattern n degrees askew, `size n` makes it larger or smaller. The colours
come from `ground`, `glow` (both colours), `trees 0 #c` (what grows there) and `water` (pools and seas; surfaces marked *
are seas and need `water 0 #c 0` with `fluid water`). The older keys `plates city channels rivers walls crystals trees
mist` work here too: set them to 0 where the theme inherits them and they would be in the way. Houses by streets
(`settle town`) cover close-built surfaces: those want `settle loose`.

| wild (src/TerrainWild.cpp) | what it is; `form` |
|---|---|
| `regolith` | craters of every size, wheel tracks; craters, bright rays, tracks |
| `canyon` | a plateau cut by branching gorges, layered walls; width, steps |
| `quarry` | terraced pits as wide as the view; step width (`water -1.12 #c`: the lake in the pit) |
| `packice` | plates, ridges, light in the cracks; plate size, open cracks, light |
| `needles` | fields of blades of ice or crystal; density, height |
| `tundra` | polygons drawn by the frost, ponds; size, ponds |
| `mudflat` | creeks branching through mud; how wet, how many creeks |
| `reef` * | atolls and coral gardens; rings, coral, islands |
| `columns` | six-sided pillars in steps, water or lava between; height, how broken |
| `shards` | splinters of black glass over each other; length, light inside |
| `bones` | skeletons as long as a street; how many, how old |
| `geodes` | bubbles in the crust, broken open; how many, light |
| `clouds` | a gas giant's decks: bands and cyclones; bands, cyclones, depth |
| `sunface` | granules, spots, loops of plasma; spots, loops |
| `springs` | hot pools ringed in colours, sinter terraces; how many, how colourful |
| `glass` | sand melted to mirrors, scars, beds of crystals; glass, scars, beds |
| `floes` * | floes and bergs in black water; how closed, size |
| `swell` * | the open sea in a gale; height, foam |
| `slag` | plates of cooled glass, heat in the gaps; plate size, sheen, heat |
| `ruins` | dunes over a dead town; how bare |

| grown (src/TerrainGrown.cpp) | what it is; `form` |
|---|---|
| `tangle` | roots or cables in four sheets; 0 bark .. 1 cable, thorns, light, how close |
| `folds` | a growth like a brain; how fine, how wet, light |
| `comb` | sheets of cells, capped, empty, with brood; how full, how torn, light |
| `caps` | mushrooms over mushrooms; how close, spots, light |
| `lilies` * | water lilies as wide as a yard; how close, flowers, lights |
| `garden` | hedges in a labyrinth, beds, pools; hedge height, flowers |
| `paddies` | steps of water along the slopes; how fine, how green |
| `kelp` * | farms of lines in deep water; density, growth |
| `saltpan` | basins in many tints, heaps of salt; how small, how colourful |
| `mould` | threads spreading in rings; density, light |

| town (src/TerrainTown.cpp) | what it is; `form` |
|---|---|
| `oldtown` | blocks of every shape, pitched roofs, courts; block size, light in the lanes |
| `towers` | wide streets, high houses, squares; height, traffic, green |
| `quarters` | offices and barracks round courts; how full, lights, pools |
| `bazaar` | awnings in rows, saw-tooth halls; halls, colour, light |
| `pontoon` * | a town afloat; how many, how built up, light |
| `drowned` * | a city of stone under clear water; depth, weed |
| `motorway` | a trunk road with knots of ramps, suburbs; traffic, suburbs |
| `airfield` | runway, taxiways, aprons; how busy, lights, how worn |

| works (src/TerrainWorks.cpp) | what it is; `form` |
|---|---|
| `port` * | piers, boxes, cranes, ships; how full, colour, light |
| `railyard` | tracks, switches, trains; how full, rust, signals |
| `solar` | tables of panels, rings of mirrors about a tower; rings, how clean, light |
| `pipes` | bundles over and under each other; density, colour, leaks of light |
| `hydro` | glasshouses under lamps; how many lit, growth, width |
| `circuit` | a board: traces, chips, pulses; chips, how fine, light |
| `basins` | settling tanks with turning arms; round ones, foulness, light |
| `tankfarm` | drums in walled squares; size, spills, light |
| `gorge` | walls in steps on both sides, a floor between; 0 mine .. 1 crystal, how narrow, light |
| `arcs` | the bands of a ring wider than a world, dark between; gaps, struts, light |
| `scales` | a skin of leaves, opening in waves; size, sheen, light |
| `pods` | sleepers' halls: pods on racks; how many sleep, frost, light |

Scenes of deep space: `scene NAME` in a theme with `space 1`, shaped by `form`, coloured by `nebula`, `glow` (both
colours) and `planet #c 0 0 0 0` (the world's colour in `limb`; radius 0 leaves out the usual planet). Without `scene`
the sky is the old one (src/TerrainSky.cpp).

| `scene` | what it is; `form` |
|---|---|
| `cluster` | star clouds with dust and globular clusters; density, clusters |
| `pillars` | pillars of dust before a glowing haze; how many, bright rims |
| `rings` | a ring from close above; share of the view, brightness |
| `binary` | two suns, matter falling from one to the other; where, brightness |
| `graves` | dead hulks at three depths; how many, size |
| `comet` | a tail across the way; breadth, brightness |
| `bergs` | ice or crystal, near and far; how many, how clear |
| `vortex` | light running down into a dark star; to the side, brightness, arms |
| `limb` | a world's edge below; side 0/1, kind (0 sea with `glow`'s second colour as land, 0.33 rock, 0.66 night, 1 gas), how much of it |
| `web` | crystal threads from knot to knot; density, light, thickness |
| `thunder` | billows lit by lightning from inside; how thick, how often |
| `galaxy` | a galaxy seen aslant; where, size, brightness |
| `wind` | the sun's breath with petals riding on it; strength, petals |

Theme blocks may stand in any file under data/ (`data/themes_more.txt` holds the missions' own grounds). `like NAME`
takes over every line of the theme it names, houses, foreground and all; a key named in the block replaces all lines of
that key. A chain of `like` is allowed; waves for the survival flight are matched by the theme at its root.

```
theme ash_pass
  like desert                 # its houses, its foreground
  style canyon                # a surface of its own
  form 0.6 0.5                # what the surface makes of it: see the table
  ground #3a221a #6a3e2c #94603e #c09064
```

Themes: space asteroid nebula gallery station range lava desert foundry ocean storm ice city jungle hive corona lattice
river cave (and episode 5's own `e5_corona` in data/levels/e5/e5_themes.txt).

## Capital ships (`data/capitals.txt`, `data/models/capital.txt`)

Great ships between the ground and the field, only to be seen (`src/Fleet.*`): the World knows nothing of them, nothing
hits them. They are drawn dim, greyed and hazed, before everything that flies; over an enemy on the ground their hull is
only a veil. The mission's seed plans all of its passages, so a mission always looks the same.

```
capital cap_cruiser            # the name of its model, too
  side fleet                 # whose it is: the "fleet" lines name the sides
  role war escort            # war (leads), escort, cargo, tow (pulls a load), load; several allowed
  speed 22                   # over the ground (world units a second)
  weight 0.6                 # how often it is taken among its like (default 1)
  guns #a8ccff               # the colour of its shots
  cable #ffcf70              # a tow's line to its load
  turrets 0,-122,30 0,120,34 # its muzzles in the model: x,z,y
```

`fleet KIND AMOUNT SIDE [OTHER]` in a theme or a mission: `patrol` (a warship and its escorts), `convoy` (cargo ships in a
column; escorts of OTHER, else of SIDE), `tow` (a tow and its load on two lines), `battle` (SIDE against OTHER in two
lines, shots, fires, now and then a ship that breaks in two and sinks), `none`. AMOUNT (0..1) is how many ships come and
how short the quiet between two passages is (about 50 s down to 16 s). Nothing flies over the landmark while it passes.
In `space` they lie deeper, at many depths. The sides here: fleet (the Directorate), trade, raiders, swarm.

## Landmarks (`data/enemies/landmarks.txt`, `data/models/landmarks.txt`)

One great sight at about the middle of every mission over a ground: the theme's `landmark` line names those that fit,
the mission's seed takes one. The World looks for a place near the middle (dry and level, or water for one `afloat`),
levels the ground there and keeps it free of woods and houses (`src/TerrainSite.cpp`), and gives it a block of its own
with a road to it (`World::standSight`). An entry is an enemy like a ruin, with

- `site pad` (a paved yard), `round` (a round place), `ring` (a road all round it) or `bare` (turned any way),
- `radius` as large as the model (105–175; about 90–150 on the field), `afloat 1` for the sea, `aimhead 1` to let its
  `head` parts follow the pilot, `group=spin` parts that turn,
- `act` lines, what it does (`src/Sights.*`; places in the model's units, `every` in seconds, `rate` a second):

| act | values |
|---|---|
| `steam` | `x y z size every rise pulse color alpha` — steam or smoke; `pulse=5` in bursts of 5 s |
| `fire` | `x y z size every hue alpha` — it burns |
| `beacon` | `x y z size rate color alpha phase` — a flashing lamp; a `rate` below 0 breathes |
| `beam` | `x y z len arms rate size color` — a beam that goes round |
| `ring` | `x y z from len rate color` — rings that run outwards (`from` larger than `len`: inwards) |
| `run` | `x y z len n rate` (round a circle) or `x y z x2 y2 z2 n rate` (along a line) — chasing lamps |
| `spark` | `x y z size rate color` — welding |
| `arc` | `x y z x2 y2 z2 rate share color` — a discharge between two points |
| `scorch` | `len alpha` — the ground burned that far around |
| `launch` | `model x y z high at scale` — a rocket (`model`, nose forwards, `high` half its length) that leaves when the landmark has come `at` (0..1) of the field down |

## Moods (`data/moods.txt`)

Over a mission light and weather change: a theme's `mood` line names what fits, the mission's seed takes one or, in a
third of the missions, none. Every value says what becomes of the theme's own (`src/Mood.*`); the shadows follow the sun.
What flies keeps nine tenths of the theme's light in the mood's colours, no mood lights the ground up, and a dark world
is darkened less: bullets and ships stand out in the darkest moment as they did before.

```
mood dusk
  curve 0.1:0 0.72:1         # progress of the mission : how much of the mood (0..1), eased between the points
  sun 0.86 -0.46 0.12        # where the light comes from in the end
  suncolor #ff6a30 0.7 0.5   # colour, its share, times the theme's strength
  ambient #6a5a9c #1c1630 0.6 0.72   # from above, from below, their share, times
  sky #1a1024 0.6            # colour, share
  fog #4a2c44 0.5 1.2        # colour ("-": the theme's), share, times the density
  clouds 0.12 #ff9a70 0.5    # more of them, their colour and its share
  mist 0.1 #a06a70 0.5       # the same for the mist in the valleys
  windows 0.7                # more lit windows
  groundlight 0.86  exposure 1  bloom 1  waves 2      # times the theme's
  lightning 0.75             # at least this much
  stars 1.7  nebula 0.65 #c 0.5  planet #c 0.8        # in space: times; times, colour, share; colour, share
  aurora 0.9 #58ffa8 #6a7cff # northern lights: strength, two colours
  fore rain 0.75 #a8bcd8 600 # a layer of the foreground that comes with it (as a theme's "fore")
```

The moods here: dusk dawn night storm squall haze sandstorm ashfall blizzard aurora eclipse veil flare spores.

The models of capital ships and landmarks are written by part one's `tools/gen_sights.py PART DATADIR` (the designs in
`tools/sights/`); which of them a ground sees stands in the themes, by hand in the base themes, and for the others and those that
gained one in tools/arch/places.py (`SIGHTS`). A mission needs up to three that differ, so a line should name two or three.

## Workshop goods (`data/items/*.txt`)

```
front pulse
  title "Pulslanze"
  desc "..."
  price 600                 # upgrades cost more each level (Data.cpp upgradePrice)
  tier 1                    # the episode whose workshop offers it first
  hidden 1                  # only after its plan was picked up
  rate 6..9                 # volleys a second, from level 1 to 11
  energy 4..9               # generator energy a volley
  sound pulse               # pulse laser missile plasma flame beam spread rail chain
  shot row lv=1-11 n=1..3 dx=10 speed=900 dmg=5..9 size=4 color=#7cf sprite=pulse
  shot fan lv=6-11 n=2..4 spread=20..40 dmg=3..5 every=2
```

Each `shot` line fires at levels `lv=a-b`; numbers may be ranges over that span. Kinds: `row` (n parallel,
`dx` apart), `fan` (n over `spread` degrees), `side` (n pairs at ±`angle`), `back`, `homing` (`home` turn rate),
`wave` (`amp freq`), `burst` (random within `spread`), `flame`, `bomb` (`radius` blast), `bounce` (`bounce`
walls), `orbit` (circles the ship: `range spin life`), `beam` (a column: `width`, all in it take `dmg` each volley;
`pierce=1` goes through everything), `chain` (lightning: `range chain`). Common: `angle` (0 = straight ahead),
`speed dmg size life pierce accel drag x y every split length color sprite`, `jitter` (degrees of random scatter),
`slow` (slows to a stop: flames), `phase` (degrees: where a weaving shot starts its swing; a negative `amp` swings the
other way), `split` (bursts into n weaker splinters on impact or at the end of its life), `angle` (also for homing
fans). Beams fire as often as `rate` says (60 for a steady beam) and burn where their shot line's `x`/`y` puts them
(sidekicks' beams from the sidekick). Sprites: pulse bolt laser plasma rocket flame spark star ripple bomb rail petal
needle_p orbit.

Rear guns: `rear <name>` with `mode1 "Name"` and `mode2 "Name"`; shot lines take `mode=1` or `mode=2`.

Sidekicks: `sidekick <name>` with `model`, `place` (fixed orbit trail front), `aim` (forward nearest), `rate`,
`ammo` + `reload` (a shot comes back every reload s), `charge` (s until it fires once), `shot ...` lines (level 1).

Hulls: `ship <name>` with `model armor speed accel radius gen` (gen: generator bonus 0.1 = +10 %).
Generators: `power` (energy/s) `capacity`. Shields: `max regen cost delay`. Specials: `kind` (nova barrier drones
timeslow repair magnet lance shield missiles mines) `charges` and values (`radius power time color count`): shield
fills shield and generator at once (`time` without harm), missiles fires `count` homing missiles of `power`, mines
lays a ring of `count` mines (`power`, `radius`, `time` until they burst).

## Episodes (`data/episodes/eN.txt`), arcade pilots (`data/arcade.txt`), difficulties (`data/difficulty.txt`)

```
episode 1
  title "Glutgürtel"
  subtitle "..."
  first e1_01
  intro e1_intro            # story entries
  ending e1_ending
  credits 3000              # start money when begun fresh
  ship lancer
  front pulse 1
  rear tailgun 1            # or leave out
  side pip -                # left right ("-" none)
  gen cell
  shield veil
  special nova
  arcade e1_01 e1_03 e1_05 e1_07 e1_09 e1_10
  swarm every=3.6 group=6 e1_sdart e1_sring e1_sneedle e1_smoth   # squads of 3..group swarm fliers about every 3.6 s
                            # (0.6-1.4 of it) while no boss holds the field, in the campaign and arcade (tools/gen_fliers.py)
```

The missions' waves, ground targets, obstacles, bosses, grounds and music also make the survival flight and the
stretches of the expedition (`src/Survival.cpp`): what a mission `eN_NN` flies turns up there, by its place in the
campaign. Neither has a data file of its own; the expedition's refits are code (docs/DESIGN.md, "Expedition").

## Stories (`data/story/de/*.txt`)

```
cube e1_c01
  title "Wartungsprotokoll 7"
  from "Gießerei Ascalon"
> First paragraph ...
>
> Second paragraph (an empty ">" line separates paragraphs).

radio e1_01_r1
  from "ORRIN"
> One or two short sentences (they show for 6 s at the bottom of the field).

briefing e1_01_brief
  title "Glutpforte"
  from "Bastian Quill"
> ...
```

Types: `cube` (log crystals: lore, 80–200 words), `briefing`, `debrief`, `radio` (≤ 25 words), `intro`, `ending`, `bio`.
A wave line may give its ships another facing: `face=down` etc.
