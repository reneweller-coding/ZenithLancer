# Changelog

What changed in Zenith Lancer, newest first. `Deploy/publish_release.ps1` takes a version's section as the text of
its GitHub release.

## [2.0.0] - 2026-12-23

- **Thirty new pieces of music:** six for the missions of each episode instead of two, and the bosses on the way have a
  piece of their own. All of them wait in the archive's music room once they have been heard.
- **Every world builds its own way:** the houses, depots and masts on the ground were mostly another world's in other
  colours. Now no two are alike: the three hundred old ones are all new, and the grounds that are a place of their own
  have their own people's buildings, more than five hundred of them - reed houses and fish traps on the river, dripstone
  towers in the caves, winding towers in Heap Seven, gabled houses and cloth bazaars in the old towns, aircraft pens at
  Kalmar, comb streets in New Maren, organ pipes and singing mouths in the Choir's deep. Guns and launch pads, stones and
  spores, too.
- **Eleven new landmarks**, so that the grounds of a mission each have one of their own: the storm crown, the comb
  cathedral, the dripstone lake, Heap Seven's open pit, the Great Index, the coral crown, the cloud loom, the deep organ ...
- **Fixed:** houses no longer float in space between the bands of a ring or over an open deck.
- **Forty new enemies, each with a trick of its own:** cart chains that can only be hurt at the tail and hurry as they
  get shorter, slag burrowers, ore convoys on the road that panic at the first shot, barrage balloons on cables,
  mirror crabs, thieves that carry your pickups off (shoot them and you get them back), pods that only look like
  pickups, lenses that bend your shots, centipedes you cut in two, burrs you have to shake off, beetles under domes
  you fly into, bombers that set the ground alight, marksmen whose sight you can outrun, tugs that whip the others on,
  mortars, search lights, divers under the clouds ... and six mini-bosses. Each shows what it is about to do.
- **The waves are mixed anew:** every mission has two to seven of them, and what came too often before comes much
  less. A new kind comes alone at first, so that you can get to know it. The swarms, survival and the arcade have
  them too, and the archive tells you their habits.
- **Every mission has a face of its own:** three to nine missions used to share one ground from beginning to end. Now
  each flies over places of its own, and most over two or three: from Ash Pass's grey dunes through its gorge to the
  mirror fields before Ascalon, from Corvina's pontoons over its basins to the old town, along Sylvara's canopy into
  the swarm's nest. 192 grounds for 72 missions, no two in an episode alike.
- **Fifty new surfaces and thirteen skies:** canyons, quarries, reefs, pack ice, basalt, black glass, kelp farms,
  bazaars, container ports, rail yards, solar fields, glasshouses, halls of sleepers and more; comets, pillars of
  dust, two suns, a graveyard of ships, the edge of a world below.
- **The ground changes under way, without a flash:** a coast, a river, a wall or a ragged edge comes in from the top
  and the next land begins behind it; light, clouds and foreground follow. The survival flight and the boss rush
  travel in the same way, over all of the new grounds.
- **The ground is lived on:** what stands on it no longer lies about at random: streets with houses on both sides,
  yards, depots, colonies in rings, harbours with jetties and convoys at sea, all joined by a road. Houses stand on
  land and ships in the water, everything casts a shadow, roofs keep out of the way of ships and bullets, and what is
  blown up leaves a burnt place.
- **Explosions:** fire that frays, burns from white heat to smoke and lights the place up in its own colours instead
  of white blots; great blasts bend the picture with their pressure wave, and pieces of what was shot down fall
  burning to the ground.
- **Shots you can tell apart:** the enemies' round shots have shapes by what fires them: molten slugs, tiles of the
  swarm, lenses, spores.
- **The workshop stays interesting:** cheap guns could be brought to their last level within the first episode, and
  the dear ones hardly at all. Levels now cost less in step with a gun's price, so every episode has guns worth
  changing to. Older saves get the difference in value back.
- **Fixed:** in slow motion the buildings slid over the ground.
- **One core:** the source of all parts is the same now (tools/sync_core.py, part/Part.h); nothing to see, but
  improvements reach every part.
- **The field stays free:** radio calls no longer cover the place where you fly. The speaker appears large in the left
  panel with name and text below; long calls stay long enough to be read. In a window as narrow as the field they are a
  see-through strip at its top.
- **New instruments:** the panels beside the field are tidy boards now, with the signs the pickups wear. Score, chain,
  shield, armour and energy lie low beside your ship; a boss takes over the mission's board with its full name and a
  large gauge. For two, each pilot has a panel of their own.
- **Low armour is seen without looking:** the field's edges glow, in the colour chosen for the enemies' bullets where
  an aid for colour blindness is on, and gently when flashes are dimmed.
- **Smooth motion above 60 pictures a second:** on screens with 90, 120 or 144 Hz (the Steam Deck OLED has 90)
  everything glides between the game's steps. Options > Frame rate sets the limit. The game itself, replays and scores
  are unchanged.
- Every text on the boards is at least 15 pixels high on the Steam Deck, whatever text size is chosen.
- At a game speed below 100 % sparks, smoke and scorched ground keep the game's pace.
- **Great ships below the field:** the Directorate's carriers, cruisers and frigates, Solenne's freighters, gas tankers and the
  colony ship that became a hospital, the belt's raiders, the weavers of the Tessellate. They cross under the fight in
  convoys, patrols and fleet battles, with engine glow, running lights and shadows on the ground; in a battle they
  trade faint salvos, burn, and now and then one breaks in two and sinks away. They stay dim and hazed, so enemies and
  bullets keep the stage.
- **A landmark in every mission over a ground:** a crashed cruiser, the great dish, a launch complex
  whose rocket leaves as you pass, Corvina's stadium, power works, the memorial, a sea fort, a dry dock, the lattice
  gate, a crystal colossus, the Choir's eldest tree and brood tower, giant fungi, an aerostat town over Vael.
  Roads lead to it, the woods keep clear of it.
- **Light and weather change on the way:** dusk, dawn and night, storms that draw up or pass, sand,
  ash and snow, haze, northern lights, an eclipse, flares, nebula veils, spores.
  Shadows follow the sun; ships and bullets stay as clear as before.
- **Ships look built:** hulls, wings, engines and canopies have proper profiles and smooth curves; their surfaces show
  plates and seams, rivets and vents, worn edges, streaks of dirt, soot before the nozzles and glass that mirrors the
  sky. The Tessellate are crystal with light in their seams, the hive and the jungle's life have shells and veins, rocks
  are rough.
- **Your guns are on your hull:** the front and the rear gun sit on the ship by their kind and grow with their power,
  jump back when they fire, and generator, shield, special and the sidekicks' brackets are there, too – in the workshop's
  test range as in the mission, for both pilots.
- **Damage shows:** below 60, 40 and 20 % of its strength a ship is scorched, torn and burning, plates fly off, it trails
  smoke and its lamps fail; bosses burn in several places instead of blinking red, and the guns shot off them leave
  burnt stumps. Your own hull shows its armour the same way.
- **Expedition, a new mode:** a run across fourteen stations on a map whose ways part and meet again: flights of a
  little over a minute, rough flights with better loot, supply stops, incidents with a decision, two bosses on the way
  and a great one at its end. After every flight one of three cards: a gun, a sidekick, a shield, a generator, a
  special, a hull, or one of 25 refits that last for the run (lightning from every kill, satellites that swallow
  bullets, a second life ...). The armour carries over from flight to flight, one ship is all there is. Every run is
  different; the expedition of the day is the same for everyone. Runs can be put aside between stations and survive a
  restart; for one or two pilots, with score lists of its own, four achievements and two statistics.
- **The parts know each other:** who has finished the campaign of another Zenith Lancer on the same computer gets a
  paint for it and a little more start money in new campaigns.
- `--expedition SEED [--runs N]` lets the autopilot fly whole runs, `--refits` compares what each refit is worth.

## [1.1.0] - 2026-11-13

A foreground over the field: clouds, girders, rocks and weather passing faster than the ground.

- **A foreground over the field:** clouds, smoke, mist, girders, rocks, dust, rain and snow pass between the camera
  and the field, each layer at its own height and so at its own pace – up to two and a half times as fast as the
  ground, as in the shooters of the nineties. Every world has its own (girders over the stations, rain under storm
  clouds, ash over lava, snow on ice worlds). Bullets always stay on top, the pieces thin out over the pilots' ships,
  and Options > Foreground makes it weaker or turns it off.

## [1.0.1] - 2026-11-02

A small update for the eyes.

- **Pickups look like things, not like shots:** money is a spinning gold coin, log crystals are data chips, blueprints
  sheets, keys keys, and equipment a hexagonal token with its sign (bolt, ring, plus, arrows, star). Every pickup is
  solid with a dark edge and a shadow, all but money sit in four corner brackets, and a glint passes over them now and
  then; the enemies' shots stay pure light.

## [1.0.0] - 2026-10-30

The first public release: a vertical scrolling shooter with a workshop between the missions, for Windows, Linux and
the Steam Deck, free software under the AGPL-3.0.

- **The campaign:** five episodes and 60 missions across the Solenne system, with forks in the path, secret missions
  behind hidden beacons, log crystals that tell the story, blueprints for rare gear and bosses in several parts.
- **The workshop:** hulls, front and rear guns with eleven power levels, two sidekicks, generators, shields and
  specials.
- **Arcade** for one or two pilots, the **boss rush**, **seven difficulties**, **German and English**.

### New in this release

- The campaign for two pilots.
- New Game+ for a finished campaign.
- Practice: any boss or mission you have reached, on its own.
- A daily survival mode.
- Replays, achievements and statistics.
- Accessibility: bullet contrast and colour-blind palettes, the game speed, auto-bomb, reduced flashes.
- A graphics quality setting and a benchmark mode for the Steam Deck.
- A play log.
- Mods through a `mods` folder beside the game, with an example (`mods/example`).
- Speaker portraits and voiced radio calls.
- Dynamic music layers.
- Chains and grazes: kills in quick succession raise a score multiplier up to five times, bullets that pass close
  score and keep the chain; new score lists.
- The weekly flight: a week's waves with two house rules; daily and weekly flights fly against the ghost of the best
  flight.
- The flight school: nine short lessons.
- The archive: every enemy met as a turning model, the music room, paints for both pilots.
- Videos of replays or missions (`--video`), a Steam Deck check of every screen's text size (`--deckcheck`).
- Replays carry a checksum of the data and warn when it differs.
- **Episode 6, "Afterglow"**: an epilogue after the credits over the gas giant Vael – twelve missions, fifteen new
  enemies and their models, three bosses (Ark Mercy, the Stormweaver, the Echo), four new grounds, 100 story texts
  in German and English, voiced, and four pieces of music.
- Medals for every mission, challenge codes for friends, the boss rush for two, the arcade ghost, the photo mode,
  the wave editor, a battery profile for the Steam Deck, the logbook's portraits and voices in the list.
- Golden replays as a test (`--goldentest`), a sanitizer job in CI; test runs and ffmpeg stay in the background.
- A ground full of things to shoot: every world has 26–30 kinds of its own, 333 in all, buildings (smokestacks,
  cooling towers, rigs, piers, domes, tower blocks, wind rotors, brood towers, crystal gates, aerostats ...), the small
  things between them (drums, crates, lamps, carts, boats), guns that shoot back and launch pads from which fliers
  rise into the fight. They leave ruins and debris, give points and a little money, and never get in the way of a
  shot meant for an enemy.
- Swarms: four new swarm fliers for every episode come in squads between the waves, so a mission brings 300–460
  fliers (Tyrian's planet levels: 300–550).

### Changed since 0.9.0

- English throughout: a language choice in the options (the first start follows the system's language), the
  interface, the workshop, the difficulties and the pilots, all 684 story texts and every mission, enemy and episode
  name; a glossary keeps the names the same everywhere.
- After a lost boss fight only the boss is fought again (the boss checkpoint).
- The font covers the Latin Extended-A block (names such as Ilić).
- The music check with CLAP; the calm pieces have their own prompts.
- An app test for the boss rush.
- The higher difficulties grow into their strength over the first two episodes (Impossible: the autopilot wins 58–59
  of 60 missions instead of 54).
- Three pieces of music made again (e2_b, e4_b, secret), chosen by CLAP; `tools/pick_takes.py`.
- The asset scripts find the local generators through `tools/paths.py` (no machine paths in the repository).

### Release

- Licence AGPL-3.0 (`LICENSE`); `docs/CREDITS.txt` names the tools behind the music, voices and portraits and every
  library raylib carries.
- The README for GitHub, the store texts (`docs/STORE.md`) and the release checklist (`docs/RELEASE.md`).
- GitHub workflows: `build.yml` builds and runs the headless tests for pushes and pull requests; `release.yml` builds
  both archives for a tag `v*` and attaches them to a draft release.
- `Deploy/publish_release.ps1` checks and publishes a release. The packing scripts run the headless tests first and
  let the packed program check its data; the archives carry `LICENSE` and the example mod.

## [0.9.0] - 2026-10-30

The whole game, played through and balanced.

- **Five episodes of twelve missions:** Glutgürtel (Pyra: 8 bosses, 28 enemies), Gezeitenfall (Thalassa: 6 bosses,
  28 enemies), Der Splitter (the Shatter: 28 enemies, log crystals and radio calls), Grünkrone (Sylvara: 4 bosses,
  34 enemies) and Mittagsglut (Solenne: 5 bosses with the Curator, the ending), each with its models and story.
- **The workshop:** all 94 goods with their own models, balanced; six arcade pilots. The economy of each episode is
  scaled to target values (`tools/scale_credits.py`); episodes 2 to 5 have their own starting gear.
- **The game:** splitting shots, wave phases, spread, braking shots, homing fans with an angle, several beams for a
  pilot, the specials shield charge, missile salvo and mine ring; lasers that aim, mirrored directions, paths for
  launched enemies, a life time for each enemy, a wave bonus; homing weapons avoid shielded bodies.
- **Bosses:** hits strike the boss's parts first, fire by parts, the ground's theme changes within a mission, a radio
  call as a boss phase, a softer flash under constant fire, debriefings after the missions.
- **The boss rush:** the fourteen great bosses in episode order over their own ground, with full gear; in the
  simulation as well (`--sim bossrush`). Blueprints are checked against the workshop.
- **Graphics:** a smooth ground with its own shader for each theme, animated water and lava, shadows, dark rims round
  enemy bullets, metal highlights, the new themes river and cave; hulls no longer bloom out, the hit flash flickers,
  beams leave every muzzle.
- **Music:** 23 pieces made locally with ACE-Step, two takes each, smoothed loop seams; music for each screen, the
  boss music at the warning (`tools/make_music.py`).
- Rumble on hits, explosions and bosses (it can be switched off); the program's icon (`tools/make_icon.py`).
- App tests that play scripts through every screen (campaign, arcade for two, pause, options) in ctest; a loudness
  measurement of the sound effects; abandoned arcade games go into the best scores.
- Pictures of single screens (`--screen`), of missions in any theme (`--theme`), the balancing tools `--weapons` and
  `--loadout`, `--help`; the autopilot counts crystals, keys and blueprints and flies closer with short guns.
- The Linux build (GCC 12, glibc 2.35, the Steam Deck), the release scripts and the player's readme.

## [0.1.0] - 2026-10-30

The core: the simulation, the model forge, the renderer, the ground, the sound, input, menus, the workshop, the
campaign, the arcade mode and the first mission.
