# Header cluster CA: InputModes.h, NamedWStringMap.h, Input/DeviceStates.h (2026-11-24)

Moved together because the same units include them (wave W3's finding). Measured over the whole transitive reach of
every header changed (72 units, 105 functions) against master 68480f2c0 (this fork's own check; the full check of
952b2da8f for units it did not cover).

| | MATCH | name-only (0 bytes differ) | bytes differ | not compiling |
|---|---:|---:|---:|---:|
| baseline | 60 | 44 | 0 | 0 |
| now | 72 | 33 | 0 | 1 unit (CollectMessages) |

16 functions that matched on master now differ only in the library's names for map members (every byte identical).
They match again once addr-lib-agent applies the renames below. The one unit that no longer compiles is
`InputMapper::CollectMessages` 0x0087C950 (was name-only): see "Kept".

## What the exe shows: the engine's keyed maps

`NamedWStringMap` was this project's name for an instance of the engine template the library calls `WStringMap<T>`
(`include/WStringMap.h`): a `std::map<ECString, T>` at +0, a key string at +0xC, the default value at +0x28.
- `WStringMap<void*>` (0x2C): PlatformWin32's cursors, InputModes' pushed groups, the console, PhysicsScene,
  FrameBufferEffect, InputNameTable, Gff4::File; constructor 0x004F6EB0 (one body for all of them; a ctor with EH is
  never folded across types, so they share one T), Insert 0x004601F0.
- `InputModeGroup::TextSet` (the library's name) is `WStringMap<unsigned char>`: constructor 0x0088F9A0, copy
  constructor 0x0088F930, Insert 0x0088F5A0 (the flag is copied as a byte, no bool conversion).
- `InputModes::GroupByName` (the library's name) is `WStringMap<InputModeGroup>` (0xB0): constructor 0x00890E50,
  destructor 0x00890F00, Insert 0x00890930.
- The destructor 0x00461370 destroys the +0xC string first, then the tree: it is a WStringMap destructor (called by
  ~InputModeGroup for its TextSets and by the owners of the pointer maps), not `std::map::~map`.
- `UIntMap<T>` (name INFERRED, no function of its own): the same shape keyed by an unsigned int (0x14 bytes for a
  bool or int value). InputModeGroup's two input sets (`UIntMap<bool>`) and the console's two trees (`UIntMap<int>`).
- Both maps' `operator=` are inline with the self check around the whole copy (InputModeGroup::operator= 0x0088FA20).
- InputModes' `FindName` 0x0088ECA0 and `GroupAt` 0x008909D0 are the map's out-of-line `find` and `operator[]`
  (`src/ThirdParty_STL/0x0088ECA0_std_map_find.cpp`, explicit instantiations; both MATCH).

Callers' idioms that matched:
- InputModeGroup's `AllowsText`/`BarsText`/`BarsInput` return int; InputModes reads them as a byte
  (`(unsigned char)group->AllowsText(text)`), as the exe tests `al`.
- Input mode names reach InputModes as the caller's temporaries through file-local `__forceinline` helpers taking
  `const ECString&` (no /GS buffer cookie; the temporary is built before the slot store), per AGENTS.md's string rules.
  A named `ECString` local, or one bound to a `const ECString&`, gets the cookie.
- `Group(name)` returns the group (`InputModeGroup&`): the old `reinterpret_cast` member-pointer calls are gone.

## Names for addr-lib-agent (each checked in the exe or by the compiled bytes)

| Address | Library name now | Proposed | Evidence |
|---|---|---|---|
| 0x0088ECA0 | InputModes::FindName | std::map<std::wstring,InputModeGroup>::find (std::_Tree<...>::find) | explicit instantiation of std::map<ECString,InputModeGroup> compiles to it byte for byte; only InputModes calls it, ecx = &groupByName.map |
| 0x008909D0 | InputModes::GroupAt | std::map<std::wstring,InputModeGroup>::operator[] | same; lower_bound, compare, insert at the hint 0x00890300 |
| 0x00890E50 | InputModes::GroupByName::GroupByName | WStringMap<InputModeGroup>::WStringMap | same body as WStringMap<void*>::WStringMap 0x005B8710 with a 0x88-byte default |
| 0x00890F00 | InputModes::GroupByName::~GroupByName | WStringMap<InputModeGroup>::~WStringMap | |
| 0x00890930 | std::map<std::wstring,InputModeGroup>::insert | WStringMap<InputModeGroup>::Insert | pair(key, value), insert, .second, ret 8; DefineGroup 0x00890AE0 calls it |
| 0x004F6EB0 | NamedWStringMap::NamedWStringMap | WStringMap<void*>::WStringMap | same body as 0x005B8710 |
| 0x00461370 | std::map<std::wstring,void *>::~map | WStringMap<?>::~WStringMap | destroys the +0xC string, then erases the tree and frees the head; ~InputModeGroup calls it for its WStringMap<unsigned char> members |
| 0x004601F0 | std::map<std::wstring,unsigned int>::insert | WStringMap<void*>::Insert | PlatformWin32::LoadCursorFile 0x00415740 |
| 0x0088F5A0 | InputModeGroup::TextSet::Insert | WStringMap<unsigned char>::Insert | |
| 0x0088F930 | InputModeGroup::TextSet::TextSet(const InputModeGroup::TextSet&) | WStringMap<unsigned char>::WStringMap(const WStringMap&) | |
| 0x0088F9A0 | InputModeGroup::TextSet::TextSet | WStringMap<unsigned char>::WStringMap | |
| 0x006003E0 | (unnamed) | WStringMap<?>::GetOrDefault (INFERRED) | find(key): the node's value (+0x28) or the default at this+0x28; 17 callers |
| 0x0088F630 | std::map<unsigned int,unsigned int>::map(const std::map&) | std::_Tree<std::_Tmap_traits<unsigned int,bool>>::_Tree(const _Tree&) | VC8's map has no copy constructor of its own; the compiled copy calls _Tree's |
| 0x0088F6C0 | std::map<std::wstring,bool>::map(const std::map&) | std::_Tree<std::_Tmap_traits<std::wstring,unsigned char>>::_Tree(const _Tree&) | same |
| 0x0088E9B0 | std::map<std::wstring,InputModeGroup>::_Buyheadnode | std::_Tree<...>::_Buynode | VC8's name for the head-node allocator (xtree `_Nodeptr _Buynode()`) |

## Kept, by cause

- **Input/DeviceStates.h:** not moved. Its `std::list<int>` base is not a std::list: it is a list (allocator, head,
  size) followed by a 16-byte value (`InitEvents(Quad)`); it needs the engine's list container settled from the exe
  (W3's finding), and its includers (PlatformWin32 HoldCursor, ReleaseCursor, SetCursorClientPosition, QueueKeyEvent,
  DeviceStates.cpp, the Input::IsDown family) rename `ECInput` around it.
- **InputMapper::CollectMessages 0x0087C950: no longer compiles (was name-only).** It defines its own `std::pair`,
  `std::list`, `std::vector` and an `ECList`, and `InputMapper/Entry.h` (7 includers, the whole InputMapper cluster)
  carries a private `std::wstring`; with InputModes.h on the real std those collide. The fix is the InputMapper
  cluster: Entry.h's text as ECBase::ECString, the real ECList/ECDynArray, the real pair (its default constructor
  out of line, 0x005389F0, as an explicit specialization).
- **NamedWStringMap.h** stays as `typedef WStringMap<void*> NamedWStringMap;` only for
  src/Resources/0x00A2C3C0_Gff4_File_File.cpp (wave W1's); remove it when that file includes WStringMap.h.
- **PhysicsScene 0x0082DA80** compiles on the real WStringMap (its duplicate std::allocator/less/binary_function
  definitions are gone) but keeps its private vector/list/set/hash_map (its ECDynArray names stay name-only).
- **Online::TextTable** has no header; the two copies (Input/InputNameTable.h, the console constructor) take ECString.
- **WStringMap<void*>::GetOrDefault 0x006003E0** not defined: the plain find/compare form schedules the iterator loads
  differently (score 74); not needed by any unit.

## Edits outside the three headers

- New: include/WStringMap.h, src/Core/WStringMap.cpp (was src/Rendering/NamedWStringMap.cpp),
  src/Input/0x00890930_WStringMap_Insert.cpp, src/ThirdParty_STL/0x0088ECA0_std_map_find.cpp.
- Rewritten on the real types: include/InputModeGroup.h (+ InputModeGroup/TextSet.h), include/Input/InputNameTable.h,
  src/Input/InputModeGroup.cpp, TextSet.cpp, InputModes.cpp, the GroupByName files, src/GUI/InputNameTable.cpp.
- W1-owned units edited minimally because InputModes.h changed under them:
  src/GameModes/0x0076E0F0_GameModeDead_Enter.cpp (its renamed-std include unwrapped; the call passes the string by
  reference; now MATCH). src/Resources/0x00A2C3C0_Gff4_File_File.cpp is untouched (it uses the alias).

## Second pass: the InputMapper units (after master 8ee944e19)

Over CA's reach plus InputMapper/Entry.h, KeyWord.h and ECInput/Event.h (79 units): MATCH 69 -> 101, name-only
46 -> 16, nothing byte-differing, every unit compiling.
- Entry.h's text is ECBase::ECString. CollectMessages 0x0087C950 and IsKeyValidForEntry 0x0087B970 MATCH on the real
  InputModes, ECString and ECDynArray<Entry> (the cursor pair's default constructor 0x005389F0 out of line as an
  explicit specialization). SetMappingValue and Dispatch stay as on master (name-only): on ECDynArray<Entry>
  SetMappingValue loads the index one instruction early (score 9; GetOrDefault takes it by value).
- Still private in the units: the InputMapper class itself (about 14 copies; the library has it as a class with a
  constructor, 0x0087D280) and their std::list/map/vector blocks: the next step is an InputMapper class header.
- NamedWStringMap.h is removed (Gff4::File uses WStringMap<void*>).
- Two copy constructors (InputModeGroup 0x0088FB30, TextSet 0x0088F930) differ only in the name of the maps' copy:
  our compile calls std::_Tree's copy constructor, the library names the same bytes std::map's implicit copy
  constructor (0x0088F630, 0x0088F6C0). Declaring an explicit specialization of the implicit copy constructor makes
  VC8 fail with an internal compiler error (C1001), so it stays.

### The two pointer-map instantiations (0x004F6EB0 and 0x005B8710)

- Different instantiations, for certain: their unwind actions destroy the map through different functions
  (0x00460330 and 0x005B8650 -> erase 0x00460120 / 0x005B7F20 -> erase(iterator) 0x0045FDE0 / 0x005B7C50). Those are
  byte-identical, unfolded copies: separate COMDATs, so separately mangled types.
- 0x004F6EB0's maps (PlatformWin32's cursors, InputModes' pushed groups, Console, PhysicsScene, FrameBufferEffect,
  InputNameTable, Gff4::File, InputNames) are read through operator[] 0x0051FE10. Most of its 11 callers store
  integers: InputNameTable::GetId's ids, InputNames::Register/WordOf's words, PhysicsScene's and PhysicsActor's
  material indices. FrameBufferEffect (resource pointers) and InputModes::Push (group pointers) store pointers, and
  the library already keys a tree helper of this family 0x004F6B20 as std::map<std::wstring,unsigned int>.
- 0x005B8710's maps (SoundProjectMap, SoundManager, CContentRenderer_FMOD, CCModule's area lists, RIMTree, AnimBase)
  hold object pointers: RIMTree children, AnimBase tree records, sound sets (WStringMap<?>::Find 0x005B8060), and
  WStringMap<?>::ClearAndDeleteValues 0x005B7BC0 calls a function through each value.
- So the evidence points to 0x004F6EB0 = WStringMap<unsigned int> and 0x005B8710 = WStringMap<pointer>
  (the library's <void*>). Not decisive: no instruction distinguishes an unsigned int from a pointer value. Our code
  keeps WStringMap<void*> for 0x004F6EB0's maps until that is settled.
