# The four Map<int, LocString> statics per unit (2026-12-02, Claude Opus 5.5)

Branch claude/other-exe-locstr. Follows dev/2026-12-02-layout.md section 10 (the `MapWithDescriptor` chain).

## What they are

- 176 dynamic initialisers (0x00ACE100..0x00AD4450) each build a LocString in the argument area and call
  0x00411280 with ecx = a static: four per object, 44 objects; atexit thunks `mov ecx, static; jmp 0x00411340`.
- 0x00411280 is `Map<int, LocString>::Map(V value) { defaultValue = value; }` out of line (not `__forceinline`):
  with LocString's six real members (commit "LocString: its six real members") the implicit operator= inlined into
  it is the exe's code, and a dynamic initialiser `static Map<int, LocString> m((LocString()));` compiles to the
  exe's initialiser exactly (tested in a scratch unit). With Map.h's current `__forceinline explicit Map(V)` the
  constructor is inlined into the initialiser instead.
- In the object of InputWord (0x00880570..0x0088E690: InputWord.cpp's functions, KeyRecordMap::Get 0x00880FF0 /
  Add 0x00881C70 and InputMapper::BuildKeyNames 0x00882680) the four are used: they are the key text tables
  (keyboard 0x00C3B654, mouse +0x38, axis +0x70, gamepad +0xA8; BuildKeyNames adds 139/12/2/36 entries,
  InputWord::ToDisplayText reads them). The key is signed (find 0x00880F10 uses jge/jl): Map<int, LocString>.
  In every other object they are unreferenced copies: a header defines them `static`.
- InputMapper::KeyRecord was LocString (now replaced). KeyRecordMap::Get is the shape of Map::GetOrDefault
  (`Tree::iterator found; found = entries.find(key); ...`, as HandleMap's in src/Core/Map.cpp) and Add is
  Map::Insert (MATCH as `template bool Map<int, LocString>::Insert(...)`); the address library still names them
  KeyRecordMap::Get/Add, so callers must use those names until it is renamed.

## Which header

Objects with the statics, mapped by their .bss neighbours (scratch tools: the referenced .bss addresses around each
group of four, attributed to tools/tu_map.py objects): EclipseGame, PlatformWin32, ScaleformManager, InputNameTable,
CClientOptions, the game modes (Controller, Pregame, Dialog, Cutscene, GameMode, Explore, Loading, Movie, GUI, CharGen,
PartyPicker, FlyCam, Dead, Combat, Fixed), TutorialControl, World, CCArea, CCCreature, CCPlaceable, PlayerSteering,
Store, InputMapper and the units after it, InputWord, InputModes, Input, GroupedInputMappings.
Over our include closures, `InputModes.h` (and InputModeGroup.h, which only it includes) is included by 22 units and
all 22 are such objects (GameModeFixed sits in tu_map's merged FlyCam/Dead object); no other header comes close in
precision (Input.h: 38 includers, 14 outside; InputMapper.h: 4 outside). InputModes.h is the header; the other ~22
objects reach it in the original through includes ours lack.

## Why the statics are not in yet

Tried on this branch (not committed): the four `static Map<int, LocString>` in InputModes.h with Map(V) made a plain
inline member. Two blockers, both in the InputWord object:
1. Our InputMapper.cpp holds BuildKeyNames, Get and Add (the InputWord object's tail) next to InputMapper's own
   object; its .bss mixes the two objects' data, so daocheck places the statics relative to InputMapper's and
   BuildKeyNames DIFFERS (relocations only). Fix: move that tail (Get, Add, BuildKeyNames, the four LocString
   globals, s_keyCodesByName, the same-TU helper bodies) into src/Input/InputWord.cpp, the exe's object.
2. VC8 orders a unit's .bss statics by name hash, not definition order: with our names InputWord.cpp lays them out
   trigger, mouse, keyboard, axis; the exe's InputWord object has keyboard, mouse, axis, gamepad (EclipseGame's:
   keyboard, gamepad, mouse, axis). ToDisplayText then DIFFERS on the three relocations. The original names are
   needed (or the order they give); renaming changes the order (a1..a4, s_*Texts tried).
Then InputModes.h gets the four statics, Map(V) loses `__forceinline` (all Map.h includers to re-verify), and
KeyRecordMap becomes Map<int, LocString> once the address library names 0x00880FF0/0x00881C70 as its members.
