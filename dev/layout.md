# Layout: functions and data at the exe's addresses

Tools: `python tools/link/final_link.py --force --order {none,tu_map,tu_map+comdat}` writes `build/final/layout.json`,
`link-order.txt`, `link-order.json` and (for `tu_map+comdat`) `order.txt`; `python tools/link/layout.py [--map M]
[--manifest]` re-measures a map; `python tools/tu_map.py` writes `build/tu/map.json` (the original objects, by address
range). Run `tools/link/data_compare.py` first: the final link needs its `inferred_names.json`.

## 1. How the exe was laid out

VC8's linker orders `.text` by section group (`.text`, `.text$x` unwind funclets and EH handler stubs, `.text$yc` dynamic
initializers, `.text$yd` atexit destructors), inside a group by module (command-line objects first, then library members
in the order they are pulled), inside a module by section order. A COMDAT several modules define sits with the first
one. No `/ORDER` file was used. The exe's `.text` as modules:

| range | content |
|---|---|
| 0x00401000-0x0089B98F | engine objects with the third-party code built into the project: Scaleform pieces (0x416D60), Fesl (0x41CAD0-0x443E60), DirtySDK (0x443FC0), TinyXML (0x4B50F0), zlib (0x83AEC0), expat (0x852850), EZ LCD wrapper (0x8973E0) |
| 0x00451768 | the first linker import thunks (NETAPI32, VERSION) |
| 0x0089B990-0x008E0D86 | PhysX NXU, then libcpmt members |
| 0x008E0DCB-0x00908E51 | libcmt, then the lgLcd library |
| 0x009090A6-0x0090A560 | import thunks in descriptor order (fmod_event, fmodex, dinput8, d3dx9, d3d9, ws2_32, SpeedTreeRT) |
| 0x0090A570-0x009F3A00 | the GFx library |
| 0x009F4800-0x00A1C620 | libjpeg, FaceFX, Umbra thunks, DirtySDK LockerApi/ProfanityFilter, AMD, NVAPI |
| 0x00A1ECB0-0x00A6E98F | one more engine library (Pathfinding, AnimBase, CNetLayer, CVirtualMachine, CResGFF, ScriptDebugger, Renderer, Gff4), pulled after the middleware |
| 0x00A6E9A0-0x00ACE09C | `.text$x`: engine funclets, then LCD, NXU, FaceFX, then the late engine library's |
| 0x00ACE0C0 / 0x00AD51B0 | `.text$yc` initializers, `.text$yd` atexit destructors |

So the original link line had the engine objects first, the C++ and C runtime early (before the fmod import libraries),
the middleware libraries after them, and one more engine library at the end. Our link puts every object before every
library.

Data follows the same object order: for 93-99% of strings, wide strings, vftables, float constants, bss globals and
static guards, the object that first refers to an item rises with the item's address. Within an object the order is the
compiler's emission order, not the referring function's address.

## 2. Linking in the original order

The `none` order sorts objects by path. `tu_map` links our objects by the lowest annotated address of the original object
they belong to. `tu_map+comdat` adds an `/ORDER` file that lists external function COMDATs at their exe address (annotated
functions; names the matched code proves; names proven by identical code; the rest after the annotated function before
them in their object). Limits of `/ORDER`: static functions cannot be listed (handled below), and names longer than 2,047
characters crash link.exe 8.0 (LNK1000).

Measures (`layout.json`): functions at their exact exe address, functions in exe order (longest increasing run), functions
in runs of one displacement of 16 or more, and the first divergence. Exact addresses need every byte before them right;
the run measures say how much of the layout is already right. Linking by `tu_map` alone put about 9,400 functions in
order; `tu_map+comdat` puts about 24,500 in order and more than 21,000 in long runs.

Pieces of the final-link layout code (`tools/link/layout.py`, `linklib.py`, `libmembers.py`):

- **Library members at their exe place.** Each member of libcmt, libcpmt and the `third_party/built` libraries whose code
  the exe has is written out as an object and sorted by its exe address; its COMDATs go into the `/ORDER` file at theirs.
  A member is placed by comparing its `.text` with relocated fields masked against the exe's function starts in the
  library's range, plus the symbols the address table names like the member's. Identical code in several members (the
  four CRT entry variants, tiny stubs) goes to the member the address table names, else the first.
- **Annotated functions kept.** `/INCLUDE:__dao_<address>` for every annotated function an object defines, so
  `/OPT:REF` does not drop functions whose referrers are not ours (exe vftables, callers not decompiled). `--no-include`
  and `--no-members` turn these off.
- **ICF fold classes.** `/ORDER` never stops a fold; link.exe keeps a member of its own choosing (not the one `/ORDER`
  lists first) and the body goes where that member is listed, or to the unlisted tail (`dev/order-icf-audit.md`). So a
  fold class is listed whole or not at all, together at its lowest annotated address, else the verified proven address
  most of its members name, else its lowest proven one. Classes are computed like ICF: read-only COMDATs of equal size,
  characteristics, bytes and relocations, targets by their own class, to a fixed point.
- **Proven addresses.** `layout.known_addresses` takes names proven by matched calls with a strict majority; further
  rules prove names from unannotated code equal to the exe's (`known_from_code`), from the address library's name plus
  equal bytes (`known_by_name`), from the one exe function with our bytes and references (`known_by_bytes`), and from
  every identical pair `code_coverage.identical_names()` finds. `refute` drops a proven address when the code at it calls
  other addresses than its callees' proven ones. COMDATs nothing proves go after all proven ones, where they cost
  nothing.
- **Static functions.** An object with static `.text` COMDATs is linked as a copy (`build/final/orderable/`) whose static
  COMDAT symbols are external under unique names, so `/ORDER` can list them.
- **COMDAT copies.** link.exe keeps the first object's copy of a COMDAT. When a later object's copy has the exe's bytes,
  the objects before it give up theirs in their orderable copies.
- **Data bytes the layout proves.** `data_compare` writes the function addresses only the data proves (for example a
  throw info's copy constructor and destructor); `layout.known_addresses` uses them.

## 3. What moves the displacement between functions

Every change of displacement between two consecutive in-order annotated functions comes from code between them that our
link does not have in the same place:

- STL template instances the original objects emitted (the bulk, hundreds of KB): each original object emitted the
  instances its own container use needed; ours come from whichever of our objects uses them first, or nowhere because
  callers use declarations that hide the body.
- Library code between objects (CRT, NXU, expat, libjpeg, zlib, TinyXML): our rebuilt libraries differ in code from the
  originals, or the member is not placed.
- Annotated functions dropped by `/OPT:REF` (now kept with `/INCLUDE`).
- Compiler-generated code the original emitted: deleting destructors (`??_E` where the exe has `??_G`, or none), atexit
  destructors, adjustor thunks, implicit destructors.
- Small source functions: `Stub::` ICF folds and one-`jmp` forwarders (a body that tail-calls another function; under
  `/INCREMENTAL:NO` the linker writes no jump thunks, so a lone `jmp` is a source function), each one missing definition
  moving a whole run.
- Code of ours the exe lacks: out-of-line message destructors, STL instances not in the exe, header-inlining differences.
- Function extents that differ (`UnlockErfSource` is short by design; a few others).

## 4. Our files are not the original objects

`link-order.json` lists the original objects in exe order with the source files that hold their functions. Most original
objects are made of several of our files, and many of our files span several original objects; the spanning files are
mostly template and header-inline code annotated in one place (`ECDynArray.cpp`, `Attribute.cpp`,
`MessageFactoryRegistry.cpp`, `TemplateInstantiations.cpp`, `PointerArrayMemberIteratorImpl.cpp`). In the exe each of
those is a COMDAT emitted by its first user.

`/ORDER` cannot order data (strings, vftables, RTTI, globals keep our files' order) and cannot drop COMDAT copies our
files emit that the original object did not. Only restoring the original objects fixes those (`dev/translation-units.md`).
A generated per-object unity file would change code generation, because VC8's custom register conventions and inlining
decisions are per file.

## 5. Source-level causes found while moving the first divergence

Each of these was a difference in a source, found by following the first divergence:

- `std::bad_alloc` COMDATs: the first object (`DAThreadManager.cpp`, 0x00401000) emits four (constructor, destructor,
  scalar deleting destructor, copy constructor), from a `throw bad_alloc` in VC8's `_Allocate`.
- Calls through an out-of-line `std::string` member where the exe calls the `ECMemory::StringAllocator` string's
  (`ECString::ToUtf8` returned the wrong string type).
- One-instruction forwarders defined in the unit that does not define their target (`GetEclipseGame()` returns
  `EclipseGame::Get()`; `/O2` makes it a `jmp`).
- `Attribute<...>::GetText` (`return ECString();`) is an inline of `Attribute.h` emitted in `EclipseGame`'s object.
- `ECString::_Ptr_at_clamped` (the character at `min(offset, size)`) is defined out of line in `EclipseGame.cpp`
  (NONMATCHING, equivalent), so its callers keep their code; defining it in the header changes `Store::Store` and others.
- `ModelPlacementOverrides::ParametersMap` is a `hash_map<ECString, VectorUA4f, ECHashParams<ECString>>` (its node is
  0x34 bytes, not the 0x28 of `pair<const uint, ECString>`).
- `ECHashParams<K>` is an empty traits class whose call operator is the key itself (a masked identity hash); with a
  `hash_compare` base the insert compiles larger than the exe's. Shapes that kept a base or used `static const` instead
  of the enum flipped declaration-count ties (`dev/linking.md`).
- `PhysicsObject::GetActorNames` fills an `ECDynArray<ECString>`; a `std::vector<std::wstring>` parameter emitted a second
  `_Uninit_fill_n`.
- `list<DirectoryEntry>::sort` must be instantiated (a body-less `template <>` hid it): the default constructor is out of
  line only because `sort` passes its address to `__ehvec_ctor`.
- `MovementAnimController`'s static tables are class statics built by `ECDynArray<ECString>(items, n)` and
  `ECDynArray<unsigned>(items, n)`, which instantiate the container chain the original emitted.
- `LocString` has six real members and no padding members, so its implicit assignment is member-wise; the four
  `Map<int, LocString>` statics per unit are described in `dev/translation-units.md`.

Pattern: a missing or extra COMDAT early in an object moves everything after it, so each such difference is a source
shape to find, not a link option.
