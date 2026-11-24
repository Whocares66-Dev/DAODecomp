# Cluster CG: CGameObject.h's legacy SmartData::Attribute (2026-11-24)

## The class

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

## What moved

Of the 178 units that include `CGameObject.h`, 176 used the legacy view (found by an `#error` probe in the legacy
block). Every one was tried with `#include "SmartData/Attribute.h"` first (so the guard selects the real class):

- 83 compile and match exactly as on master: they now include the real header (89 functions, 89 MATCH, master 89).
  `CGameObject.cpp` also calls `Set` instead of `vf54`.
- 93 do not, and keep master's form. `CGameObject.h` itself keeps the legacy block until they move.

## Why the 93 can't move yet (first compile error of each)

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

## Next

1. A real `Stub` header (or moving `IAttribute.h`'s `Stub` out of it), measured over its whole reach: 20 units.
2. The 27 units with private legacy SmartData declarations: drop them onto the real headers.
3. The 29 fake-std units: rewrite on the real `<string>`/ECString (or drop `<hash_map>` from `IAttribute.h` first).
4. Then `CGameObject.h` includes `SmartData/Attribute.h` and the legacy block goes; the 83 added includes become
   redundant but stay correct.

No names for addr-lib.
