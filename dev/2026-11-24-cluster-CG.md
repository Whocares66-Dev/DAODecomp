# Cluster CG: one real Gff4/BlockRef.h (2026-11-24)

Before: `Gff4::BlockRef` was defined in 187 places (5 headers, 182 src files), each copy with its own members,
field names and guessed signatures. After: one header, `include/Gff4/BlockRef.h`; 75 copies left (3 headers, 72 src
files), each kept with a measured reason below. Every touched file and every includer of a changed header (316 files,
452 functions) measures 436 MATCH before and after, none worse; no class definition, `namespace std` block or
renaming `#define` was added.

## The class, from the exe

- 12 bytes: `+0x0 Block* block`, `+0x4 unsigned int unk4` (the data's byte offset in the block), `+0x8 unsigned int
  offset` (the struct's type word; bit 30 marks a struct reference and is cleared in the ref). structs.csv has +0 and
  +8; GetStructField 0x004D9FC0 builds +4 as the field offset plus the parent's +4.
- All 59 members the library names are declared at their addresses. 58 are decompiled here, each in its own file;
  the header's signatures are the ones those files compile to the exe's bytes with (pointer parameters typed `void*`
  where the pointee isn't settled; that's the proven ABI). RemoveListElement 0x004DD810 is declared, not decompiled.
- Constructors: `BlockRef() {}` (users build refs in place and must not get zero stores: a zeroing default
  constructor made 22 users worse) and `BlockRef(Block*, unsigned int, TypeWord)` with the init list block, unk4,
  offset (GetStructField, GetStructListField, GetGenericListField). GetStructField's empty result is
  `BlockRef(0, 0, TypeWord(0))`, which compiles to its bytes; a helper function or explicit stores do not.
- `RefOut` (GetGenericRefField 0x004DA0C0, 8 bytes) and `Handle` (ResolveStruct, ResolveReference: block, unk4,
  typeWord) live in the header too.
- GetListElementString 0x0069BDE0 returns `ECBase::ECString`; its private `std::wstring` copy, with out-of-line
  constructor and destructor, was the engine string.

## Moved

| Commit | What |
|---|---|
| 8490de1df | the header; 56 of the 58 member files on it (58/58 MATCH) |
| 8fc219671 | the plain default constructor; 52 user files off their copies (field names mapped by offset) |
| 27c31a5c6 | HostilityRow.h and WorldDatabase/IdPool.h off their copies, with their 5 includers |
| (last) | 3 more users (GetFloat's default by reference) and this note |

## Kept, by cause

- Member files on their copy (2): GetStructListElement 0x004DB2E0 (its in-place construction stores unk4, block,
  offset in that order: a (Block*, int, unsigned) constructor the header can't also have) and GetReferenceField
  0x00643310 (its Handle holds a `TypeWord` member whose copy constructor shapes the code).
- Headers on their copy (3): CAIEvent.h, Command.h, SubAction.h. Their includers AIMaster::Load 0x0064AAD0 (macro-
  injects members and calls `ResolveStruct(out)`; on the by-value form it scores 18-188), CurrentActionQueue::Write
  0x00745110, the two ScriptVariableTable readers and CCObject::LoadFromStruct 0x00698ED0 (macro-injected by-value
  members) need per-function rewrites first. CAIEvent.cpp and SubAction.cpp already match on the real header when
  they move (`BlockRef sub = x.GetStructField(id)`), so they go with their headers.
- User files (66 tried, kept): 37 call a member in the other form (by value vs out pointer: GetStringById by value
  in 20 places, GetStructListField/Element by value, GetStructField with an out buffer, ResolveStruct(out)); 13 pass
  argument types the proven signature doesn't take (strings by reference, literals); 15 use raw int buffers, macro
  injections or the copy's layout (pad arrays, unions); 1 (CCPlayer::LoadFromSavegame) is worse on the header.
  Per file: scratch/cg/kept-causes.json in the cluster's worktree.
- Busy (cluster CR/CS): CCModule::WriteToSave, CCModule::CCModule, CSAreaList.cpp.

## The open question: which call form is the class's

Every getter that fills a struct can be declared by value or with an out pointer; the callee's bytes are the same,
the callers' are not, and our files use both. Counted over src: GetStringById 32 callers by value against 2 out
pointer (its own file matches only as out pointer: on by value the EH state store doubles, score 106);
GetStructListField 37 out against 9 by value; GetStructListElement 36 against 11; GetStructField 20 by value against
15 out; ResolveStruct 5 out against 2. One real class has one form per member, so the minority callers were written
another way. Settling each member's form (and rewriting the minority callers) is the remaining work, best done with
the class phase's per-function rewrites.

## Related

- Gff4::Block and Gff4::File have no header; each member file declares the few Block/File members it calls.
  RootedFile.h and FlatRef.h define two different `Gff4::File`s. RootedFile.h's private `std::vector` was not moved:
  it holds `Template`s and its users are the File/RootedFile classes, which belong with a Gff4::File header.
- For addr-lib: nothing new; every member address is already named Gff4::BlockRef::*.

## Second pass (cluster CG, CGameObject.h's legacy SmartData::Attribute)

### The class

`CGameObject.h` carries a legacy `SmartData::Attribute<T,A,B,C>` (class template parameters, `vf04`..`vf54`
placeholders, `int pad[3]`), used unless the real `SmartData/Attribute.h` was included first (it defines
`DAO_SMARTDATA_ATTRIBUTE_REAL`). The two agree with the exe:

- `CGameObject::CGameObject` 0x00A58240 builds the member at +4 with
  `Attribute<unsigned int,NoMemberLookup,InternalStorage,ObserverNotification>::Attribute` 0x004A9730
  (`lea edi,[esi+4]` 0x00A5826F, `call 0x004A9730` 0x00A58283), then calls slot 21 through the table
  (`mov edx,[edx+0x54]` 0x00A5828E, `call edx` 0x00A5829C) with the object id: the real class's `Set(T)`, the legacy
  `vf54`.
- Size: the real `Attribute<unsigned int>` is 0x10 bytes and `CGameObject` 0x18 with it (compile-time probe), the same
  as the legacy copy (vptr + `pad[3]`). The real header needs no new members for these users: `Get`, `Set` and the
  constructor/destructor are all it uses.

So the legacy copy is a view of the real class, not a different one; the obstacle is only what the real header drags
in.

### What moved

Of the 178 units that include `CGameObject.h`, 176 used the legacy view (found by an `#error` probe in the legacy
block). Every one was tried with `#include "SmartData/Attribute.h"` first (so the guard selects the real class):

- 83 compile and match exactly as on master: they now include the real header (89 functions, 89 MATCH, master 89).
  `CGameObject.cpp` also calls `Set` instead of `vf54`.
- 93 do not, and keep master's form. `CGameObject.h` itself keeps the legacy block until they move.

### Why the 93 can't move yet (first compile error of each)

| Units | Cause |
|---:|---|
| 29 | the unit's own fake `std::wstring`/`pair`/`vector` clashes with the real `<string>` / `<hash_map>` that the real header brings (`IAttribute.h` includes `<hash_map>` without using it; `ECString.h` brings `<string>`) |
| 27 | the unit declares its own SmartData `Attribute`/lookup/storage classes in the legacy (non-template-template) forms |
| 20 | the unit's own `class Stub` clashes with the one `IAttribute.h` defines. 807 files define a private `Stub` and 152 use `Stub::` without defining it, relying on whichever header has one: a `Stub` unification is its own cluster |
| 6 | own ECBase / Core / Messages copies |
| 10 | single causes (C3203, C2065, C2988, C2084, C2440, C2146) |
| 1 | compiles, but `CAmbientDialogManager::PlayLine` 0x006FE4A0 goes from MATCH to 1 |

The full list by cause: `scratch/cg/causes.txt` (ignored); regenerate with `scratch/cg/causes.py`.

A trial that also split the primary template into its own light header (IAttribute, NoMemberLookup, InternalStorage,
ObserverNotification only) and dropped `<hash_map>` from `IAttribute.h` recovered 27 of the then 95 failures; it was
reverted because `IAttribute.h` reaches 483 units directly and the Stub and private-SmartData causes remain.

### Next

1. A real `Stub` header (or moving `IAttribute.h`'s `Stub` out of it), measured over its whole reach: 20 units.
2. The 27 units with private legacy SmartData declarations: drop them onto the real headers.
3. The 29 fake-std units: rewrite on the real `<string>`/ECString (or drop `<hash_map>` from `IAttribute.h` first).
4. Then `CGameObject.h` includes `SmartData/Attribute.h` and the legacy block goes; the 83 added includes become
   redundant but stay correct.

No names for addr-lib.
