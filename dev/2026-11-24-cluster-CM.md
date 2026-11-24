# Cluster CM: the command headers (2026-11-24)

Off master c96132b08. Measurement: scratch/cm/measure.py (reach = every src file that includes, transitively by
basename, Command.h, CommandPool.h, SubAction.h, CDataArrays.h, CSCommandHandler.h or SubActionPool.h, plus every changed
file; this tree against `git archive c96132b08` checked the same way, 10 parallel jobs): 114 units, MATCH master 161,
branch 160 of 162, every unit compiles, 1 function better (CSCommandHandler::GetMovementMode 0x00745250 now matches),
2 left (below).

## SubAction.h: done

Its private Gff4::BlockRef is gone (includes Gff4/BlockRef.h); SubAction::Write takes the real GetStructField (a BlockRef
by value). Its private CDataArrays moved to the new header below. 46 units, nothing lost.

## Command.h: done except CResGFF

- Private Gff4::BlockRef and Gff4::RootedFile are gone. Command.h includes Gff4/BlockRef.h; RootedFile/Template are
  forward-declared (the units that build templates, Command.cpp and the save-template units, include Gff4/RootedFile.h
  and Gff4/Template.h themselves, so the real STL no longer comes in through Command.h for every includer).
- Its private CDataArrays moved out (next section). Command::Equals-style call: `NotEquals` returns int (0x007420A0
  tests eax, not al).
- LEFT: its private CResGFF (six members Command::Write/Read use). Eight other headers/units each define their own
  CResGFF (CExoGFF.h, CResARE.h, CResIFO.h, CResLST.h, ~60 unit views); one real header is the Resources agent's job.
  LoadGameDefinedStructure (0x00652A60) keeps `#define CResGFF CResGFFBase` around its Command.h include for its derived
  view until then.

## include/CDataArrays.h: new, the one declaration

Command.h and SubAction.h each had a partial private copy and ~150 units define their own views. Evidence:
- structs.csv: vftable +0x00 (0x00B5951C), integers +4, floats +8, flags +0xC, objects +0x10, strings +0x14, vectors
  +0x18, quaternions +0x1C, sizeof 0x20 (constructor 0x00A59E10 zeroes +4..+0x1C).
- vftable read from the exe: slot 0 0x00A5B480 (deleting destructor of ~CDataArrays 0x00A5B3B0), slot 1 0x00A5A3A0 =
  Equals, slot 2 0x00A59E30 = NotEquals (it calls Equals). Command.h called slot 1 `unk4`.
- Members: copy constructor 0x00A5B4A0, GetInteger/GetFloat/GetFlag/GetObject 0x00A5A220/50/80/B0, GetString 0x00A5A2E0,
  GetVector 0x00A59F10, SetInteger/SetFloat/SetFlag/SetObject/SetString 0x00A5B710/7D0/890/950/A10, SetVector
  0x00A5A9B0, ReadFromSave 0x00A5BAD0, WriteToSave 0x00A5AA60, DefineSaveStruct 0x00A5C6D0 (signatures from the exe's own
  CDataArrays units and ghidra_fixes `signature` rows). GetString returns void* (a std::wstring* in ghidra; the units
  cast), GetVector returns Math::Vector4f*.
- wingdi.h renames GetObject to GetObjectA: the header #undefs it, as does CSCommandHandler.h after <windows.h>;
  two ItemPossessor.h units do it themselves.
- Units that derived a view from the old 4-byte CDataArrays dropped their `pad[0x1c]` (ShotPending 0x007A6490).
- NOT DONE: CGameEffect.h (agent GO2) still has its own `class CDataArrays` and `CGameEffect : public CDataArrays`, so
  SETACTIVE 0x006618B0 and SETOBJECTACTIVE 0x006D67A0 keep `#define CDataArrays CommandDataArrays` around Command.h until
  CGameEffect.h includes include/CDataArrays.h (that is one include line plus deleting its class; GO2 owns it).
  Fly 0x007A2B60 keeps its own `#define CDataArrays EffectDataArrays` around EffectsHolder.h for the same reason.

## CommandPool.h: done

Private std::vector<void*>/<unsigned int> specialisations (vector with `int pad0`, first/last/end) and private
ECBase::ECDynArray are gone: blocks and records are real ECBase::ECDynArray (structs.csv: records ECDynArray<void*>, built
by 0x005D27A0 like SubActionPool). Includes Command.h plainly; the push_macro / `#define vector` / `#define Command`
scaffolding is gone from the header and from 49 includers.
- CommandPool.cpp now uses the real ECDynArray (GetOrDefault, At, RawFirst, Count, IndexOf) and the out-of-line
  specialisations the exe has (vector<void*>::push_back 0x006F1340, vector<unsigned int>::size 0x0067D390,
  vector<Command*>::resize 0x0063D330); all ten functions MATCH.
- ReleaseCommand 0x0066E3A0 is a __thiscall member (callers load an unrelated receiver into ecx: 0x0066E9D0 `mov ecx,
  [esp+0x20]`; the body ignores it and reads [esp+4], tail-jumps to Release(void*)). The header declared it `static
  __stdcall` and 18 callers cast `&CommandPool::ReleaseCommand` to a __thiscall function pointer; now a plain member and
  the callers call it.

## CSCommandHandler.h (includes CommandPool.h): done except one function

Its private `namespace std { template<class T> class vector }` (first/last/end/fill_one/finish) and the push_macro of
`vector`/`CommandPool` are gone; movingCommandTypes is ECDynArray<unsigned int> (+0x5C). GetMovementMode now matches.
- LEFT: CSCommandHandler::Initialize 0x00747480. The bytes are identical (0 differ) with ECDynArray<unsigned int>
  locals for the combat table's columns, but the checker reports eight reference problems: the exe's three column
  vectors are built by 0x0040D610, a different function from the 0x005D27A0 the constructor builds movingCommandTypes
  with, and the inline push_backs call insert 0x004AC010, while the out-of-line vector<unsigned int>::push_back calls
  0x006F1160. With one element type for both the symbols collapse. Tried: std::vector<unsigned long> columns with an
  explicit constructor specialisation (right symbols, but the `const unsigned long&` temporary costs one stack slot:
  1757 bytes vs 1716), a union of the two element types, literals everywhere. The old file matched through the private
  std::vector's by-reference helper. What retires it: knowing the true element types (the 0x0040D610 constructor is a
  std::vector of a 4-byte type other than unsigned int and pointer types).

## Includers

49 units moved off the renaming scaffolding (`#define Command/vector/CommandPool/CDataArrays/GetInteger/BlockRef/...`
around the four includes), by script (scratch/cm/norm.py, norm2.py) and by hand where the unit's own view blocked:
- BlockRef units on the real signatures: LoadFromStruct 0x00698ED0 (the readers' by-value temporaries are
  `&Quaternion()` compiler temporaries: a named local or `Vector4()` changes the frame), CurrentActionQueue::Write
  0x00745110 (a `BlockRef element(0,0,TypeWord(0))` assigned in the loop), ReadFromSaveFixedList 0x007053D0 and ReadFromSave
  0x00705E90 (private Gff4::GenericRef stays; it has no header).
- LEFT: ReadFromSave 0x00705E90: 6 bytes differ (score 10): `unsigned char type` and the float `f` sit one slot apart
  from the exe (0x1F vs 0x17, 0x18 vs 0x1C); the default of GetStringById is the address of a null wchar_t* temporary in
  the exe (the real header's `const ECString&` takes it through a reinterpreted temporary, `AsString`).
- The `std::pair<iterator,bool>` stand-ins in ClearAllCommands / RemoveCommand / RemoveCommandByIndex became the real
  `std::pair<int[2], bool>` with `template<> pair<int[2],bool>::pair();` (the exe calls the constructor, 0x005389F0).
- AIMaster 0x0064AF50 / 0x0064B2E0: their `namespace std { class wstring }` is ECBase::ECString (the member is the
  engine string: ~ECString out of line matches 181 bytes; std::wstring inlines _Tidy).
- GetVector/GetString callers cast to the units' own Vector3/wstring views.

## Names

None to send. Evidence-only observations for the library's keeper (exe instructions): CDataArrays slots 1/2 are Equals /
NotEquals (vftable 0x00B5951C reads 0x00A5A3A0, 0x00A59E30); CommandPool::ReleaseCommand 0x0066E3A0 is __thiscall (callers
set ecx; callee `ret 4`, ecx unused).

## Remaining private views in the reach

CResGFF in Command.h (above); Conjure's derived CDataArrays view is gone; the two CGameEffect.h-blocked units and Fly
keep one `#define CDataArrays` each (pre-existing, blocked on GO2's header).
