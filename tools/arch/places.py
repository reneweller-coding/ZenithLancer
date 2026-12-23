"""The grounds that are another place than their base theme, and who built there.

PLACES[key] = who stands in for `base` (a base world's key, tools/gen_structures.py) on which `themes`. The lists hold one
name for each of the base world's structures: big (radius 30), mid (24), small (12) and guns (the two guns and the launch
pad), in the order of the themes' `structures` lines; the stand-in takes over that structure's strength, worth and fire, so
that the ground plays as before. A name is a function (schemes.py) or a building of this world alone (`KEY_name` in
grounds*.py), with a title of its own as name:German:English, else TITLES'. In sea worlds (base oc) the ones marked ~ swim;
the mark is only a check that it is the right place in the list. afloat=False: nothing swims, all of it stands on land."""

# What a function is called where nothing else is said.
TITLES = {
    "antennas": ("Antennenfeld", "Antenna Farm"),
    "barrier": ("Sperrblöcke", "Barrier Blocks"),
    "cannon": ("Abwehrkanone", "Defence Cannon"),
    "conveyor": ("Förderband", "Conveyor"),
    "cradle": ("Drohnenwiege", "Drone Cradle"),
    "cratepile": ("Kistenberg", "Crate Pile"),
    "crates": ("Frachtkisten", "Cargo Crates"),
    "dish": ("Kleine Schüssel", "Small Dish"),
    "dockcannon": ("Dockkanone", "Dock Cannon"),
    "domes3": ("Lagerkuppeln", "Storage Domes"),
    "drone": ("Geparkte Drohne", "Parked Drone"),
    "drums": ("Fässer", "Drums"),
    "ember": ("Glutwerfer", "Ember Thrower"),
    "emitter": ("Kristallwerfer", "Crystal Thrower"),
    "flak": ("Flakstellung", "Flak Nest"),
    "fuelcells": ("Energiezellen", "Power Cells"),
    "fungus": ("Pilzgruppe", "Fungus Patch"),
    "gastanks": ("Gasballons", "Gas Floats"),
    "greenhouse": ("Gewächshausreihe", "Greenhouse Rows"),
    "habitat": ("Wohnmodul", "Habitat Block"),
    "hatchery": ("Brutsack", "Hatchery"),
    "helipad": ("Hubschrauberplatz", "Helipad"),
    "house": ("Haus", "House"),
    "lamp": ("Deckleuchte", "Deck Lamp"),
    "lampgun": ("Jadegeschütz", "Jade Gun"),
    "lattice_tower": ("Gittermast", "Lattice Mast"),
    "launchpad": ("Startrampe", "Launch Pad"),
    "mast": ("Antennenmast", "Antenna Mast"),
    "membrane": ("Membrankuppel", "Membrane Dome"),
    "minehead": ("Förderturm", "Headframe"),
    "mortar": ("Sporenmörser", "Spore Mortar"),
    "obelisk": ("Obelisk", "Obelisk"),
    "orbs": ("Kugelfeld", "Orb Array"),
    "oreheap": ("Erzhalde", "Ore Heap"),
    "pad": ("Landefeld", "Landing Pad"),
    "pallet": ("Palette", "Pallet"),
    "panel": ("Solarpaneel", "Solar Panel"),
    "pebble": ("Kristallkiesel", "Crystal Pebbles"),
    "pumpjack": ("Pumpe", "Pump Jack"),
    "pustules": ("Pusteln", "Pustules"),
    "radar": ("Radarstation", "Radar Station"),
    "relaypylon": ("Relaismast", "Relay Mast"),
    "rockets": ("Raketenstellung", "Rocket Battery"),
    "rootknot": ("Wurzelknoten", "Root Knot"),
    "sails": ("Lichtsegel", "Light Sails"),
    "sealgun": ("Siegelgeschütz", "Seal Gun"),
    "shard": ("Gitterdorn", "Lattice Thorn"),
    "shell": ("Spiralschale", "Spiral Shell"),
    "shuttle": ("Parkende Fähre", "Parked Shuttle"),
    "silos3": ("Silogruppe", "Silo Row"),
    "spinarms": ("Drehfeld", "Spinning Array"),
    "spore": ("Sporenballen", "Spore Puffs"),
    "sporegun": ("Sporenkanone", "Spore Cannon"),
    "stalks": ("Leuchtstiele", "Glow Stalks"),
    "stalls": ("Marktstände", "Market Stalls"),
    "supply": ("Vorratskuppel", "Supply Dome"),
    "tank": ("Treibstofftank", "Fuel Tank"),
    "tendrils": ("Rankenfeld", "Tendrils"),
    "tower": ("Turm", "Tower"),
    "train": ("Güterzug", "Freight Train"),
    "tripod": ("Antennendreibein", "Antenna Tripod"),
    "turbine": ("Windrad", "Wind Rotor"),
    "uplink": ("Sendeschüssel", "Uplink Dish"),
    "valve": ("Ventilstock", "Valve Stack"),
    "warehouse": ("Lagerhalle", "Warehouse"),
    "watchtower": ("Wachturm", "Watchtower"),
    "watertank": ("Hochbehälter", "Water Tower"),
    "weather": ("Wetterstation", "Weather Station"),
}

PLACES = {}


def place(key, base, themes, big, mid, small, guns, afloat=True):
    PLACES[key] = {"base": base, "themes": themes, "big": big, "mid": mid, "small": small, "guns": guns, "afloat": afloat}


# ---------------------------------------------------------------------------------------------------- in every part
place("lv", "fo", 
      "lava slag_plates slag_sea slag_columns magma_isles cooling_basins sinter_springs vulcan_shaft black_glass sealed_smelter",
      """causeway:Basaltstraße:Basalt Causeway; forgeisle:Schmiedeinsel:Forge Isle; heatwall:Hitzeschirme:Heat Shields; warehouse;
      silos3; minehead; habitat:Säulenhaus:Column House; shuttle; domes3""",
      """steamtap:Dampfzapfe:Steam Tap; watertank:Kühltank:Coolant Tank; tank; radar; conveyor; lattice_tower;
      oreheap:Schlackehaufen:Slag Heap; gastanks; watchtower""",
      "shardfence:Splitterzaun:Shard Fence; drums; pallet; barrier; valve; lamp; crates; shard:Basaltspitze:Basalt Spike",
      "flak; rockets; launchpad")
place("sm", "oc", 
      "storm storm_belt storm_cliffs lumen_harbour surge_sea corvina_surge surge_night ilse_eye",
      """~breakwater:Wellenbrecher:Breakwater; ~diver:Taucherglocke:Diving Bell; ~windkeel:Windkiele:Wind Keels;
      ~habitat:Napfhaus:Limpet House; ~warehouse:Schwimmlager:Floating Store; ~gastanks; shuttle""",
      """~rodfield:Blitzableiterfeld:Lightning Rods; radar; lattice_tower; ~supply:Vorratsnapf:Supply Limpet; weather; turbine;
      helipad; domes3; watertank; antennas""",
      """~chainblock:Kettenblock:Chain Block; ~lamp:Leuchtboje:Light Buoy; crates; ~drums:Treibfässer:Drifting Drums;
      ~barrier:Schwimmsperre:Floating Boom; ~dish""",
      "flak; rockets; launchpad")
place("rv", "ju", "river silverstream glow_lilies crystal_dams",
      "watermill:Wassermühle:Water Mill",
      """weir:Reusenwand:Fish Traps; raft:Aufgelegtes Floß:Beached Raft; reeds:Schilfgarben:Reed Sheaves; house:Schilfhaus:Reed
      House; greenhouse; stalls; watchtower; watertank; domes3; pad; tower; sails:Trockensegel:Drying Sails; supply; mast;
      silos3; turbine""",
      "canoe:Einbaum:Dugout; crates; drums; lamp; barrier; panel; pebble:Flusskiesel:River Pebbles; fuelcells",
      "flak; rockets; launchpad")
place("cv", "de", "cave bellstone_tunnels choir_cave mycelium_city",
      "ropebridge:Seilbrücke:Rope Bridge",
      """basketcrane:Korbkran:Basket Crane; bellstone:Klangsteine:Ringing Stones; dripwell:Tropfbrunnen:Drip Well;
      house:Tropfsteinhaus:Dripstone House; domes3; stalls; watertank; tower:Tropfsteinturm:Dripstone Tower; mast;
      watchtower; oreheap; conveyor; supply; tank; stalks; rootknot; uplink""",
      "crates; drums; lamp; pallet; barrier; fungus; pebble:Höhlenperlen:Cave Pearls; panel",
      "flak; rockets; launchpad")

# ---------------------------------------------------------------------------------------------------- part one
place("dk", "st", 
      "hangar_docks dock_ring port_field obedience_berth kalla_ring kalla_clamps kalla_lanes hangar_nine sunlit_ring",
      """jaws:Klammerdock:Clamp Dock; slip:Helling:Slipway; turntable:Drehscheibe:Turntable; doors:Decksluke:Deck Hatch;
      warehouse:Portalhalle:Portal Hall; shuttle""",
      """radar; tank; helipad:Landering:Landing Ring; lattice_tower; antennas; conveyor; gastanks; watchtower:Dockwache:Dock Watch;
      supply; train:Werftbahn:Yard Train; relaypylon; cratepile""",
      "bollard:Poller:Bollard; drums; crates; lamp; barrier; fuelcells; drone; pallet",
      "flak; rockets; launchpad")
place("mi", "st", 
      "heap_seven_pit heap_seven_ore heap_seven_mill odile_shaft odile_geodes ore_bunker moon_rock",
      """headframe:Fördergerüst:Winding Tower; ladders:Leiterschacht:Ladder Shaft; crusher:Brecherwerk:Crusher; silos3;
      warehouse:Wellblechhalle:Corrugated Hall; habitat:Kaue:Miners' Quarters""",
      """spoiltip:Abraumhalde:Spoil Tip; conveyor; oreheap; pumpjack; watertank; train; tank; lattice_tower; radar; watchtower;
      turbine; domes3""",
      "props:Grubenhölzer:Pit Props; pallet; drums; barrier; valve; lamp; crates; fuelcells",
      "flak; rockets; launchpad")
place("kd", "st", "cold_chamber cold_archive cold_halls shelf_canyon key_vault",
      """sleepers:Schläferrosette:Sleepers' Rosette; drawers:Schubladenwand:Wall of Drawers; vaultdoor:Tresortür:Vault Door;
      habitat:Stelenhaus:Stele House; warehouse:Magazin:Stacks; silos3""",
      """index:Katalograd:Index Wheel; obelisk:Namensstele:Name Stele; domes3; tank:Kältetank:Cold Tank; antennas; radar;
      watchtower; lattice_tower; orbs; supply; helipad; conveyor""",
      "lidlet:Schläferdeckel:Sleeper's Lid; fuelcells; lamp; crates; dish; shard:Eisdorn:Ice Thorn; barrier; drone",
      "flak; rockets; launchpad")
place("dt", "st", "command_ring command_court last_order directorate_blocks",
      """ziggurat:Stufenbau:Ziggurat; parade:Aufmarschplatz:Parade Ground; warehouse:Zeughaus:Arsenal; habitat:Kaserne:Barracks;
      shuttle:Dienstfähre:Staff Shuttle; silos3""",
      """eagle:Schwingendenkmal:Winged Monument; eye:Wachauge:Watching Eye; obelisk; watchtower; radar; helipad; antennas;
      lattice_tower; tank; domes3; uplink:Befehlssender:Command Uplink; relaypylon""",
      "barrier; lamp; drone; crates; dish; fuelcells; drums; panel",
      "flak; rockets; launchpad")
place("gd", "de", "crystal_beds gardeners_grove glass_dunes sun_fields",
      "greatcrystal:Großer Kristall:Great Crystal",
      """mirrorflower:Spiegelblume:Mirror Flower; trellis:Kristallspalier:Crystal Trellis; seedbath:Saatbad:Seed Bath; greenhouse;
      domes3; orbs; obelisk; spinarms; watertank; house:Gärtnerhaus:Gardener's House; sails:Schattensegel:Shade Sails;
      membrane; stalks; supply; weather; mast; tower:Glasturm:Glass Tower""",
      """potrow:Topfreihe:Row of Pots; shard:Kristalltrieb:Crystal Shoot; pebble; lamp; panel:Spiegeltafel:Mirror Panel; crates;
      fuelcells; dish""",
      "flak; rockets; launchpad")
place("rf", "oc", "mother_reef weed_sea organ_pipes surf_bays tide_flats tide_basins fishing_grounds",
      """~nethouse:Netzhaus:Net House; ~habitat:Korallenhaus:Coral House; ~supply:Muschelspeicher:Clam Store;
      ~gastanks:Blasentang:Bladder Floats; ~membrane:Quallenkuppel:Jelly Dome; ~domes3:Hirnkorallen:Brain Corals;
      fanhall:Fächerhalle:Fan Hall""",
      """~clamgarden:Muschelgarten:Clam Garden; tubeorgan:Röhrenorgel:Tube Organ; shell; ~pustules:Seeigelfeld:Urchin Field;
      stalks; radar; watchtower; tank; rootknot:Korallenknoten:Coral Knot; weather""",
      """~seafloat:Netzboje:Net Float; ~drums; fungus:Korallenstock:Coral Clump; ~pebble:Perlen:Pearls; ~lamp;
      ~spore:Laichballen:Spawn Puffs""",
      "flak; rockets; launchpad")
place("sa", "oc", "sunken_archive reading_rooms nerissa_docks",
      """~rotunda:Lesesaal:Rotunda; ~habitat:Schwimmhaus:Floating House; ~warehouse:Bergungslager:Salvage Store;
      ~gastanks:Hebesäcke:Lifting Bags; ~shuttle:Tauchfähre:Dive Shuttle; ~domes3:Tauchkuppeln:Dive Domes;
      shelfstreet:Regalstraße:Street of Shelves""",
      """~cratepile:Bücherfloß:Book Raft; stairwell:Wendeltreppe:Stairwell; fallencolumn:Gestürzte Säule:Fallen Column;
      ~supply:Tauchbasis:Dive Base; obelisk; watchtower; radar; tank; lattice_tower; orbs:Leselampen:Reading Lamps""",
      "~drums; ~lamp; book:Steinernes Buch:Stone Book; ~crates:Treibkisten:Drifting Crates; ~barrier; ~fuelcells",
      "flak; rockets; launchpad")
place("mk", "ci", "corvina_oldtown hundred_markets marisol_squares",
      """court:Hinterhof:Courtyard; bazaar:Tuchbasar:Cloth Bazaar; house:Giebelhaus:Gabled House; tower:Stadtturm:Town Tower;
      warehouse:Speicherhaus:Granary; habitat:Mietshaus:Tenement; gatetower:Torturm:Gate Tower; silos3""",
      """washlines:Wäscheleinen:Washing Lines; stalls; watertank; mast; watchtower; obelisk:Marktsäule:Market Cross; antennas;
      train:Straßenbahn:Tram; greenhouse; turbine:Windmühle:Windmill; supply""",
      "barrow:Handkarren:Barrow; crates; drums; lamp:Laterne:Street Lamp; barrier; panel; dish; pallet",
      "flak; rockets; launchpad")
place("kb", "ci", "kalmar_barracks kalmar_airfield kalmar_fuel",
      """revetment:Flugzeugbox:Aircraft Pen; towerstrip:Kontrollturm:Control Tower; fuelpit:Tankgrube:Fuel Pit;
      drillyard:Exerzierhof:Drill Yard; warehouse:Hangar:Hangar; habitat:Nissenhütte:Barrack Hut; shuttle; silos3""",
      """helipad; radar; watchtower; antennas; lattice_tower; tank; watertank; domes3:Munitionsbunker:Ammunition Bunkers; uplink;
      cratepile:Nachschub:Supplies; train""",
      """kerbs:Splitterschutz:Blast Kerbs; barrier; drums; crates:Munitionskisten:Ammunition Boxes; drone; lamp; fuelcells; dish""",
      "flak; rockets; launchpad")
place("nm", "hv", "new_maren honeycomb_streets maren_cellars",
      "burstchapel:Geborstene Kapelle:Burst Chapel",
      """cellar:Offener Keller:Opened Cellar; streetcomb:Wabenstraße:Comb Street; resinpump:Harzpumpe:Resin Pump; house:Marener
      Haus:Maren House; stalls; watertank; membrane; pustules; tendrils; rootknot; shell; train; watchtower; orbs; stalks""",
      "spore; fungus; shard; lamp:Straßenlampe:Street Lamp; crates; barrier; pebble",
      "sporegun; emitter; hatchery")
place("bs", "la", "bellstone_gate bellstone_lattice quarry_mind gorge_choir singing_chamber",
      "carillon:Steinspiel:Stone Carillon; gate:Klangtor:Sounding Gate",
      """listener:Lauscher:Listener; mindstone:Denkender Stein:Thinking Stone; obelisk; orbs; spinarms; lattice_tower; radar;
      domes3; membrane; antennas; shell; supply; tank; watchtower; mast; sails:Klangsegel:Sounding Sails""",
      "shard; pebble; lamp; fuelcells; dish; crates; barrier",
      "emitter; flak; launchpad")
place("cr", "la", "outer_rings ring_mirrors ring_hubs crown_scales crown_arcs corona_gate",
      "scalehall:Schuppenhalle:Hall of Scales; mirrorhub:Spiegelnabe:Mirror Hub",
      """bows:Goldbögen:Golden Bows; thornring:Dornenring:Ring of Thorns; spinarms; orbs; obelisk; shell; membrane; lattice_tower;
      radar; antennas; domes3; uplink; sails:Sonnensegel:Sun Sails; helipad; supply; gastanks""",
      "shard; fuelcells; lamp; dish; pebble; drone; panel",
      "emitter; flak; launchpad")
place("my", "ju", "spore_caps swarm_nest blink_clearing",
      "deadtrunk:Hohler Stamm:Hollow Trunk",
      """shelftower:Konsolenturm:Bracket Tower; puffring:Bovistring:Puffball Ring; moreltown:Morchelstadt:Morel Town;
      house:Huthaus:Cap House; stalks; tendrils; pustules; rootknot; shell; membrane; greenhouse; watchtower; watertank;
      stalls; domes3; supply""",
      "fungus; spore; pebble; lamp; crates; drums; barrier; shard",
      "flak; rockets; launchpad")
place("wv", "v6", "building_rings cloud_sea crystal_rain weaver_storm pod_storm pod_lightning",
      """greatweb:Großes Netz:Great Web; bagfleet:Ballonverband:Bag Fleet; habitat:Hängehaus:Hanging House; shuttle;
      gastanks:Traggasbeutel:Lifting Bags; supply; warehouse:Segellager:Sail Store""",
      "spinnery:Spinnerei:Spinnery; vanes:Windfahnen:Vanes; sails; weather; turbine; radar; antennas; mast; orbs; helipad",
      "drone; lamp; crates; fuelcells; spore; dish; drums",
      "flak; rockets; launchpad")
place("ch", "v6 vd", "floating_choir weaver_vanes echo_scales echo_core choir_roots sunken_lattice",
      "organ:Pfeifenwerk:Organ",
      """mouth:Singender Mund:Singing Mouth; ribhall:Rippenhalle:Hall of Ribs; echo:Echomuscheln:Echo Shells; shell; membrane;
      stalks; orbs; tendrils; spinarms; obelisk; rootknot; pustules; mast; domes3; gastanks""",
      "shard; spore; pebble; fungus; lamp; fuelcells; dish",
      "sporegun; emitter; hatchery")
place("pl", "oc", "polar_needles polar_tundra northwatch_dock",
      """sledgetrain:Schlittenzug:Sledge Train; drillrig:Bohrschlitten:Drilling Sledge; domecamp:Kuppellager:Dome Camp;
      habitat:Kufenhaus:Cabin on Skis; warehouse:Winterlager:Winter Store; silos3; shuttle""",
      "radome:Radarkuppel:Radome; weather; radar; watchtower; turbine; helipad; tank; lattice_tower; antennas; supply",
      "flagline:Fähnchenweg:Flag Line; drums; crates; lamp; barrier:Schneezaun:Snow Fence; fuelcells",
      "flak; rockets; launchpad", afloat=False)

# ---------------------------------------------------------------------------------------------------- part two
place("re", "ri", "relay antenna_rings relay_cells chain_trusses grown_cables",
      """hoopstack:Reifenturm:Hoop Tower; crosscable:Kabelkreuz:Cable Cross; habitat:Trommelkabine:Drum Cabin;
      warehouse:Fachwerkhalle:Truss Hall; shuttle""",
      """wireharp:Drahtharfe:Wire Harp; radar; uplink; antennas; lattice_tower; relaypylon; tripod; mast; spinarms; orbs; helipad;
      tank; supply; weather; gastanks""",
      "dish; fuelcells; drone; panel; lamp; barrier",
      "flak; rockets; launchpad")
place("ns", "ri", "nest_cracks glass_nests nest_needles rim_glass",
      "brood:Glasnest:Glass Nest; habitat:Nestschale:Nest Bowl; silos3; supply; warehouse:Fadenspeicher:Thread Store",
      """hangnests:Hängenester:Hanging Nests; threadwheel:Fadenrad:Thread Wheel; shell; membrane; orbs; stalks; tendrils;
      watertank; sails; obelisk; domes3; spinarms; rootknot; greenhouse; pustules""",
      "spore; shard:Glassplitter:Glass Shard; pebble; lamp; fuelcells; crates",
      "flak; rockets; launchpad")
place("tk", "hc", "engine_tracks engine_decks engine_works",
      """landship:Landschiff:Landship; engineblock:Motorblock:Engine Block; warehouse:Fahrende Halle:Rolling Hall;
      habitat:Raupenhaus:Crawler House; minehead""",
      """wheelstack:Räderlager:Wheel Stack; rampcrew:Laderampe:Loading Ramp; train; conveyor; tank; watertank; watchtower;
      lattice_tower; radar; pumpjack; cratepile; helipad; antennas; gastanks; turbine""",
      "drums; pallet; valve; barrier; lamp; crates",
      "flak; rockets; launchpad")
place("vi", "hc", "dusk_heath theron_road theron_hills kallos_ridge kallos_dark dusk_ruins",
      """ringfort:Ringwall:Ringfort; house:Langhaus:Longhouse; warehouse:Scheune:Barn; silos3; habitat:Grassodenhaus:Turf House""",
      """sheepfold:Schafpferch:Sheepfold; barrow:Hügelgrab:Barrow; windrow:Heckenbeete:Hedged Beds; stalls; watertank;
      tower:Feldsteinturm:Fieldstone Tower; watchtower; greenhouse; turbine:Windmühle:Windmill; obelisk:Findling:Standing
      Stone; mast; supply:Erdkeller:Root Cellar; train:Torfbahn:Peat Train; oreheap:Torfhaufen:Peat Heap; domes3""",
      "crates; barrier:Feldsteinmauer:Dry Stone Wall; lamp; pallet; drums; panel",
      "flak; rockets; launchpad")
place("sl", "hd", "slag_floes slag_towers slag_tanks flow_glass day_basalt",
      """chute:Schlackenrinne:Slag Chute; warehouse:Schollenhalle:Floe Hall; minehead; habitat:Schollenhaus:Floe House; silos3""",
      """cutters:Schlackensägen:Slag Cutters; plateramp:Plattenstau:Buckled Plates; conveyor; oreheap:Schlackehaufen:Slag Heap;
      pumpjack; watertank; tank; lattice_tower; radar; watchtower; train; helipad; domes3; turbine; gastanks""",
      "pallet; barrier; drums; lamp; valve",
      "flak; rockets; launchpad")
place("hk", "dw", "battle_hulks verdict_storm verdict_hull crown_parade crown_ring",
      """gundeck:Geschützdeck:Gun Deck; brokenprow:Gebrochener Bug:Broken Prow; habitat:Rumpfwohnung:Hull Quarters;
      warehouse:Kielhalle:Keel Hall; shuttle""",
      """bridgetower:Kommandobrücke:Bridge Tower; shellrack:Granatenregal:Shell Rack; radar; antennas; lattice_tower; gastanks;
      tank; helipad; watchtower; cratepile; relaypylon; supply; uplink; turbine; sails""",
      "drone; fuelcells; crates; drums; lamp",
      "flak; rockets; launchpad")
place("lb", "fg", "lab_seals lab_beds lab_notes heart_valves heart_hubs heart_pools",
      """heartvalve:Herzklappe:Heart Valve; distillery:Brennerei:Distillery; habitat:Laborhaus:Laboratory;
      warehouse:Emaillehalle:Enamel Hall; silos3""",
      """petri:Petrischalen:Petri Dishes; notewall:Formelwand:Wall of Notes; tank; watertank:Kolbenturm:Flask Tower; domes3; orbs;
      spinarms; membrane; gastanks; conveyor; radar; antennas; supply; obelisk; helipad""",
      "fuelcells; valve; lamp; drone; pallet",
      "flak; rockets; launchpad")
place("wr", "bg", "seed_lines written_shards written_arcs written_core",
      """sentence:Satz aus Glas:Glass Sentence; coil:Schriftspirale:Coiled Text; habitat:Buchstabenhaus:Letter House;
      warehouse:Zeilenhalle:Hall of Lines""",
      """seedline:Saatzeile:Seed Line; obelisk:Initiale:Initial; spinarms; orbs; lattice_tower; shell; membrane; tendrils; stalks;
      radar; antennas; domes3; rootknot; watertank; sails:Seiten:Pages; supply""",
      "shard:Komma:Comma; pebble; lamp; fuelcells; spore",
      "emitter; sporegun:Tintenwerfer:Ink Thrower; hatchery")
place("ac", "bg", "ring_anchor anchor_chains chain_forges",
      """greatlink:Bewohntes Kettenglied:Inhabited Link; shackle:Schäkelhaus:Shackle House; forge:Kettenschmiede:Chain Forge;
      warehouse""",
      """habitat:Bolzenhaus:Bolt House; lattice_tower; watertank; conveyor; oreheap; radar; mast; tank; watchtower; cratepile;
      relaypylon; domes3; antennas; obelisk:Ankerpfahl:Mooring Post; pumpjack; supply""",
      "crates; drums; lamp; barrier; pallet",
      "emitter:Schweißwerfer:Weld Thrower; sporegun:Kettenmörser:Chain Mortar; hatchery:Drohnenluke:Drone Hatch")
place("tr", "ar", "white_terraces founders_steps founders_rooms moon_court",
      """cascade:Wassertreppe:Cascade; stairs:Große Treppe:Great Stair; habitat:Terrassenhaus:Terrace House;
      warehouse:Stufenspeicher:Stepped Store""",
      """moondial:Monduhr:Moondial; obelisk; orbs; greenhouse:Orangerie:Orangery; watertank; domes3; spinarms; lattice_tower;
      antennas; radar; helipad; stalls; watchtower; shell; supply; weather""",
      "barrier; lamp; crates; panel:Wasserbecken:Basin; dish; pallet",
      "flak; emitter; launchpad")
place("bq", "ga", "bee_combs flower_meadow orchard_steps",
      "combhouse:Wabenhaus:Comb House",
      """skepring:Bienenkorbring:Skep Ring; greatflower:Riesenblüte:Great Flower; stalks; greenhouse; orbs;
      domes3:Bienenkörbe:Skeps; watertank:Honigturm:Honey Tower; shell; membrane; tendrils; pustules; rootknot;
      stalls:Honigstände:Honey Stalls; watchtower; sails; obelisk; turbine; supply; mast""",
      "spore:Pollenballen:Pollen Puffs; fungus; lamp; crates; panel:Wabenrahmen:Comb Frame",
      "sporegun:Pollenkanone:Pollen Cannon; emitter:Honigwerfer:Honey Thrower; hatchery:Schwarmkorb:Swarm Skep")
place("me", "nc", "meridian_rings meridian_seals meridian_storm karrs_ring",
      "transit:Meridianhaus:Transit House; scales:Balkenwaage:Balance; habitat:Reifenhaus:Hoop House",
      """sealring:Siegelring:Ring of Seals; spinarms; orbs; obelisk; lattice_tower; radar; antennas; domes3; membrane; shell;
      stalks; gastanks; weather; helipad; watertank; relaypylon; uplink""",
      "fuelcells; dish; pebble; lamp; drone",
      "emitter; flak; launchpad")
place("ex", "rs", "exam_yard exam_ring examiners_hull ring_barracks ring_court",
      """gridyard:Prüfhof:Grid Yard; weighbridge:Schiffswaage:Weighbridge; gaugewall:Messwand:Gauge Wall;
      warehouse:Asservatenhalle:Evidence Hall; habitat:Prüferzellen:Examiners' Cells; silos3; shuttle""",
      """watchtower; radar; tank; watertank; conveyor; train; lattice_tower; helipad; antennas; domes3; gastanks; cratepile; uplink""",
      "barrier; drums; crates:Beschlagnahmtes:Seized Goods; lamp; pallet",
      "dockcannon; rockets; launchpad")
place("sg", "gh", "hidden_market smugglers_bend cable_way raw_decks",
      """boatmarket:Bootsmarkt:Boat Market; ropeway:Seilbahn:Ropeway; camouflage:Tarnnetz:Camouflage Net; habitat:Bootshaus:House
      of Hulls; warehouse:Planenlager:Tarpaulin Store; shuttle""",
      """stalls; cratepile:Schmuggelgut:Contraband; watchtower:Ausguck:Lookout; tank; sails; mast; antennas; watertank; radar;
      tower:Bretterturm:Plank Tower; supply; house:Kielhaus:Keel House; pumpjack; domes3:Zelte:Tents""",
      "crates; drums; lamp; barrier; pallet",
      "flak; rockets; launchpad")
place("wl", "gh", "wall_footings wall_slips wall_plating closing_hubs gate_closing",
      """footing:Fundament:Footing; mould:Gussform:Mould; plating:Mauerstück:Wall Section; warehouse:Bauhof:Builders' Yard;
      habitat:Bauhütte:Site Quarters; silos3:Zementsilos:Cement Silos""",
      """conveyor; lattice_tower; watchtower; watertank:Mischturm:Mixing Tower; oreheap:Kieshaufen:Gravel Heap;
      pumpjack:Betonpumpe:Concrete Pump; cratepile; tank; train; radar; helipad; antennas; turbine; supply""",
      "barrier; pallet; drums; crates:Wellenbrecherblock:Tetrapod; lamp",
      "flak; rockets; launchpad")
place("fz", "cm", "frost_shards frost_craters frost_columns frost_quarry",
      """icequarry:Eisbruch:Ice Quarry; columnhall:Säulenhalle:Hall of Columns; warmpit:Glutmulde:Ember Hollow; habitat:Blockhaus
      aus Eis:Ice Block House; minehead""",
      """domes3; watertank; obelisk; oreheap:Eisbruchhaufen:Ice Spoil; watchtower; radar; tank; lattice_tower; conveyor; stalls;
      supply; cratepile:Eisstapel:Ice Stack; weather; antennas; orbs""",
      "shard:Frostdorn:Frost Thorn; pebble; drums; lamp; crates:Eisblöcke:Ice Blocks",
      "emitter; flak; launchpad")
place("cl", "kv", "claim_lines claim_lockers claim_mirrors letter_holes letter_sheets",
      """pigeonholes:Postfächer:Pigeonholes; queue:Warteschlange:Queue; mirrorfile:Spiegelakte:Mirror File;
      warehouse:Schließfachhalle:Locker Hall""",
      """habitat:Schalterhaus:Counter House; obelisk; lattice_tower; antennas; radar; domes3; orbs; watertank; watchtower;
      conveyor; helipad; stalls; uplink; spinarms; tank:Tintenfass:Inkwell; supply""",
      "crates:Aktenkiste:File Box; lamp; panel:Mahnzettel:Reminder; dish; drone",
      "sealgun; emitter; launchpad")
place("ag", "au", "appeal_garden appeal_bench white_pots white_gorge",
      """maze:Heckenlabyrinth:Hedge Maze; facingbenches:Gegenbänke:Facing Benches; potcourt:Topfhof:Court of Pots;
      habitat:Gartenhaus:Garden House; warehouse:Kübelhaus:Winter House""",
      """greenhouse; obelisk; watertank; orbs; domes3; radar; stalls; lattice_tower; spinarms; helipad; antennas; watchtower;
      supply; shell; weather""",
      "barrier:Hecke:Hedge; lamp; crates:Kübel:Planter; dish; panel:Beet:Flower Bed",
      "sealgun; flak; launchpad")
place("hp", "po", "aurora_needles aurora_mirror aurora_moor aurora_clouds",
      """greatharp:Große Lichtharfe:Great Light Harp; sledgesail:Segelschlitten:Sail Sledge; lightmoor:Lichtteiche:Light Ponds;
      habitat:Fellhaus:Hide House; warehouse:Vorratshütten:Store Huts""",
      """mast; antennas:Harfenfeld:Field of Harps; relaypylon; radar; domes3; watertank; tank; sails; turbine; watchtower; weather;
      stalls; supply; obelisk; uplink""",
      "lamp; drums; crates:Beladener Schlitten:Loaded Sledge; fuelcells; panel",
      "flak; rockets; launchpad")
place("cw", "hn", "collectors night_works ice_works light_cables",
      """finhall:Rippenkrone:Fin Crown; heatline:Wärmeleitung:Heat Line; parklamp:Lampenbaum:Lamp Tree; habitat:Wärmehaus:Warm
      House; warehouse:Sammlerhalle:Collector Hall""",
      """tank:Wärmespeicher:Heat Store; watertank; domes3; greenhouse; radar; antennas; lattice_tower; conveyor; weather; gastanks;
      helipad; turbine; watchtower; obelisk; supply""",
      "lamp; fuelcells; drone; panel; valve",
      "flak; rockets; launchpad")


# ------------------------------------------------------------------------------------------------- the great landmarks
# Which landmarks (tools/sights/) a people's grounds can have, its own first; a single ground's or a base theme's line
# goes before its people's. A mission flies over up to three grounds and shows none twice, so a line should name two or
# three. Grounds not named here have their base theme's. A ground without water gets none that swims.
SIGHTS = {
    # part one
    "sm": "lm_stormcrown lm_platform", "storm_cliffs": "lm_wreck lm_launchpad",
    "cv": "lm_dripcrown lm_mushrooms lm_stonebell",
    "mi": "lm_openpit lm_reactor lm_wreck",
    "kd": "lm_greatindex lm_memorial lm_reactor",
    "dt": "lm_memorial lm_airbase lm_drydock",
    "gd": "lm_sunfield lm_ringgate",
    "rf": "lm_reefcrown lm_platform", "organ_pipes": "lm_deeporgan lm_wreck", "tide_basins": "lm_wreck lm_launchpad",
    "sa": "lm_greatindex lm_platform", "reading_rooms": "lm_greatindex lm_wreck", "nerissa_docks": "lm_drydock lm_greatindex",
    "kb": "lm_airbase lm_launchpad lm_memorial",
    "nm": "lm_combdome lm_broodtower lm_memorial", "hive": "lm_broodtower lm_combdome",
    "bs": "lm_stonebell lm_colossus lm_ringgate", "lattice": "lm_colossus lm_ringgate lm_stonebell",
    "cr": "lm_ringgate lm_sunfield lm_colossus",
    "my": "lm_mushrooms lm_worldtree",
    "wv": "lm_cloudloom lm_aerostat", "e6_bands": "lm_aerostat lm_cloudloom",
    "ch": "lm_deeporgan lm_colossus", "e6_deep": "lm_colossus lm_deeporgan",
    "pl": "lm_airbase lm_wreck lm_launchpad", "ice": "lm_dish lm_wreck lm_airbase",
    # part two
    "re": "lm_wirespider lm_listeners lm_hoopwreck", "rim_ice": "lm_listeners lm_glasstree lm_wirespider",
    "tk": "lm_walkingcity lm_arcology",
    "vi": "lm_kingsmound lm_sunmill", "hesper_dusk": "lm_arcology lm_sunmill lm_kingsmound",
    "sl": "lm_crucible lm_hoopwreck lm_sunmill",
    "hk": "lm_dreadnought lm_stormanchor", "dwarf_bands": "lm_stormanchor lm_dreadnought",
    "lb": "lm_greatheart lm_crucible", "forge_city": "lm_crucible lm_greatheart lm_walkingcity",
    "bq": "lm_queenskep lm_glasshouse", "garden": "lm_glasshouse lm_queenskep",
    "me": "lm_meridian lm_violeteye", "nadir_core": "lm_violeteye lm_meridian lm_orrery",
    "ex": "lm_examdock lm_cradle", "ash_ring": "lm_cradle lm_examdock lm_hoopwreck",
    "ac": "lm_greatanchor lm_crucible", "blackglass": "lm_glasstree lm_crucible lm_greatanchor",
    "wl": "lm_wallcrown lm_halfgate", "sg": "lm_halfgate lm_hoopwreck", "gate_harbour": "lm_halfgate lm_wallcrown lm_cradle",
    "fz": "lm_frostring lm_seedvault lm_hoopwreck", "cinder_moons": "lm_seedvault lm_hoopwreck lm_frostring",
    "hp": "lm_listeners lm_frostring", "hesper_pole": "lm_listeners lm_seedvault lm_frostring",
    "ag": "lm_glasshouse lm_founders lm_orrery",
}
