# Template static data members defined in their headers (2026-12-02)

Claude Opus 5.5, branch claude/other-exe-tstatics (from claude/other-exe de55f63bfc).

Task: the 254 template statics the globals pass deferred (`dev/data-globals-deferred.tsv`): `ECDynArray<T>::s_default`
(246), `s_default2`, `ECStaticArray<T>::s_default`, `Renderer::VectorAtOrEmpty<T>::s_default`,
`NamedMemberLookup<T>::s_memberNames`, `TemplateConsoleFunc<T>::s_result`, MapObject's `VectorAtOrEmpty<T>::s_empty`.

## How the original defined them

A generic out-of-class definition next to the template (`template <class T> T ECDynArray<T>::s_default;`): every unit
that reads an instance instantiates it, VC8 emits it as a COMDAT (`.bss`, or `.data` when the element's inline
constructor folds to constants), and a class-type element gets a COMDAT `??__E` initializer with an associative
`.CRT$XCU` slot, so the link keeps one. The exe shows exactly that: its initializers construct the elements with the
element's default constructor (`Entry(false, 1.0f)` for `ModelAnimationTree::Entry` at 0x00ACF740, an empty-name
`Renderer::ShaderParameter` with -1 at +0x3C at 0x00ACE6E0, `Achievement()` at 0x00ACE860, ...), and 58 of our 65
template-static `??__E` initializers are byte-identical to the exe's (relocations masked).

## Change

- Generic definitions in `ECDynArray.h` (`s_default`, `s_default2`), `Renderer.h`, `NamedMemberLookup.h`,
  `TemplateConsoleFunc.h`, and in `MapObject.cpp` for its local `VectorAtOrEmpty`. `ECStaticArray.h` already had one;
  its two class specializations get ordinary definitions (`GeometryQueries.cpp`, `ObjectNodeMeshBlueprint.cpp`), as does
  the `ECDynArray<DADM::MessageEntry *>` class specialization in `ECDynArray_inst_1.cpp`.
- Removed the per-unit copies of the generic definition (CSAreaList, ECDynArray_inst_1, CCObject, CSpeedTreeWind,
  ClientScriptCommand), the zero-valued explicit specializations (FreeFunctions, EclipseGame, DerivedFunctionality,
  SpeedTreeModel, ECDynArray_copy), `src/Core/ECDynArrayDefaults.cpp` (only such specializations), and the
  `extern template` that kept SpeedTreeWorld's `WindProxy *` instance undefined.
- Default constructors the exe's initializers show: `ModelAnimationTree::Entry(bool flag = false, float time = 1.0f)`,
  an inline `Renderer::ShaderParameter()`.
- `extern template` (no instance in the unit) where defining it is not possible yet: `InputMapper::Entry` and
  `ECInput::Event` (the exe never constructs these two: no initializer), `MaterialTextureDeclaration` (its destructor
  is folded into 0x00491460 and defined nowhere under its name), `OnlineFeatures::Achievement` in `OnlineFeatures.h`
  (its constructor 0x00474290 is not decompiled; FreeFunctions.cpp, whose matched code calls it, defines the element).

## Measured

| | before | after |
|---|---|---|
| .data identical bytes (data_compare) | 255,438 | 259,593 |
| .rdata identical bytes | 859,414 | 859,414 |
| referenced globals defined nowhere | 1,395 | 1,147 |
| the 254 deferred template statics defined | 0 | 251 (249 identical, 2 differ) |
| link: identical / equivalent / differs / duplicates / unresolved | 24,596 / 5 / 1 / 0 / 3 | 24,596 / 5 / 1 / 0 / 3 |

No function changed status, per file or linked (compare.json, all 24,602 entries).

## Left

- Undefined: `ECDynArray<MaterialTextureDeclaration>`, `<ECInput::Event>`, `<InputMapper::Entry>` (rows kept in
  `dev/data-globals-deferred.tsv`).
- Data differs: `ECDynArray<GameModeRequest>::s_default` (exe {-1, -1, ...} folded from an inline constructor ours
  lacks), `ECDynArray<CutscenePlayer::BindRecord>::s_default` (exe has 1.0f at +0x34 folded statically, ours sets it
  at run time).
- Initializers that differ from the exe's: `HttpRecord` (exe inlines the two ECString constructors, ours calls
  `HttpRecord()`), `SaveLoadProxy::SaveEntry` (exe calls 0x006CB380, ours inlines it), `MapTrailPoint`,
  `Attribute<TlkString>` (uses the temporary's address, not the constructor's return), `s_memberNames` (the ECHashMap
  default-argument constructor); `VectorUA4f` and `ShaderConstant` have initializer/atexit code in ours and none in the
  exe. Each is the element type's constructor shape, not the definition.
- Three addresses are now defined under the template name while other users still name them by placeholder
  (`DAT_00C2B26C`, `DAT_00c32358`, `DAT_00c33ae4`): rename those users.
