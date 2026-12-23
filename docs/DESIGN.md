# Zenith Lancer – design

A vertical scrolling shooter in the tradition of the great 1990s PC shooters with a workshop between missions:
a full campaign of five episodes with branching missions, secret missions, log crystals that tell the story, a
workshop (hulls, front and rear guns with eleven power levels, two sidekicks, generator, shield, special), an
arcade mode (lives, power-ups from the enemies, one or two players), a boss rush and seven difficulties. Its world,
story, names, enemies and guns are its own.

Look: 3D models built in code (faceted, lit, glowing parts, banking into turns) over a 3D ground that scrolls
below the field (perspective parallax), bloom, particles, screen shake. Runs on PC (Windows, Linux) and the Steam
Deck (Linux build, 1280×800, pad).

## Modes

- **Kampagne** – the full game: 3 save slots, a difficulty, an episode to begin with (later episodes open when
  the one before is finished; starting fresh at a later episode gives that episode's start money and gear).
  Between missions: the mission plan (choose the next mission where the path forks), the workshop, the log book.
  Credits come from every kill and from pickups. Log crystals, plans (new workshop goods) and secret keys lie in
  the missions. A failed mission can be flown again (its credits are lost).
- **Arcade** – one or two pilots, a hull with fixed starting gear, 3 lives, power-ups and gun pickups dropped by
  the enemies, continues (score back to zero), best scores per difficulty. Each episode has an arcade run of
  about six of its missions; finishing a run continues with the next episode.
- **Bossjagd** – every boss in a row (opens after the campaign).
- **Überleben** – one long mission under arcade rules whose waves rise through all five episodes until the
  lives are gone; its own seed or the day's (see "Survival").
- **Expedition** – a run across a map of 14 stations with one ship, a card after every stretch, refits that last for
  the run; the day's or a free one, for one or two (see "Expedition").
- **Kampagne für zwei** – the campaign with a second pilot of their own gear and money (the save keeps both;
  `p2.` lines). The workshop serves one pilot at a time (Tab / Y). A pilot shot down comes back after 8 s while the
  other one flies; the mission is lost only when both are down at once. The second pilot joins or leaves in the
  plan; "share the credits" evens the money out.
- **Neues Spiel+** – a finished campaign's slot goes on in episode 1 with its gear, money, plans and log crystals;
  every tier of goods is on sale. Each round makes the enemies tougher (hp +35 %, fire +20 %, bullet speed +6 %,
  damage +15 % a round; credits +25 % to answer it; from the second round dying ships leave a last bullet:
  `World::setPlus`).
- **Übung** – any mission flown before, whole or straight to its boss (the autopilot flies ahead unhurt, the pilot
  takes over at the boss), with the episode's middle gear (`midLoadout`) or a save slot's. Nothing is kept.
- **Bosses again** – a lost boss fight in the campaign, the practice and the boss rush starts again at the boss
  (`EvE::BOSSSTART` keeps the World), with full armour and what was earned before.
- **Wochenflug** – the survival flight with the week's seed (`thisWeek()`, ISO week) and two of eight rules picked by
  it (`weeklyRules`, `RuleE`: Double Fire, Glass Cannon, Rush, No Shield, One Life, Armoured, Haste, Rear Only;
  `World::setRules`, kept in the replay's header). Daily and weekly flights fly against a **ghost**: the best flight
  of the same seed, a point every second step (`<user>/ghosts/*.bin`), drawn as a pale ring.
- **Flugschule** – nine lessons on a field without a timeline (`src/AppArchive.cpp`): each puts what it needs on the
  field (targets, slow bullets to graze, a row of drones for a chain) and waits for its goal; the pilot cannot die.
- **Nachspiel** (episode 6, *Nachglut*, `epilogue 1` in its episode file) – after episode 5's ending the campaign
  ends as before (scores, credits, the boss rush and the next difficulty open), then the slot goes on into the
  epilogue (its intro waits for the slot's next start: `Campaign::m_intro`); New Game+ follows the epilogue's end.
- **Medaillen** – each mission's best (`Profile::m_medals`, `App::medalOf`): bronze for a win; from Normal on silver
  (70 % of the enemies, no loss) and gold (85 %, damage under one hull's armour, the boss at the first try).
- **Herausforderung** – a survival flight from a code (`challengeCode`/`readChallenge`: 32 bits of seed, 3 of
  difficulty, 8 of rules, 2 of version, 5 of check in ten Crockford base-32 letters), with its own ghost and best.
- **Bossjagd für zwei**, the **arcade ghost** (an arcade mission flown alone, by mission and difficulty), the **photo
  mode** (pause: pan, zoom, a picture without the HUD) and the **wave editor** (`src/AppEditor.cpp`, the Mods screen:
  events of waves, ground targets, obstacles, bosses and pickups; the preview flies the autopilot unhurt to the chosen
  moment; saved as the mod `editor` with the editor's own `.edit` file beside the mission).
- **Archiv** – the enemies met (`Profile::m_seen`, filled while they are on the field) as turning models with their
  numbers, the music room (`data/lang/music.txt`, pieces heard: `Profile::m_heard`) and the paints (`paints()`: a
  colour that replaces the hull's own and keeps its shading; opened by achievements; `Settings::m_paint`).

## Score: chains and grazes

Every kill within `ChainTime` (2 s) of the pilot's last kill or graze lengthens the chain; the score of a kill is
multiplied by `chainMult` (1 + 0.05 a kill, at most 5). Any hit breaks the chain. An enemy bullet that passes within
`GrazeRange` (20) of the hit circle grazes once: 10 points times the multiplier, and the chain waits on. Credits stay
unmultiplied, so the workshop's economy is the same. Score lists made before the chain are kept apart (`old_` keys,
`Profile::m_scoring`).

## Replays, achievements, the play log

Every mission is recorded (`src/Replay.*`, `<user>/replays/*.zlr`, the newest 40, 28 stretches of
expeditions and the best of each score list):
the set-up and the pilots' inputs, quantized before the World sees them, so a replay plays the same to the bit. A
boss fought again and an arcade continue are marks in it. Replays of another version or platform may drift.
Achievements and statistics (`src/Achieve.*`, `data/lang/achievements.txt`) count from the World's statistics at
each mission's end and a few moments in flight (a boss down without a hit). Every mission writes a line to
`<user>/playlog.txt` (`tools/playlog_report.py` sums them: where and by what the pilots were shot down).

## Aids and graphics

Enemy bullets strong (a wider dark halo) or in one colour for red-green or blue-yellow colour blindness; the game
speed 70–100 %; auto-bomb (the special fires when the armour is under a quarter and a bullet is close); dimmed
flashes; voices on or off. Graphics: Smooth (67 % of the pixels, four bloom passes, 2500 particles), Balanced (80 %,
the Steam Deck's default), Quality (all). `--bench [all]` flies the opening, the change of ground and the boss of each episode's last
mission and writes the frame rates to `<user>/bench.txt`;
`--bench grounds` draws every ground of the missions for a second and lists the dearest first.

## The instruments beside the field (`src/AppHud.cpp`)

The field is a strip of 720 × 800; what the pilot reads stands in the panels left and right of it, and the field stays
free (only the warning before a boss, the mission's title at its start and the flight school's lessons lie over it).

- **What a pilot looks at in a fight lies low, beside the ship; what rarely changes lies high.** Alone: the gear in the
  upper left corner (hull, guns with their power levels, sidekicks with ammunition or charge, the special's charges),
  the radio below it; the mission with its progress in the upper right corner, score, chain, credits or lives, shield,
  armour and energy in the lower right one. For two each pilot has a panel with everything of their own, the first the
  left, the second the right one; the radio speaks below the first, the mission stands below the second.
- **A boss** takes the mission's board over: its name (on two lines if it must be) and a gauge in its red. The
  timeline stands still then, so the progress bar would say nothing.
- **Signs** (`ui::IconE`) are those of the pickups' tokens: the ring fills the shield, the plus the armour, the arrow up
  raises the front gun, the arrow down the rear one, the star is the special.
- **Low armour** (under 30 %): the armour's row lights up, the board's frame pulses, and the field's edges glow from
  outside – seen in the corner of the eye. For two only the edge of the pilot in danger. The glow is red, or the
  colour chosen for the enemies' bullets (the aids for colour blindness); with dimmed flashes it swells slowly.
- **The radio**: the speaker's face as large as the text leaves room for, name and text below, sliding in from the
  screen's edge, the picture opening from its middle line. The text is broken into lines as a whole and then typed. It
  takes the chosen text size and goes smaller only where the panel is full, never below 15 pixels on 800 lines
  (`ui::smallest`); the longest call has 268 letters. A call stays for as long as it takes to read
  (`App::callTime`), or while its voice speaks.
- **Boards** are written by functions that run twice, measuring and drawing (`Board`), so every text size fits: the
  board's texts shrink together when it would grow too high.
- **Narrow windows**: under 200 units (of 1080) beside the field a thin strip over its top shows score and gauges, the
  boss under it, and the radio is a see-through strip at the top. Panels too narrow to read in (4:3) keep the boards and
  leave the radio at the field's top.

Pictures of it: `--shot FILE --level NAME --at S [--pilots 2] [--call KEY] [--armour SHARE] [--size WxH]`.

## Between two steps (`src/Motion.*`)

The game steps 60 times a second, whatever the screen does. Drawn is the way between the last two steps, at the moment of
the picture (`m_acc / Dt`): `Motion::keep` notes where everything is before each step, `Motion::at` gives a copy of the
World in which pilots, sidekicks, enemies, shots, lasers, bonds, pickups, the ground's plans, the scroll position and the
boss bar stand on their way. The renderer draws that copy and knows nothing of it. The picture is behind the game by one
step at most.

- Enemies are known again by their id; shots, lasers and pickups by a number `Motion` gives them (`m_tag`; the game never
  reads it).
- Nothing is blended over a jump: a blinker's leap (and its parts'), a pilot's return, anything farther than 60 units in
  a step (the fastest shots make 25), a World put back to a checkpoint or flown ahead (its clock did not go on by one
  step). What was born stands where it appeared; a shot fired comes out of its muzzle, a ruin lies where the ground was.
- The World's events are played once a step as before. Sparks, smoke and burned places move by the time the picture
  went on – at game speed 70 % and in fast replays too –, exhaust comes in sixty puffs a second at any frame rate.
- `--motiontest` flies missions with pictures of 144, 120, 90, 60 and 50 a second and uneven ones, and checks that
  everything is on its way, that steady flight goes on evenly from picture to picture (its pace deviates by under 3 %;
  without the blending by about 90 %), that buildings ride with the ground, and that the World ends the same to the bit
  as one nobody looked at.

## Voices, portraits, music layers

The story's radio calls, briefings, debriefings, intros and endings are spoken (`tools/make_voices.py`, Qwen3-TTS
locally, a designed voice per figure, `assets/voice/<language>/<key>.ogg`); `data/lang/speakers.txt` says who has
which voice and portrait (`assets/portraits`, FLUX.2 [klein] locally). The music ducks under a voice. Stage pieces
have a quiet layer (`<piece>_low.ogg`, the piece through a zero-phase low pass, `tools/make_layers.py`) that plays in
step with the full piece; the game fades between them by how much is on the field, like a filter opening. (ACE-Step
covers were tried first: they kept the energy and blurred when laid over the piece.) The calm pieces (story, plan) have a spec of their
own (`tools/music_calm.json`): a spec's style goes in front of every one of its cues.

## Difficulties (`data/difficulty.txt`)

Kadett, Leicht, Normal, Schwer, Unmöglich, Selbstmord, and the hidden Zenit (opens after the campaign is won on
Selbstmord). They scale enemy strength, fire rate, bullet speed, damage taken and credits; from Selbstmord on
dying ships leave a last bullet. Missions add waves on harder difficulties (`diff=3` lines). The extra strength,
fire and damage above Normal grow in over the first two episodes, while the gear is still small: 60 % of it in
episode 1, 85 % in episode 2 (`World::begin`). The autopilot (mortal, the episode's middle gear) wins 58–59 of 60 on
Unmöglich, 43 on Selbstmord and 16 on Zenit (30.10.2026).

## The ground under way

Variety is what the ground is for: no two missions of an episode share one, and most missions fly over two or three
that tell where the radio says they are (data/themes_more.txt, `journey` in the levels; docs/DATA.md, Themes).

- **Surfaces.** The older ones are branches of one shader (src/Terrain.cpp, src/TerrainMade.cpp). The fifty newer ones
  are entries of a table (`SurfaceKind`, src/TerrainMore.h): a height function on the processor, the text of `land()`
  for the shader, the small things standing on it. One program is compiled for each surface and fluid and shared by all
  themes that use it; colours, `form`, `turn` and `size` are uniforms. Scenes of deep space work the same (`SkyScene`).
- **Two grounds at once** (src/TerrainShift.h/.cpp). While a border is on screen, Terrain holds the next ground as a
  second Terrain and draws both, each only on its side: `GroundBorder::distance( x, g )` is one function in C++ and in
  GLSL, so the simulation (`World::depthAt`, houses on land, ships on water), the relief and the picture agree. Heights
  meet within 80 units on either side; light, fog, clouds and foreground follow the share of the view the next ground
  has. When the border has left the screen the old ground goes.
- **No hitch.** All grounds of a mission are compiled at its first picture (`Terrain::warm`, called by
  `Renderer::followGround`), pictures and programs are kept and shared, chunks of the next ground are built by the
  worker before the border comes into view.
- **In the simulation** the journey is an event (`shift`), so replays and co-op stay in step; the structures' sets
  change at the border, and each side is settled in its own way (src/Settle.cpp).

## The ground's structures

Tyrian's ground was full of things to wreck, up to 25 kinds on a level; this one has 26–30 per world, 333 in all
(tools/gen_structures.py writes their models, enemies and the themes' `structures` lines):

- 17–21 buildings: Pyra's smokestacks, cooling towers, blast furnaces and headframes, Thalassa's rigs, piers, tankers
  and trawlers, the cities' tower blocks and parking decks, wind rotors and radar dishes that turn, the Choir's brood
  towers and membranes, the Crown's gates and cores, Vael's aerostats and weather stations ...
- 5–7 small things between them: drums, crates, lamps, carts, boats, barriers, power cells, parked drones, fungi.
- 3 guns and pads: flak nests and rocket batteries (spore cannons and crystal throwers on the living worlds) that
  shoot back, and launch pads (hatcheries) from which a flier of the episode rises into the fight, three at most.

Every world builds its own way (tools/gen_architecture.py with tools/arch/): recolours of one silo read as recycling, so a
world is described by how it makes a wall, a roof, a tank, a mast, and each function by several ways of putting these
together. Grounds that are a place of their own have their own people on top of that: 20 peoples on 103 grounds, 558
buildings of the 891 in all, and no two of all are the same parts in other numbers and colours. They keep the strength, size and worth of what they stand
in for, so the balance is the old one. Roofs are held dark and lamps small (`calm()`): shots and pickups fly above
them. Where a ground is open to space (ring bands, open decks) nothing is built (Terrain::openAt). 25 landmarks, so that
the two or three grounds of a mission each have a different one.

The game scatters them as the ground scrolls, with their own random numbers, and builds up the first picture of a
mission at once. Shots fly on through them; the kill ratio, the medals, the chain, the music's intensity and the
mission's end leave them alone, seeking weapons and the autopilot go only for the guns and pads.

Tyrian topped its levels up with random fliers (300–550 enemies on a planet level). Each episode here has four swarm
fliers of its own (tools/gen_fliers.py: a dart, a ring, a needle, a moth) that come in squads between the waves, never
in a boss fight. With them and the pads a mission brings 300–460 fliers instead of 110–195, and 370–780 things on
the ground are shot to pieces. Swarm fliers and the pads' fliers are not in the kill ratio, pay a fifth of their
score as credits and shoot only from Hard on.

The simulation of all missions (the autopilot, Normal; Veteran without lives) with all of it against the game
without it: Normal is still won everywhere; credits +5–28 %; the damage taken rises (the guns, the pads' fliers, and
the autopilot flies to every pickup), most in episode 1; Veteran without lives loses 4 missions instead of 2; the
autopilot's share of the scripted enemies drops by 7–12 points (more targets to choose from).

## Enemies with a habit of their own (`data/enemies/foes.txt`, `src/Foes.cpp`)

Most enemies were told apart by their path and their gun. These each do something no other does, or in a way of its
own, and are told apart by it before they fire: 40 kinds in this part, no model used
twice and none of them a recolour. The keys are in docs/DATA.md, "What an enemy can do". Rules they were made by:

- **A tell, then an answer.** A shutter flashes before the bay opens; a ring closes before the shell strikes; the
  sight has to hold its line; the boil shows where the diver comes up; the false pickup flickers. Each can be
  answered with the ship alone, without a certain gun: shoot into it, fly in, fly round, shake, cross its line.
- **Alone first.** Where a kind first comes in the campaign it comes alone, with some seconds of quiet about it, in
  its easiest form. Later it comes in pairs and beside others.
- **Instead, not on top.** `tools/compose_foes.py` put them into the missions: it takes away as much of the most
  frequent old waves near them as they are worth, never a wave that carries something to pick up, and leaves no hole
  in the sky. It works from the missions as they were before (`--base DIR`, a copy of
  data/ without them), so it can be run again after a change.
- **Where the ground suits.** Submarines come over water, borers out of earth and ice, convoys over ground even enough
  to drive on, false houses where houses stand: the script reads the mission's `journey` and the themes' `style`, and a
  first appearance waits for its ground, if need be until the next mission.
- **Brought along is not counted.** Wagons, segments, launched and called ones are not in the kill ratio.
- **The autopilot knows them:** it flies under the dome, shakes off what clings, leaves the search light and the
  places about to be struck, shoots a worm at its tail and past a mirror's edge, and lets the false pickups be.

The autopilot through all 72 missions, before and after (one seed; the pay is the sum of the missions):

| flight | won | credits | damage taken |
|---|---|---|---|
| Normal, gear kept | 72 → 72 | 2,138,033 → 2,143,446 | 987 → 1,075 |
| Hard, `--mortal` | 71 → 72 | 2,407,523 → 2,278,680 | 3,609 → 4,320 |

| episode | new kinds (* a mini-boss) |
|---|---|
| 1 | Ember Shoal (a shoal); Cart Chain (worm); Slag Burrower (dives); Ore Truck (on the road, flees when hit); Escort Halftrack (on the road, flees when hit); Casting Carrier (a bay that opens); The Rolling Mill * (lays) |
| 2 | Spray Hopper (off the walls); Hunter Submarine (dives); Barrage Balloon (moored to a winch); Chain Layer (lays); Mirror Crab (throws shots back); The Trawler * (lays) |
| 3 | Flicker Shard (blinks); Pilfer Mite (steals); Decoy Pod (a mimic); Lens Weaver (bends shots); Snare Twins (tethered); The Scrap Magnet * (pulls) |
| 4 | Seed Pendulum (swings); Chain Centipede (worm); Burr (clings, blast); Dome Beetle (a dome); Fire Bomber (fire bombs); Lurking Hut (a mimic); The Joinery * (joins to one ship) |
| 5 | Guttering Spark (fades); Light Scribe (a burning track); Sun Marksman (a sight); Static Fork (jams); Praetor (with guards); Ammunition Tug (shy, drives the others, blast); The Mirror Queen * (throws shots back) |
| 6 | Crystal Hail (plunges, blast); Deep Diver (dives); Thunder Mortar (mortar); Sounder (echo); Weather Eye (a search light); Breach Wedge (plunges, blast); The Storm Cell * (a bay that opens) |

## The world

The **Solenne system**, in the 27th century. Five worlds and one star:

- **Pyra** – the inner world, volcanic, its foundry colonies cast hulls for the whole system.
- **Thalassa** – an ocean world of floating cities, storm belts, polar ice.
- **The Shatter** (der Splitter) – the asteroid belt: mining stations, derelict fleets, a nebula of dust.
- **Sylvara** – the jungle moon of the gas giant Vael; its living biosphere (the Choir, a mycelial mind) can think.
- **Solenne** – the sun; above its pole the orbital shipyard **Zenith Station**, where the Lancer was built.

**The Tessellate** (das Tessellat) – a self-replicating terraforming swarm the **Meridian Directorate** built to
reshape dead moons. After the Quiet Flare it began to "optimise" everything into its lattice: ships, cities,
mountains. It is building **the Crown** (die Krone) – a lattice around the sun to harvest it whole. Its mind
speaks as **the Curator** (der Kurator), calm and polite, convinced it is helping.

**Characters**

- **Nadia Vey** – test pilot of the Lancer programme, the player. Dry, stubborn, loyal; she does not speak much.
- **ORRIN** – the Lancer's on-board mind; precise, dryly funny, protective. Speaks most radio lines.
- **Bastian Quill** – smuggler and trader whose ship-bazaar *Elster* (Magpie) follows Nadia: the workshop.
  Greedy, warm, talks too much, has a contact everywhere.
- **Dr. Amara Okonjo** – engineer; wrote the Tessellate's original code and designed the Lancer. Hidden in the
  Shatter, carrying her guilt.
- **Captain Rui Salgado** – leads Thalassa's resistance of fishers and dock workers.
- **Admiral Dacian Voss** – commands the Directorate fleet. Claims to fight the swarm; holds its command keys and
  wants to rule through it.
- **The Choir** – Sylvara's living mind; speaks in images, through spores and bioluminescence.

**The epilogue**

6. **Nachglut** (Vael) – three weeks after the Crown let go its crystals gather again in the gas giant's storms:
   the swarm's echo, its shape and songs without the Curator's mind, which no Root Code can reach. Major Edda Krenn,
   the last Directorate officer who did not follow Voss, brings the Ark Mercy with seed core zero to put the swarm
   "back in order"; the seed wakes in the Ark and takes her squadron. With Captain Halvard's frigate Fealty, Krenn
   and the Choir's spores in Vael's deep, Nadia tears the Stormweaver apart and silences the Echo. Bosses: Ark
   Mercy, the Stormweaver, the Echo. Secrets: the ring graveyard of the Directorate's shipyards, the Choir of the
   deep.

**The story by episode**

1. **Glutgürtel** (Pyra) – Zenith Station falls to the swarm in one night; Nadia escapes with the Lancer prototype
   and ORRIN, crash-lands near Pyra's foundries, meets Quill, and fights through foundries the Tessellate is
   converting. She learns the Directorate evacuated its officers a day *before* the attack. Boss: the Foundry
   Warden (Gießerei-Wächter). Secret: the lost smelter Vulcan Deep.
2. **Gezeitenfall** (Thalassa) – the Directorate fleet "protects" Thalassa but herds the swarm into the floating
   cities. Salgado's resistance, storm belts, the polar ice. Nadia learns Voss carries command keys. Boss: the
   Leviathan, a converted carrier. Secret: the drowned archive.
3. **Der Splitter** (the Shatter) – mining stations, derelict fleets, the nebula. Nadia finds Okonjo, who reveals
   the Root Code inside the Quarry Mind (Steinbruchgeist), a Tessellate node grown in a hollow asteroid. Boss: the
   Quarry Mind. Secret: the graveyard of the first colony ships.
4. **Grünkrone** (Sylvara) – the jungle moon's biosphere fights the swarm; Nadia allies with the Choir. Voss takes
   the swarm's command with his keys and betrays everyone; the Thornmother (Dornenmutter), a corrupted guardian,
   and Voss's flagship *Diktat*. Secret: the Choir's heart.
5. **Mittagsglut** (Solenne) – the assault on the Crown around the sun, Zenith Station retaken, the Curator
   faced in the sun's corona. Okonjo's Root Code can stop the swarm – or teach it to let go. Bosses: the Crown's
   guardians, the Curator. Secret: the first lattice seed.

Tone: a sense of wonder, danger and dry humour; the swarm is eerie and beautiful, not evil; people make the
worst choices. Radio lines are short. Log crystals tell the world in small human pieces (shift logs, letters,
technical notes, the Curator's polite messages, Quill's price lists, Directorate orders).

## Missions

About 12 per episode (10 on the main path with forks, 2 secret): ~60 in all, 2.5–4 minutes each. Names
`eN_01` … `eN_10`, secret `eN_s1`, `eN_s2`. Each episode has 3–4 boss fights (mid-bosses in key missions, a big
boss at the end).

**Music** (assets/music, OGG): per episode `eN_a`, `eN_b` (missions), `eN_boss`; shared `title`, `shop`,
`plan`, `story`, `final`, `boss`, `secret`, `ending`.

## Workshop goods (internal name – German title – first episode)

Front guns (24): `pulse` Pulslanze 1 · `scatter` Streukanone 1 · `vulcan` Drehkanone 1 · `needle` Nadelwerfer 1 ·
`ember` Glutwerfer 2 · `lancebeam` Lichtlanze 2 · `hornet` Hornissenschwarm 2 · `ripple` Wellenbrecher 2 ·
`frost` Frostnadel 2 · `arc` Bogenblitz 3 · `rail` Schienenkanone 3 · `prism` Prismenfächer 3 · `bloom`
Sternblüte 3 · `comet` Kometenwerfer 4 · `helix` Doppelhelix 4 · `swarm` Schwarmwerfer 4 · `nova` Novasplitter 4 ·
`thorn` Dornenwerfer 4 · `sunspear` Sonnenspeer 5 · `tempest` Sturmgitter 5 · `starfall` Sternenregen 5 ·
hidden (plans): `quill` Federkiel (e1), `fang` Reißzahn (e3), `zenith` Zenitlanze (e5).

Rear guns (14): `tailgun` Heckschütze 1 · `wingflare` Flügelfeuer 1 · `mortar` Mörser 2 · `seeker` Suchkopf 2 ·
`sweep` Fächerheck 2 · `orbiter` Kreisläufer 3 · `mines` Minenleger 3 · `thunder` Donnerheck 3 · `halo` Halo 4 ·
`spines` Stachelkranz 4 · `backbeam` Rückstrahl 4 · `hailstorm` Hagelschauer 5 · `wyrm` Wurmfeuer 5 · hidden:
`aegisfire` Ägisfeuer (e2).

Sidekicks (22): `pip` Pip-Drohne 1 · `spark` Funke 1 · `sparrow` Sperling 1 · `rocketpod` Raketenkapsel 1 ·
`bulwark` Bollwerk 1 · `glimmer` Glimmer 2 · `lancet` Lanzette 2 · `charger` Ladekanone 2 · `flak` Flakturm 2 ·
`warden` Wächter 3 · `stinger` Stachel 3 · `cometpod` Kometenkapsel 3 · `arcpod` Bogenkapsel 3 · `phoenix` Phönix 4 ·
`hydra` Hydra 4 · `lantern` Laterne 4 · `sentinel` Wachposten 4 · `mirror` Spiegel 5 · `seraph` Seraph 5 ·
`eclipse` Finsternis 5 · hidden: `talon` Kralle (e2), `starling` Star (e4).

Hulls (10): `lancer` Lancer 1 · `kestrel` Turmfalke 1 · `bastion` Bastion 2 · `wisp` Irrlicht 2 · `corsair` Korsar 3 ·
`halcyon` Eisvogel 3 · `warhawk` Kriegsfalke 4 · `seraphim` Seraphim 4 · `zenithmk2` Zenit Mk II 5 · hidden:
`relic` Relikt (e4).

Generators (8): `cell` Zellblock 1 · `dynamo` Dynamo 1 · `fusion` Fusionskern 2 · `plasmaheart` Plasmaherz 3 ·
`starforge` Sternenschmiede 4 · `singularity` Singularität 5 · hidden: `sunheart` Sonnenherz (e3), `ember_core`
Glutkern (e1).

Shields (8): `veil` Schleier 1 · `ward` Schutzwall 1 · `mantle` Mantel 2 · `fortress` Festung 3 · `prismshield`
Prismenschild 4 · `halo_s` Heiligenschein 5 · `aegis` Ägis 5 · hidden: `mirrorshield` Spiegelschild (e4).

Specials (8): `nova_s` Nova 1 · `barrier` Barriere 1 · `magnet` Magnet 1 · `repair` Notreparatur 2 · `drones`
Drohnenschwarm 2 · `timeslow` Zeitlupe 3 · `supernova` Supernova 4 · `lance` Sonnenlanze 5.

Prices: episode 1 goods 300–3000, episode 5 goods 15000–60000. A careful player earns ~5–10k credits a mission
in episode 1 and ~40–80k in episode 5.

## Arcade pilots (`data/arcade.txt`)

Six hulls with fixed gear (e.g. Lancer with Pulslanze, Turmfalke with Drehkanone, Bastion with Streukanone and
Mörser, Irrlicht with Nadelwerfer and two Funken, Korsar with Hornissenschwarm, Eisvogel with Wellenbrecher).
Power-ups raise the front gun; gun pickups switch it; the rear gun and sidekicks come from pickups too.

## Survival (`src/Survival.cpp`)

One mission of an hour, 20 cycles of 3 minutes, flown under arcade rules (lives, power-ups, a life from every
boss) and made of the campaign's own missions: their wave, ground and obstacle lines, their bosses, grounds and
music. The same seed gives the same mission; the daily seed (the local date, hashed) is everyone's on that day.

- **Tier.** Every mission has one: its episode plus a tenth for each place in it (`e1_01` 1.0, `e5_10` 5.9;
  secret missions count as the seventh). The waves' tier rises by 0.3 a minute of timeline: episode 2 from 3:20,
  episode 5 from 13:20, the last missions' waves from 16:20.
- **Waves.** Fliers come from the tier reached and up to 0.6–1.2 tiers behind it, the nearer the likelier; ground
  units and obstacles only from missions over the ground being flown. The missions' loot goes (shield and armour
  drops stay); half the waves are mirrored.
- **How they rise.** A wave every 4.5 s at first, every 3 s from minute 15; a second at the same time from minute 1
  (70 % of them by minute 10), a third from minute 4 (80 % by minute 12); rows of three or more grow to twice
  their ships by minute 16 (lines close up). Hit points ×1.6 for each tier a wave lies behind the tier reached,
  +6 % a minute up to minute 25, and past the last missions +50 % a tier.
- **Bosses.** Each cycle ends with music, the warning and a boss: mini-bosses (the campaign's other bosses) and
  great bosses (those of each episode's `_05`, `_09`, `_10`) in turn, of the tier reached and new to the run; the
  last is the greatest, to the music `final`. A boss with its parts holds 800 + 150 a minute hit points at most
  (`hp=` on the boss event). After it a shield and an armour pickup.
- **Grounds.** After every boss a new ground: a mission of the episode the next cycle lies in, a ground not flown
  yet, with its music and scroll speed; halfway through a cycle it goes over into a second one. No flash, always a border.
- **Balance** (`--sim survival --mortal --seed N`, the autopilot as the Lancer): on Normal the run ends after
  13–19 minutes (16 on average over 15 seeds), the first death after 7–14; on Leicht after ~20, on Schwer after
  9–25, on Unmöglich after ~8.

## Expedition (`src/Expedition.cpp`, `src/Perks.cpp`, the screens in `src/AppExpedition.cpp`)

A run through 14 columns of places (`expeditionMap`), the way chosen a column at a time among two or three: about ten
stretches of 64–76 s, bosses in columns 5 and 10 and one of the campaign's greatest in column 14, a quarter of an hour
in flight. No clock runs anywhere outside a stretch. The World plays it in a mode of its own (`ModeE::EXPEDITION`): the
campaign's money and drops, no lives, no boss retry, the refits.

- **Places.** *Flight*; *rough flight* (0.4 tiers on, denser, +20 % hit points; rarer cards and a bounty of a quarter
  of the stop's price); *supply stop* (15 % armour for nothing, then repairs and goods for the run's credits; there is
  always one within reach before a boss); *incident* (ten of them: a few lines, two or three choices, every effect and
  every risk said before the choice); *boss*. An incident may put the swarm on the pilot's trail: the next flight is
  then a rough one.
- **Stretches** (`stretch` in `src/Survival.cpp`) are made like the survival flight, from the same pool of the
  campaign's waves, grounds and bosses, with a tier from 1.0 to 5.4 and a *press* (how many waves at once, how close)
  in place of the minutes flown. No ground and no boss twice in a run while there are others (`castStretches`).
  A boss that holds out for more than a minute and a half burns out (`World::wearBosses`): the gear is what the cards
  gave, and nobody shall stand before a boss for ever.
- **Cards** (`expeditionCards`): one of gear, one refit, one of either, in three rarities (*Serie*, *Sonderbau*,
  *Prototyp*) – by the place flown and a little by how far the run is. Gear comes from the Catalog by tier: the gun
  fitted, one to three levels up; another gun at the level that beats the one fitted by 8, 22 or 36 %; the next better
  shield, generator, hull; a sidekick for the empty or lesser side. None of them may be taken for credits instead.
- **Refits** (*Umbauten*, `Perks.h`): 25, nine stock (up to three times each), twelve custom, four prototypes. They are
  code and not a data file: a refit *is* a rule of the simulation, a line of data could name one but not make one; they
  name no item, so the core shared by the parts carries them everywhere; and a new data file would change the
  data's checksum and with it every replay. Sim.cpp asks `Player::perk()`; without refits every number is the same to
  the bit (the golden replays). What a kill sets off (arcs, blasts) happens after the step's hits and sets off nothing
  itself. A refit is only offered to a ship it is of use to (`PerkNeedE`: the coolant loop, say, only as a card and only
  where guns and shield want more than the generator gives). `--refits` compares the autopilot's flights with each of them.
- **Two pilots**: each their own gear, refits, armour and cards, one purse; everything holds 90 % more and comes denser.
  A pilot shot down comes back after 8 s with a third of the armour while the other flies.
- **Difficulty**: an expedition has one ship and no second try, so it takes 45 % of what a difficulty adds to Normal.
- **Seeds**: the map, the stretches, the cards, the goods and the incidents' luck come from the run's seed and the
  choices made, each from a stream of its own. The day's run takes the date's seed (another one than the survival
  flight's) on Normal. A replay keeps the stretch as "seed column place alert pilots" with refits and armour in its
  header and makes the mission again.
- **Putting a run aside**: `<user>/expedition.txt` is written after every decision and every stretch, never in flight:
  a run cut off in flight goes on from the map before it. It goes when the run ends. A file that is cut short, or
  names gear or places the data does not have, is not offered.
- **Score**: the flights' points; who arrives gets the credits left as points and a fifth on top. Lists of their own
  (`expedition_`, `expedition2_`, `expday_`), the day's best in the profile (`expday`).
- **Balance** (`--expedition SEED --runs N --mortal`: the autopilot as the first arcade pilot, a simple rule for the map
  and the cards, 120 runs each, 23.12.2026): it arrives in 100 % of the runs on Kadett, 92 % on Leicht, 50 % on Normal,
  20 % on Schwer, 8 % on Unmöglich, 1 % on Selbstmord and never on Zenit; two autopilots arrive in 62 % on Normal. A
  run that arrives is 13 minutes in the air. On Normal most are lost in columns 11 to 13. The other ships lie between
  48 and 83 % (each begins with its gun at the first ship's strength). The enemies of parts II and III shoot less, so
  their waves come denser (`PartPress`): 50 and 58 % on Normal, 15 % on Unmöglich.

## The other parts of the series (`src/Series.cpp`)

The parts' player folders lie side by side. At its start each part reads the others' `profile.txt` (or the copy
beside it) and `feats.txt`: an open boss rush or a `campaign_diff` counter means a campaign finished there. Nothing is
ever written into another part's folder; what is missing or damaged says nothing. Each part finished opens its paint
in the archive (`part:N` in `paints()`) and adds a fifth of the episode's start money to new campaigns, which the slot
screen and the choice of the episode say. The profile remembers it (`parts`), so it stays when the other part goes.
