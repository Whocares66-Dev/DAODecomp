# .rdata and .data: measurement, causes, and how globals are defined

## 1. Measuring

`python tools/link/data_compare.py --jobs 12` (about 40 s) writes `build/link/data/`: `items.json` per symbol,
`inventory.json` per exe byte class, `defined_nowhere.json`, `summary.json`.

1. **Our data, per symbol.** Every data section of the plain objects: string literals, `__real@`/`__xmm@`, vftables, RTTI
   (`??_R0..4`), EH tables (`__unwindtable$`, `__ehfuncinfo$`, `__tryblocktable$`, `__catchsym$`), throw info, initialized
   and zero-initialized globals and statics, `.CRT$XC*` slots. A symbol's extent is its COMDAT section, or from its offset
   to the next symbol of a non-COMDAT section. COMDAT copies are folded; COMDATs whose copies differ between objects
   (mostly vftables of one class with two layouts in different units) are counted separately.
2. **Placement.** A section is placed when any symbol in it has an exe address: annotated functions, learned bindings from
   `manifest.json`, `measure_link.bind_data`, `linklib.vftable_map`. String and float literals and statics are learned from
   the exe bytes under the DIR32 relocations of every matched function.
3. **Comparison.** Non-relocated bytes must be equal. A relocation is equal if the exe dword is the exe address of the same
   symbol (plus addend) in the same kind of section. Targets nobody bound are learned from sections that are otherwise
   identical, to a fixed point. This is how RTTI is bound: code proves a vftable, the vftable its COL, the COL the type
   descriptor and class hierarchy descriptor, and so on; one name must land on one address everywhere.
4. **Exe inventory.** Kinds from the exe itself: PE directories, RTTI (type descriptors by the `type_info` vftable, COLs,
   CHDs, BCDs), vftables after a COL slot, EH FuncInfo trees by magic, throw info, `.CRT$XC` slots, strings. The owner of
   what ours does not cover is a global our matched code references that no object defines, else the subsystem of the
   `.text` code that references it. Owner attribution also follows pointers held in data (EH sub-tables, RTTI chains,
   string tables), tables of code pointers, the middle of tables longer than their first reference reaches, alignment
   padding (zero runs under 16 bytes between known things) and the `.CRT$XC` initializer table.

Caveat: an inferred relocation proves consistency, not identity. A vftable slot whose function nothing else names is
accepted as whatever the exe holds there.

## 2. Causes of differences

1. **Fesl was built without RTTI** (`/GR-`). The dword before each Fesl vftable in the exe is a code or data pointer, not a
   COL, and the Fesl type descriptors our `/GR` units emit do not exist in the exe.
2. **Wrong class names or hierarchies in RTTI**: for example `SmartData::ObjectIDMemberLookup` is a global class in the exe,
   `PointerArrayMemberIteratorImpl<ECDynArray<...>>` has other template arguments, and some `Attribute<T*, ...>`
   hierarchies have 7 bases in the exe. Type descriptors for classes the exe does not have (Fesl, a few Scaleform, Data and
   PhysX ones) stay unbound.
3. **Vftable slots that name another function**: missing overrides (the slot keeps the base's function), and stand-in
   virtuals that one name gives two exe functions.
4. **Globals defined nowhere**: `DAT_`/`PTR_` placeholders, Messaging statics (`s_guard`, `s_classInfo`, `s_name`), named
   globals. The link supplies them as absolute symbols, so their bytes are not ours.
5. **Initializers**: a value that differs from the exe's (see the list of fixed cases in section 3).
6. **Unit partitioning and header reach**: our objects carry many more copies of header-defined data (`__bad_alloc_Message`
   from the STL headers, the PhysX `NxPi*` constants, `G_StrokeVertexDistEpsilon`) than the exe's. Each extra unit-local
   copy follows from the original source files, not from a per-symbol fix.
7. **EH tables follow code**: differing tables are catch-handler offsets or state counts of functions whose code differs;
   unbound tables belong to functions no matched code places.
8. **Not ours by design**: CRT, prebuilt libraries, PE import/export data, `.CRT$XC` slots (the `??__E` initializers are
   compiler-produced and not annotated).

Left unattributed after the passes above: zero runs longer than 15 bytes between objects, small tables and constants in
the middle of our own data that no relocation points at (an ascending-dword table, float pools of pi and 1e-6, pi doubles,
enum-name strings), and a little RTTI/EH zero gap next to prebuilt-library objects.

## 3. Defining globals

Every named global the matched code references is defined once, in its owning unit, with its real type and the exe's bytes
as initializer.

- **Value** from the exe bytes at the address: floats and doubles as the shortest literal that gives those bits (a double
  the exe built from a float is that float literal), strings and wide strings as literals, pointers into `.rdata` strings
  as literals.
- **Type** from the declaration the matched code uses. The definition replaces the `extern` line in the owner file at file
  scope, non-const. Const objects and class statics go at the end of the owner file: a const definition ahead of its uses
  would be folded into the code.
- **Class-type globals** the exe constructs get the constructor call its initializer makes (`ECString x(L"...")`,
  `ECDynArray<T> x(0)`, `Mutex x(1, 0)`, `FloatyPool<T> x(12)`). The `??__E` initializer and its `??__F` atexit destructor
  are then compiler-made; check them object against exe with relocations masked, not with the annotation checker.
- **Constants kept in `.rdata`.** The former `DAT_` names declared non-const while the exe keeps them in `.rdata` are either
  literals or `extern const` with their real type, defined once with the exe's bytes in `<Dir>Constants.cpp` units. A const
  defined in its own users' unit is folded into the code, but the exe loads such constants from memory. Floats and doubles
  the original loaded from memory are in the same files. Names stay `DAT_` where only the value is known.
- **Template static data members.** The original defined them with a generic out-of-class definition next to the template
  (`template <class T> T ECDynArray<T>::s_default;`): every unit that reads an instance instantiates it, VC8 emits it as a
  COMDAT (`.bss`, or `.data` when the element's inline constructor folds to constants), and a class-type element gets a
  COMDAT `??__E` initializer with an associative `.CRT$XCU` slot. The exe's initializers construct elements with the
  element's default constructor (`Entry(false, 1.0f)` for `ModelAnimationTree::Entry`, an empty-name
  `Renderer::ShaderParameter` with -1 at +0x3C, `Achievement()`). Generic definitions therefore live in `ECDynArray.h`
  (`s_default`, `s_default2`), `ECStaticArray.h`, `Renderer.h` (`VectorAtOrEmpty`), `NamedMemberLookup.h`,
  `TemplateConsoleFunc.h`. Class specializations get ordinary definitions in a `.cpp`. `extern template` is used where an
  instance cannot be defined yet (its element constructor or destructor is not decompiled, or the exe never constructs it).
- **Wrong initializers fixed:** `s_minUnitDirectionLength` is `0.99f` widened to a double; `s_materialColumnHashes` and
  `s_equipmentSlots` are `static const` and hold the exe's hashes; `s_upVector` is `{0, 0, 1, 1}`; `CProjectile` uses
  `L"spawnhook"` and `L"impacthook"`; `s_formatElementSize` has 41 entries.

Still open:

- Class-type globals whose initializer is not the simple constructor-call shape (inline member stores, copies from another
  global such as the `s_infinity` floats, `KeyedEntryList`, `Row`, `TaskPool`, `RenderContext`), or whose constructor our
  code does not define (`WStringMap<T>(0)`, `SynchSafePointer<T>(0)` instances: defining the global leaves unresolved
  externals).
- Globals whose users declare different types in different units (`g_graphicsDetailLevel` int vs unsigned,
  `g_floatyBatch*` vector vs `ECDynArray`): unify the users first.
- Template statics whose element initializer differs in shape from the exe's (an inlined constructor versus a call,
  `Attribute<TlkString>`, `HttpRecord`, `SaveLoadProxy::SaveEntry`) and a few whose data differs
  (`ECDynArray<GameModeRequest>`, `ECDynArray<CutscenePlayer::BindRecord>`): the element type's constructor shape is the
  fix, not the definition.
- `DAT_` placeholders for addresses now defined under real names: rename their users.
- Prebuilt-library data our code reaches by placeholder (`c_dfDIMouse`, `c_dfDIKeyboard`, `GUID_SysKeyboard`,
  `GUID_SysMouse`, `IID_IDirectInput8W`, `IID_IDirect3D7`, `CLSID_DOMDocument`, `IID_IXMLDOMDocument`), and the excluded
  libraries' tables (expat, TinyXML, PhysX character-length tables), which stay with the libraries.

## 4. What to fix first

1. Fesl `/GR-` (a `// FLAGS:` change on the Fesl units, checked with `build_objs.py` and `measure_link.py`).
2. Define the remaining referenced-but-undefined globals in their owning units (the Messaging `s_guard`/`s_classInfo`/`s_name`
   set is mechanical; `s_classInfo` is `{-1, 0}`).
3. RTTI names and hierarchies, SmartData namespaces and template arguments first.
4. Missing overrides in vftables, and stand-in virtuals that share one name.
5. Header reach and unit partitioning belong to the restoration of the original objects (`docs/translation-units.md`).
