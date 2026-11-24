# Cluster ST: one shared `Stub` (2026-11-24)

## What `Stub` is

The address library names about 210 tiny bodies `Stub::...`: getters (`GetDword_0x0`, `GetAddress_0xC`), setters,
constant returns, no-ops. The linker folded each across many classes, so the library has no class to put them in.
The original source called each through its own class; until those classes are known, callers reach them under
the library's name. Before this pass, 807 files declared their own `class Stub` with the few members they call.

## What changed

- **`include/Stub.h`:** one declaration of the members src uses (85, sorted by address). Each comes with its address
  and the start of its body in the exe.
  - **Signatures:** the most common declaration per member and parameter list, checked against the exe. A thiscall
    member pops 4 bytes per argument; a `static` one is only kept when the body doesn't read `ecx`.
  - **Overloads** are call shapes of one body, e.g. `NoOp_4(const char*)`, `(const wchar_t*)`, `(int)` and
    `(void*)` all go to 0x00455850 `ret 4`.
  - **Left out:**
    - the declarations the exe contradicts: `GetAddress_0xC(int)` and `GetByte_0xC(int)` (their bodies pop
      nothing), and the `static __stdcall` forms of `SetDword_0x54/0x20/0x1C/0x2c` and `SetByte_0x18` (their
      bodies read `ecx`);
    - declarations needing a file-private or forward-declared type (`Node`, `DevBuffer`, `std::pair`,
      `ECBase::ECString`, `Multithreading::Task`). A forward declaration of `ECBase::ECString` broke files whose
      `ECString` was their own type, or where an incomplete type changed overload resolution.
  - **The nested `Stub::TailCallVirtual` view** (from `SmartData/IAttribute.h`) moved here; `IAttribute.cpp` and two
    `Attribute::Set` files use it.
- **`SmartData/IAttribute.h`** includes `Stub.h` instead of its own class. That clash blocked CG's 20
  CGameObject users.
- **Pass 1, 480 files** (477 src, plus `ActionBarFloaty.h`, `AddInRecord.h` and `MapPathSearch.h`): their private
  class matched the shared declarations exactly. It was replaced by `#include "Stub.h"` in place.
- **Pass 2, 63 files:** their private class differed only in a return type. Each was tried on `Stub.h` and kept
  only where it compiles and every function scores as in master's result.

## Measured

- **Pass 1** (`scratch/st/measure.py`): 1066 units, every changed file plus the whole reach of `Stub.h`,
  `IAttribute.h` and the three headers (relative includes resolved), against an export of master 6fcbaa845:
  - 1125 of 1212 MATCH on both;
  - none worse, none better;
  - 1 no-compile on both (master's own).
- **Pass 2** (`scratch/st/pass2.py`): per file against the same export; no function worse.

## Kept (255 src files and 11 headers still define their own `Stub`), by cause

- **Return-type variant, 95 files:** 87 don't compile on the shared declaration, because a typed-pointer return
  (`LocString*`, `ECDynArray<unsigned int>*`, `Stub*`, ...) needs a cast at the call. The rest score differently
  (`bool`/`char` against `unsigned char` returns). Converting them means editing call sites, one file at a time.
- **About 95: not the library's class.** It's a private placeholder that happens to be named `Stub`: data members,
  virtual `unkN` slots, or inline bodies. Those are their own files' stand-ins, outside this pass.
- **17 declare members the library doesn't have:** `Stub()`, `FUN_...`, `GetEclipseGame`, ...
- **13 in other forks' files:**
  - the Material builder headers and units (MT2);
  - `Resources.h` (IM);
  - Gff4 `File`/`RootedFile` callers (GF2).
- **14 restored after the first measurement:** 12 declare `Stub` inside a namespace or class (`SmartData::Stub`,
  ...), and 2 use the dropped `ECString`/`Task` members.
- **About 24 more:** a `static`, `__stdcall` or `throw()` form, or a declaration the exe contradicts.

## Names

No disagreement with the library: every member Stub.h declares is at the library's address, and its argument bytes
agree with the body's `ret`. The disagreements found were in our private declarations (left out above).
