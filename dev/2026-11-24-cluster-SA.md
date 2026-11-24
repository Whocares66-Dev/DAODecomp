# Cluster SA: ScriptArray.h on the real types (2026-11-24)

The script VM's array value, and the 34 units that include it, moved off the header's fake `std::vector`. All
34 compile on the real `ECBase::ECDynArray` (master's own `include/ECBase/ECDynArray.h`, unchanged) and the real
`ECBase::ECString`.

## The class, from the exe

`ScriptArray` is 8 bytes: `{int type; ScriptArrayRef<ECDynArray<T>>* ref}`. The second word points to a heap-allocated
reference-counted pointer `{T* elements; int* refCount}` (`ScriptArrayRef`), one copy per element type, all folded by
the linker:

- `ScriptArrayRef::ScriptArrayRef` 0x00A2DFD0 is out of line because of its try block. It stores the elements, then
  `new int(1)`; on a throw it deletes the elements (`_Tidy` + delete) and rethrows.
- The scalar deleting destructor 0x00A2E060 is `if (--*refCount == 0) { delete elements; delete refCount; }`.
- The copy is inline: copy both words and `++*refCount` (ScriptArray(const ScriptArray&) 0x00A2D260).

Element types, by type code:

| Type | Array | Evidence |
|---|---|---|
| 0x40 int | `ECDynArray<int>` | ScriptArray(int) 0x00A2E920 builds it with 0x0040D610; its copy ctor 0x0048DE30 |
| 0x41 float | `ECDynArray<float>` | `ECDynArray<float>(unsigned)` 0x00534AA0 |
| 0x42 string | `ECDynArray<PoolString*>` | At 0x00A2DAB0; ReadArrayElement copies with the pool string's copy 0x004C2510 |
| 0x43 object | `ECDynArray<unsigned int>` | 0x00519A40; At 0x005C1770 |
| 0x44 resource | `ECDynArray<ECString*>` | its own At 0x00A2DAE0; ReadArrayElement converts through 0x0069BBD0 |
| 0x50+n structure n | `ECDynArray<void*>` | ScriptArray(int, const StructureArray*) 0x00A2E660 |

The union of typed `ScriptArrayRef` pointers is what reproduces ~ScriptArray 0x00A2E830 without the barrier
intrinsics the old unit needed: each case deletes a different type, so the compiler can't merge them. The copy
constructor's string and resource cases have to be separate cases: merged, the jump table differs.

`Size` 0x00A2DB80 is `GetXVector()->size()` per type (VC8's own size: matches; the engine's `Count()` does not).

## Units

The 34 units of ScriptArray.h, plus GameModeCutsceneData.cpp and GameModeLoading::AreaLoadSteps (through
GameModeCutsceneData.h), and CVirtualMachineStack.h's includers. The reach is 51 units, measured against master
607bb715e's export, checked the same way.

| | Master | Branch |
|---|---|---|
| Functions matching | 68 of 71 | 69 of 71 |
| Not compiling | 0 | 0 |

Better:
- LOADCUTSCENE 0x0066D230 (4 → MATCH)
- SPLITSTRING 0x00672EA0 (4 → MATCH)
- ScriptArray(int) 0x00A2E920 (4 → MATCH)

Worse:
- **~ScriptArray 0x00A2E830 (MATCH → 4, bytes identical).** It calls 0x00A2E710 as `ECDynArray<PoolString*>::DeleteAll`
  and `ECDynArray<ECString*>::DeleteAll`; the library names that address `ECDynArray<std::wstring *>::DeleteAllAndClear`,
  the only "DeleteAllAndClear" in it. Its body is the shape of every other DeleteAll (delete each element through its
  destructor, then resize(0) or free on the bool). Waiting on the library rename.
- **GETITEMVFXS 0x00673BE0 (MATCH → 222).** On the real ECDynArray, the result array and the item's effect-list copy
  get each other's stack slots (0x14/0x24), and the element read is one `mov` where the exe has `lea; mov`. Every call,
  branch and constant is the same. Master matched only through a private `std::vector<unsigned int>` specialization
  with a `vector(void*)` constructor. Tried, none moved the slots:
  - Count()/size() in the loop condition;
  - At / GetOrDefault / operator[] for the element;
  - loop forms;
  - declaration order;
  - same element types;
  - a reference-bound temporary;
  - an inline ECDynArray destructor (scratch header).

Headers changed:
- `ScriptArray.h`: the real class.
- `ScriptArrayRef.h`: deleted, now in ScriptArray.h.
- `CVirtualMachineStack.h`: SetCellType 0x00A2D090, PushCell 0x00A2D420 and ReadArrayElement 0x00A2F840 declared.
- `GameModeCutsceneData.h`: its private CutscenePlayer replaced by the real `CutscenePlayer.h`; `Create` takes
  `const ECString*`.

Removed from units:
- every fake `std::vector` / `std::wstring` / `ECDynArray` copy;
- every `#define vector|std|wstring` rename around ScriptArray.h, and its intrinsic renames;
- `Core::VectorAt` / `VectorIndex`;
- the `unk94` macro in LOADCUTSCENE.

What the exe calls out of line is declared as explicit specializations in each unit, the pattern already on master
(RIMTreeManager.cpp, N1): `vector<T>::push_back` / `resize` / `size`, and `ECDynArray<T>::At`. When N2 makes `At` out
of line in ECDynArray.h, the At declarations become redundant.

Left as they were (other headers' stand-ins):
- MeleeRing.h's fake vector/ECDynArray (GETCREATURESINMELEERING);
- SEffectsHolder.h's `#define std` (FilterOrGetObjectsInShape);
- CommandPool.h / Command.h renames (COMMANDMOVETOMULTILOCATIONS);
- the SmartData::Attribute specialization (GETITEMSININVENTORY);
- ReadArrayElement's resource-string class (0x0069BBD0, unnamed).

## For ECDynArray.h's owner (fork N2): the destructor is out of line

~ScriptArray calls `ScriptArrayRef`'s scalar deleting destructor 0x00A2E060. Measured with VC8, a `delete` of the
`ScriptArrayRef<ECDynArray<T>>` in a switch:

- **With ECDynArray's destructor out of line** (`~ECDynArray();` and a template definition `{}`, as on master): the
  compiler calls `??_G` (the exe's shape).
- **With an inline destructor:** it calls `~ScriptArrayRef` and operator delete directly (scratch/sa/exp/t2.cpp).

The out-of-line `~ECDynArray<T>()` compiles to `_Tidy`'s own body (the vector destructor and `_Tidy` inline into it),
so identical-code folding puts every 4-byte-element instantiation at 0x0046C760, the address the library calls
`vector<void*>::_Tidy`.

Callers that destroy a local ECDynArray call 0x0046C760, and match on master's header: GETPARTYLIST and the other
units here. An inline destructor instead expands `_Tidy` into the caller (inline `operator delete`), which the exe does
not have. The library's row 18522 note ("ECDynArray has no out-of-line destructor") is contradicted by this.

## Names for addr-lib (evidence above; not sent)

- 0x00A2E710 `ECDynArray<std::wstring *>::DeleteAllAndClear` should be `ECDynArray<?>::DeleteAll`: it has the same
  body shape as 0x0081EEB0 and the other DeleteAll entries.
- 0x0048DE30 (`std::vector<unsigned int>::vector(const vector&)`) and 0x00610000 (`std::vector<unsigned int>::vector`)
  are `ECDynArray<T>::ECDynArray(const ECDynArray&)`: an empty vector, then the vector's `operator=` (0x0048D870,
  0x0072BB00), as ECDynArray.h's out-of-line copy constructor; VC8's own vector copy constructor allocates and copies.
- 0x0046C760: a fold `ECBase::ECDynArray<?>::~ECDynArray` (above).
