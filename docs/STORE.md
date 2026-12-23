# Zenith Lancer – store texts

Texts for an itch.io page and a Steam page, English first, then German. Before posting, check the values marked
**(check)** against the finished release: the storage is the unpacked size of the release archive, the hardware
figures are estimates until the benchmark mode has been run on a weak machine (the Deck's are measured). Valve rates Steam Deck
compatibility itself; the Deck notes below describe what the game does, in the order of Valve's four criteria.

---

## English

### Name and tagline

**Zenith Lancer** – a vertical shooter with a workshop between the missions.

### Short description (Steam: at most 300 characters)

A vertical shooter with a workshop between the missions: 72 missions in five episodes and an epilogue, front and rear guns with
eleven power levels, sidekicks, shields and specials, secret missions and log crystals. Co-op for two, arcade, a boss
rush and a daily survival run. Free and open source.

### Long description

The Solenne system, in the 27th century. A terraforming swarm, the Tessellate, has begun to "optimise" everything into
its lattice: ships, cities, mountains. Now it is building a crown around the sun. Test pilot Nadia Vey escapes the
fall of Zenith Station in the prototype Lancer, with its dry-witted on-board mind ORRIN and a smuggler whose
ship-bazaar follows her from world to world.

Zenith Lancer is a vertical scrolling shooter in the tradition of the great 1990s PC shooters. Between the missions
you buy, sell and upgrade: hulls, front and rear guns with eleven power levels, two sidekicks, generators, shields and
specials. The generator feeds them all, so a strong gun needs a strong generator. In the missions you find log
crystals that tell the world in small human pieces, blueprints for rare gear and hidden beacons that open secret
courses.

Five episodes take you through the foundries of a volcanic world, the floating cities and storm belts of an ocean
world, the derelict fleets of an asteroid belt, a jungle moon whose biosphere can think, and at last into the corona
of the sun. Sixty missions, forks in the path, bosses that come apart piece by piece.

Fly the campaign alone or with a friend on the same screen, play the arcade mode for one or two, face every great
boss in the boss rush, or see how long you last in the daily survival run. Seven difficulties, from Cadet to the
hidden Zenith; New Game+ when the campaign is done.

Free and open source under the AGPL-3.0, in English and German, for Windows, Linux and the Steam Deck.

### Features

- A campaign of five episodes and an epilogue, 72 missions, with forks, secret missions and an ending.
- About two hundred grounds that give way to one another in flight, with landmarks, weather and great ships below.
- A ground full of things to wreck, 26–30 kinds on every ground: buildings, rigs, domes, spires, guns, launch pads.
- A workshop: 10 hulls, 24 front and 14 rear guns with eleven power levels, 22 sidekicks, generators, shields and
  specials.
- Log crystals, blueprints for rare gear, hidden beacons.
- Expedition: a run across fourteen stations with one ship, a card after every flight, different every time.
- The campaign for two, an arcade mode for one or two, a boss rush with the fourteen great bosses.
- A daily survival run, New Game+, practice for every boss and mission you have reached.
- Seven difficulties.
- Replays, achievements and statistics, a play log.
- Score chains and grazes, a weekly flight with house rules, the ghost of your best daily or weekly flight.
- A flight school; the archive of every enemy met, a music room and paints for your ship.
- An epilogue episode after the credits, medals, challenge codes for friends, a photo mode and a wave editor.
- Accessibility: bullet contrast and colour-blind palettes, game speed, auto-bomb, reduced flashes, text size,
  rebindable keys and buttons, mouse control.
- Speaker portraits and voiced radio calls; music in layers that follows the fight.
- Graphics quality settings and a benchmark mode; frame-rate limits from 30 to 144.
- Mods: a `mods` folder beside the game.
- English and German.
- Free and open source (AGPL-3.0): https://github.com/reneweller-coding/ZenithLancer

### System requirements

| | Minimum | Recommended |
|---|---|---|
| OS | Windows 10 64-bit; Linux x86-64 with glibc 2.35 or newer (Ubuntu 22.04, Fedora 36, SteamOS 3) | Windows 11; a current Linux |
| Processor | x86-64, two cores at 2 GHz **(check)** | four cores **(check)** |
| Memory | 4 GB RAM **(check)** | 8 GB RAM |
| Graphics | OpenGL 3.3: Intel HD Graphics 5000, GeForce GTX 600, Radeon HD 7000 or newer **(check)** | GeForce GTX 1050, Radeon RX 560, Intel Iris Xe or newer **(check)** |
| Storage | 300 MB (the game 170 MB, its saves and replays) | 300 MB |
| Input | keyboard, mouse or gamepad | a gamepad |

The program is not code-signed: Windows' SmartScreen may warn once ("More info", "Run anyway"). On Linux it links its
C++ runtime statically and loads OpenGL and X11 (or XWayland) at run time.

### Steam Deck

- **Input:** plays entirely with the Deck's controls (controller template "Gamepad"); the menus show the pad's buttons
  once the pad is in use; every action can be rebound; the name for the best scores is entered with the pad, no
  on-screen keyboard is needed.
- **Seamlessness:** the native Linux build, no launcher, no account, no network; saves in
  `~/.local/share/ZenithLancer`.
- **Display:** recognises the Deck and starts in full screen at 1280 x 800 (16:10), with the text a size larger; the
  text size can be changed in the options.
- **System support:** runs natively on SteamOS through XWayland; a graphics quality setting, a benchmark mode and
  frame-rate limits (30, 40, 60) for battery life. Measured on a Deck
  (23.12.2026, `--bench grounds`): every ground above 120 frames a second in Balanced, above 85 in Quality.

### Controls

| | Keyboard | Gamepad / Steam Deck |
|---|---|---|
| Fly | Arrows or W A S D | left stick, d-pad |
| Fire | Space, J | A or RT |
| Slow (precise) | Shift, K | LB or LT |
| Switch the rear gun | X, L | B or RB |
| Special weapon | C, I | X or Y |
| Pause | Esc, P | Start |
| Full screen | F11 or Alt+Enter | |
| Screenshot | F12 | |

With mouse control the ship follows the pointer: the left button fires, the right one switches the rear gun, the
middle one fires the special. Every key and button can be changed in the options.

### itch.io metadata

- Kind: downloadable; release status: released; classification: games.
- Genre: Shooter. Tags: shoot-em-up, vertical-scroller, bullet-hell, sci-fi, space, arcade, local-co-op, upgrades,
  boss-rush, open-source.
- Platforms: Windows, Linux. Uploads: `ZenithLancer-<version>-windows-x64.zip` (Windows),
  `ZenithLancer-<version>-linux-x86_64.tar.gz` (Linux).
- Languages: English, German. Inputs: keyboard, mouse, Xbox controller, gamepad (any), Steam Deck.
- Accessibility: colour-blind friendly, configurable controls, high contrast, adjustable difficulty, subtitles (the
  radio calls are written as well as spoken).
- Multiplayer: local co-op, local multiplayer; players: 1-2. Average session: a few minutes (a mission takes two to
  four).
- Source code: https://github.com/reneweller-coding/ZenithLancer (AGPL-3.0).

---

## Deutsch

### Name und Untertitel

**Zenith Lancer** – ein senkrechter Shooter mit Werkstatt zwischen den Einsätzen.

### Kurzbeschreibung (Steam: höchstens 300 Zeichen)

Ein senkrechter Shooter mit Werkstatt zwischen den Einsätzen: 72 Missionen in fünf Episoden und einem Nachspiel, Front- und Heckkanonen
mit elf Stufen, Begleiter, Schilde und Spezialwaffen, Geheimmissionen und Logkristalle. Koop zu zweit, Arcade,
Bossjagd und tägliches Überleben. Frei und quelloffen.

### Ausführliche Beschreibung

Das Solenne-System im 27. Jahrhundert. Ein Terraforming-Schwarm, das Tessellat, hat begonnen, alles in sein Gitter zu
"optimieren": Schiffe, Städte, Gebirge. Jetzt baut es eine Krone um die Sonne. Die Testpilotin Nadia Vey entkommt dem
Fall der Zenit-Station im Prototyp Lancer, mit dessen trockenem Bordverstand ORRIN und einem Schmuggler, dessen
Schiffsbasar ihr von Welt zu Welt folgt.

Zenith Lancer ist ein senkrecht scrollender Shooter in der Tradition der großen PC-Shooter der Neunziger. Zwischen den
Einsätzen wird gekauft, verkauft und aufgerüstet: Rümpfe, Front- und Heckkanonen mit elf Leistungsstufen, zwei
Begleiter, Generatoren, Schilde und Spezialwaffen. Der Generator speist alles, eine starke Kanone braucht also einen
starken Generator. In den Einsätzen liegen Logkristalle, die die Welt in kleinen menschlichen Stücken erzählen,
Baupläne für seltene Ausrüstung und versteckte Peilsignale, die geheime Kurse öffnen.

Fünf Episoden führen durch die Gießereien einer Vulkanwelt, die schwimmenden Städte und Sturmgürtel einer Ozeanwelt,
die Wrackflotten eines Asteroidengürtels, einen Dschungelmond, dessen Biosphäre denken kann, und zuletzt in die Korona
der Sonne. Sechzig Missionen, Abzweigungen, Bosse, die Stück für Stück zerfallen.

Die Kampagne allein oder zu zweit am selben Bildschirm, Arcade für einen oder zwei, alle großen Bosse in der Bossjagd,
oder die Frage, wie lange man im täglichen Überlebenslauf durchhält. Sieben Schwierigkeitsgrade, von Kadett bis zum
verborgenen Zenit; New Game+, wenn die Kampagne geschafft ist.

Frei und quelloffen unter der AGPL-3.0, auf Deutsch und Englisch, für Windows, Linux und das Steam Deck.

### Merkmale

- Eine Kampagne aus fünf Episoden und einem Nachspiel, 72 Missionen, mit Abzweigungen, Geheimmissionen und einem Ende.
- Rund zweihundert Böden, die im Flug ineinander übergehen, mit Wahrzeichen, Wetter und großen Schiffen darunter.
- Ein Boden voller Ziele, 26–30 Arten je Boden: Gebäude, Bohrinseln, Kuppeln, Kristallnadeln, Geschütze, Startrampen.
- Eine Werkstatt: 10 Rümpfe, 24 Front- und 14 Heckkanonen mit elf Leistungsstufen, 22 Begleiter, Generatoren, Schilde
  und Spezialwaffen.
- Logkristalle, Baupläne für seltene Ausrüstung, versteckte Peilsignale.
- Expedition: ein Lauf über vierzehn Stationen mit einem Schiff, nach jedem Flug eine Karte, jedes Mal anders.
- Die Kampagne zu zweit, Arcade für einen oder zwei, die Bossjagd mit den vierzehn großen Bossen.
- Tägliches Überleben, New Game+, Training für jeden erreichten Boss und jede erreichte Mission.
- Sieben Schwierigkeitsgrade.
- Wiederholungen, Erfolge und Statistiken, ein Spielprotokoll.
- Punkteketten und Streifschüsse, ein Wochenflug mit Sonderregeln, der Geist des besten Tages- oder Wochenflugs.
- Eine Flugschule; das Archiv aller getroffenen Gegner, ein Musikzimmer und Lackierungen fürs Schiff.
- Ein Nachspiel nach dem Abspann, Medaillen, Herausforderungscodes für Freunde, ein Fotomodus und ein Wellen-Editor.
- Barrierefreiheit: Kugelkontrast und Farbpaletten für Farbfehlsichtige, Spieltempo, automatische Bombe, weniger
  Blitze, Textgröße, frei belegbare Tasten und Knöpfe, Maussteuerung.
- Porträts der Sprecher und gesprochene Funksprüche; Musik in Schichten, die dem Kampf folgt.
- Grafikqualität in Stufen und ein Benchmark; Bildraten von 30 bis 144.
- Mods: ein Ordner `mods` neben dem Spiel.
- Deutsch und Englisch.
- Frei und quelloffen (AGPL-3.0): https://github.com/reneweller-coding/ZenithLancer

### Systemanforderungen

| | Mindestens | Empfohlen |
|---|---|---|
| Betriebssystem | Windows 10 64 Bit; Linux x86-64 mit glibc 2.35 oder neuer (Ubuntu 22.04, Fedora 36, SteamOS 3) | Windows 11; ein aktuelles Linux |
| Prozessor | x86-64, zwei Kerne mit 2 GHz **(prüfen)** | vier Kerne **(prüfen)** |
| Arbeitsspeicher | 4 GB **(prüfen)** | 8 GB |
| Grafik | OpenGL 3.3: Intel HD Graphics 5000, GeForce GTX 600, Radeon HD 7000 oder neuer **(prüfen)** | GeForce GTX 1050, Radeon RX 560, Intel Iris Xe oder neuer **(prüfen)** |
| Speicherplatz | 300 MB (das Spiel 170 MB, Spielstände und Wiederholungen) | 300 MB |
| Eingabe | Tastatur, Maus oder Gamepad | ein Gamepad |

Das Programm ist nicht signiert: SmartScreen warnt unter Umständen einmal ("Weitere Informationen", "Trotzdem
ausführen"). Unter Linux bringt es seine C++-Laufzeit mit und lädt OpenGL und X11 (oder XWayland) beim Start.

### Steam Deck

- **Eingabe:** spielt sich ganz mit den Deck-Knöpfen (Steuerungsvorlage "Gamepad"); die Menüs zeigen die Knöpfe des
  Pads, sobald es benutzt wird; jede Aktion lässt sich neu belegen; der Name für die Bestenliste wird mit dem Pad
  eingegeben, eine Bildschirmtastatur braucht es nicht.
- **Nahtlos:** der eigene Linux-Build, kein Launcher, kein Konto, kein Netz; Speicherstände in
  `~/.local/share/ZenithLancer`.
- **Anzeige:** erkennt das Deck und startet im Vollbild mit 1280 x 800 (16:10), die Schrift eine Stufe größer; die
  Textgröße lässt sich in den Optionen ändern.
- **Systemunterstützung:** läuft nativ unter SteamOS über XWayland; Grafikqualität in Stufen, ein Benchmark und
  Bildratengrenzen (30, 40, 60) für den Akku. Auf einem Deck
  gemessen (23.12.2026, `--bench grounds`): jeder Boden über 120 Bilder je Sekunde in Ausgewogen, über 85 in Qualität.

### Steuerung

| | Tastatur | Gamepad / Steam Deck |
|---|---|---|
| Fliegen | Pfeile oder W A S D | linker Stick, Steuerkreuz |
| Feuer | Leertaste, J | A oder RT |
| Langsam (präzise) | Umschalt, K | LB oder LT |
| Heckwaffe umschalten | X, L | B oder RB |
| Spezialwaffe | C, I | X oder Y |
| Pause | Esc, P | Start |
| Vollbild | F11 oder Alt+Eingabe | |
| Bildschirmfoto | F12 | |

Mit der Maussteuerung folgt das Schiff dem Mauszeiger: die linke Taste feuert, die rechte schaltet die Heckwaffe um,
die mittlere löst die Spezialwaffe aus. Alle Tasten und Knöpfe lassen sich in den Optionen ändern.
