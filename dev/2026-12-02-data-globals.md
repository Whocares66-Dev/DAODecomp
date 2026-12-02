# Globals defined in their owning units (2026-12-02)

Claude Sonnet 5.5, branch claude/other-exe-data-globals (from claude/other-exe 3720313b40).

Task: the 938 named globals our matched code references that no object defined (`undef_named.tsv`), each defined
once with its real type and the exe's bytes as initializer.

## Result

| | before | after |
|---|---|---|
| .data identical bytes (data_compare) | 172,237 | 242,405 (44.9% to 63.2% of 383,720) |
| .rdata identical bytes | 832,759 | 832,576 |
| referenced globals defined nowhere | 2,422 | 2,016 |
| link: identical / differs / duplicates | 24,592 / 1 / 0 | 24,592 / 1 / 0 |

483 of the 938 names are now defined (455 left, listed with a reason in `dev/data-globals-deferred.tsv`).
133 `??__E` dynamic initializers (and their 133 `??__F` atexit destructors) now exist in our objects, each byte
identical to the exe's initializer once relocations are masked (checked object against exe, not by the annotation
checker, which does not see them).

## Method

Value from the exe bytes at the address (floats and doubles as the shortest literal giving those bits, a double the
exe built from a float as that float literal, strings and wide strings as literals, pointers into .rdata strings as
literals). Type from the declaration the matched code uses. Definition replaces the `extern` line in the owner file
(non-const, file scope); const objects and class statics go at the end of the owner file (a const definition ahead
of its uses would be folded into the code). Class-type globals the exe constructs get the constructor call the exe's
initializer makes (`ECString x(L"...")`, `ECDynArray<T> x(0)`, `Mutex x(1, 0)`, `FloatyPool<T> x(12)`, ...).

DirtySDK first (ssl tables, certificates, pads, idle/tick/memory-group state), then the rest by subsystem.

## Fixed wrong initializers

- `s_minUnitDirectionLength`: `0.99f` (the exe's double is the widened float, 0x3FEFAE1480000000).
- `s_materialColumnHashes` (CCCreature::ForScript_ScaleEquippedItems): the eight hashes the exe holds; both it and
  `s_equipmentSlots` are `static const` (the exe keeps them in .rdata).
- `s_upVector` (PhysicsScene::Simulate): `{0, 0, 1, 1}` (w is 1.0f in the exe).
- CProjectile::StickInTarget: `L"spawnhook"` / `L"impacthook"`.
- `InstructionTable` is in src/ThirdParty_Scaleform (owned by another agent): not touched.

## Left, and why

- 254 template statics (`ECDynArray<T>::s_default`, `ECStaticArray`, `VectorAtOrEmpty`): need a definition in
  ECDynArray.h and friends, which every includer sees; class-type T would add an initializer per translation unit.
- 135 class-type globals whose initializer is not the simple "constructor call" shape (inline member stores, copies from
  another global such as the `s_infinity` floats, KeyedEntryList, Row, TaskPool, RenderContext), or whose constructor
  our code does not define (`WStringMap<T>(0)`, `SynchSafePointer<T>(0)` instances: defining the global made them
  unresolved externals, so those definitions were backed out).
- 23 globals whose users declare different types in different units (`g_graphicsDetailLevel` int vs unsigned,
  `g_floatyBatch*` vector vs ECDynArray, ...): the users' declarations have to be unified first.
- Scaleform/Fesl-owned and the excluded libraries: skipped as instructed.
- `DAT_` placeholders that name the same addresses stay undefined under their placeholder names until the users are
  renamed to the real names (not done here).
- `s_formatElementSize` is 41 entries in the exe (header said 42); fixed in D3DGraphicsDriver.h.
