# Restoring the original translation units: pilot (2026-12-02)

Claude Opus 5.5, branch claude/other-exe-tu-pilot (on claude/other-exe-integ 3745747898). Goal: one src file per
original object (tools/tu_map.py), its functions in exe address order, so the compiler emits the object's
COMDATs and data in the original order and the link places them as the exe does. Engine code only.

## 1. Method: tools/tu_restore.py

- `plan [0xSTART ...|--all]`: per tu_map object, the src files and annotated functions that make it up, which move
  and which stay. Template code stays in its template file (`template ...` instantiations and specialisations, members
  of class templates, name-only annotations of templates: 1,522 blocks): the original emitted them from headers in
  each user, and the /ORDER file places them.
- `trial [--late]`: merges every object into a temporary file next to its target, compiles it with daocheck and
  compares each moved function with build/link/plain/manifest.json; writes nothing else (563 objects, 14 jobs: 9 min).
- `restore 0xSTART [--end 0xEND] [--name F] [--late] --check --revert-on-fail`: writes the unit, takes the moved
  functions out of their files (a file left without annotations is deleted), daochecks the unit and every file that
  lost functions, and puts all back if a function that matched no longer does. dev/nonmatching.tsv and
  dev/hack-matches.tsv rows follow their functions.

The merge: each file is cut into scope-tagged pieces (glue: includes, declarations, file-local helpers; definitions:
the comment run above `// FUNCTION:` to the end of the body; namespace and extern "C" blocks reopened around them).
The preamble is every file's glue before its first function, files in the order of their first function, each
declaration once (same scope and text without comments; #include lines by the header they resolve to); the glue
between two functions goes with the next one; functions sorted by address. Rules found in the pilot:
- `// FLAGS:` / `// TOOLCHAIN:` must agree, else refused. Differing #define/#undef/#pragma switches are noted, not
  refused (the check decides); #define-only switch groups go first.
- The unit takes the name and folder of the file holding most of its functions. If that file also holds functions of
  other objects they moved to `<stem>_Rest.cpp` until their own objects were restored (replaced: section 9).
- A namespace-scope global defined in a file that keeps functions stays defined there; the unit gets `extern`
  (a static data member's definition is dropped). A non-inline helper function in such glue is refused.
- Known original names win: the object 0x007EED30 is `src/Conversation/CConversation.cpp` (the exe logs
  `.\CConversation.cpp` from it). 16 objects have such a string (scratch survey; names in section 6).

## 2. The pilot: 20 objects, 721 functions, all still MATCH

| object | unit | files merged | functions | shape |
|---|---|---:|---:|---|
| 0x00401000..0x00401BD0 | Core/DAThreadManager.cpp | 2 | 5 | first object; tu_map cut it in three (`--end`) |
| 0x0045D4E0 | Rendering/FBIAssignEclipseParameter.cpp | 2 | 4 | two whole files |
| 0x004E9B20 | Resources/ReadRequestTask.cpp | 2 | 14 | two whole files |
| 0x0072DFD0 | GUI/GUIMap.cpp | 8 | 59 | eight GUI screens (see section 3: probably wrong) |
| 0x00A1ECB0 | Rendering/RenderCommandProcessorTask.cpp | 2 | 5 | late engine library |
| 0x00A5C7F0 | Animation/AnimBase.cpp | 3 | 115 | big class, file spans objects (_Rest) |
| 0x007EED30 | Conversation/CConversation.cpp | 5 | 79 | original name from the exe (_Rest) |
| 0x00765360 | GameModes/GameModePartyPicker.cpp | 15 | 59 | 13 message files split; globals -> extern |
| 0x006C21C0 | Camera/CameraRig.cpp | 4 | 57 | |
| 0x00A36130 | Resources/CResGFF.cpp | 2 | 43 | one class over two files (_Rest) |
| 0x004B93D0 | Core/Pool.cpp | 3 | 37 | |
| 0x00468250 | Video/MoviePlayerInternal.cpp | 2 | 24 | one stray function to _Rest |
| 0x0075CB30 | Game/PlotManager.cpp | 2 | 22 | one class, helpers in both |
| 0x00870850 | Rendering/D3DBatch.cpp | 3 | 22 | three whole files |
| 0x004CB340 | Core/Quaternion.cpp | 6 | 23 | six math files split, define switches |
| 0x006073C0 | GUI/ShowContainerGUIMessage.cpp | 15 | 15 | 15 message files split |
| 0x0061AC20 | GUI/GUILogin.cpp | 10 | 50 | pragma/undef switches differ |
| 0x00A48E30 | AI/Grid.cpp | 3 | 28 | switches differ |
| 0x007E9860 | Rendering/CCVisualEffect.cpp | 4 | 32 | |
| 0x006FC3C0 | Game/ArmyControl.cpp | 8 | 28 | |

28 files deleted, 7 `_Rest` files, lint --strict clean. Not restored (tried, reverted, by cause): conflicting
private declarations (FBICopy*: `void *` vs `GraphicsDriver *GetCurrentDriver()`, C2556; CCModule), per-file
template-specialisation tricks that the other file's functions see (CombatAnimTable: `__forceinline`
~ECDynArray<unsigned>, push_back declared out of line: SplitKey loses its match; CProjectile: C2908), a function
defined in two files (MeleeRing::ArcLength, ItemFilter::ItemFilter in a file and a header, Math::Sphere: C2084), and
functions left behind in a `_Rest` file that lose their match without the moved functions' bodies in the same unit
(GUIPaperdoll 120, PhysicsManager 2, ECMemory 3, TexManager 3: those need their own objects restored together).

## 3. Effect on the link

measure_link: 24,598 identical / 5 equivalent / 1 differs before and after, 0 duplicate symbols (the final link's 2
duplicates, LNK4006 operator new/__freea, are on the integration tip too).

| final link, tu_map+comdat | integration tip | + 20 restored units | + /ORDER fix (section 4) |
|---|---:|---:|---:|
| annotated functions at their exe address | 3 | 3 | **4** |
| in exe order | 24,201 | 24,208 | 24,213 |
| in runs of one displacement >= 16 | 17,334 | 17,311 | 17,364 |
| tu_map objects with one displacement | 1,129 | 1,137 | |
| vftables / wide strings / floats in exe order | 1,634 / 2,393 / 218 | 1,644 / 2,395 / 220 | |
| first divergence | 0x004010C0 (-32) | 0x004010C0 (-96) | 0x00401740 (-912) |

The 20 objects' own functions were already in order under /ORDER (779/780). Their data (the 632 items the units
define, measured in both links, scratch/tu_restore/compare.py): 477 -> 479 in exe order, 235 -> 229 runs. Per object
it says whether the grouping is right: D3DBatch 17 -> 25 of 25, ArmyControl 22 -> 34 of 38, GUILogin 88 -> 93 of 168,
CConversation 8 -> 9 of 11 (one original object: confirmed); GUIMap 126 -> 104 of 128 and AnimBase 18 -> 16 of 25 got
worse: the eight GUI screens were most likely eight .cpp files (tu_map's medium-confidence same-namespace merge), and
the data order is the test to split them again. Use it as the gate for every batch.

## 4. The exe's first object

tu_map cut it in three (0x00401000 DAThreadManager, 0x004010C0 ThreadManager::Create, 0x00401130..0x00401BD0); it is
one object, DAThreadManager.cpp: Create news a DAThreadManager (calls its constructor out of line), the object's
Initialize (0x004017D0) logs `.\DAThreadManager.cpp`, and its STL instances run on to 0x00401BD0. Restored with
`--end 0x00401BD0` (Create moves from ThreadManager.cpp). That alone does not move the divergence: the exe's four
`std::bad_alloc` COMDATs (0x00401040 ctor, 0x00401060 dtor, 0x00401070 scalar deleting dtor, 0x004010A0 copy ctor)
come from a `throw bad_alloc` the original compiled (VC8's `_Allocate`, here in vector<12-byte T>::_Buy 0x00401B40);
our objects emit them, but /ORDER knew only the constructor's address (matched code calls it). Fixed in the link:
data_compare now writes the function addresses only the data proves (`inferred_names.json`: the throw info's copy
constructor and destructor) and layout.known_addresses takes them; and our proven addresses win over a library
member's copy of the same name (libcpmt has its own bad_alloc members). Result: 0x00401000..0x00401130 exact (4
annotated + the bad_alloc four + DAThreadManager's deleting destructor); next divergence 0x00401740
`ECDynArray<Thread*>::Back` at -912: the STL instances the original emitted between (std::string _Tidy/erase/_Copy/
_Grow/assign, logic_error/length_error, vector<12-byte>::erase/_Buy, copy/_Uninit_fill_n) are emitted by our other
objects and land elsewhere. They need the original's container use in DAThreadManager.cpp, or their addresses in
/ORDER the same way (most are called from our matched code elsewhere at other ICF-folded addresses).

## 5. Rate (trial over all multi-file engine objects)

563 objects (tu_map objects with annotated functions in two or more engine files), 11,637 functions moving:

| result | objects | functions |
|---|---:|---:|
| merges and every function still matches | 328 | 3,145 |
| some functions stop matching (same-unit effects, per-file tricks) | 49 | 923 (96 lose) |
| compile error | 171 | 6,971 |
| refused (FLAGS differ 11; parse limits 4) | 15 | 598 |

Compile errors by cause: C2084 a function defined in two files (41 objects, 1,629 functions; header-inline
functions copied into files, `inline` bodies in a header and a file); C2371/C2040/C2556/C2373 the same name declared
differently (31, 1,085; private prototypes and `DAT_` declarations); C2011/C2039/C2027/C2757/C2065 private class
copies and forward stand-ins that disagree (56, 2,169); C2908 per-file template specialisations (13, 427); C1189 a
header's #error guard (8, 345); syntax and others (22, 1,316). 58% of the objects but 27% of the functions merge by script:
the big objects are the ones with private copies.

## 6. Plan for the ~629 multi-file objects

1. Script, in address order, one object at a time (files overlap): `restore --check --revert-on-fail` on the trial's
   328, then re-trial (each restore changes the files the next one reads). After each batch: build_objs,
   data_compare, final_link --order tu_map+comdat, scratch/tu_restore/compare.py; an object whose data order gets
   worse is split back along its files (tu_map grouping wrong), not kept.
2. Objects sharing `_Rest` files go together: restore the neighbour objects in one pass (the GUIPaperdoll and
   PhysicsManager losses are functions whose own object is not restored yet).
3. Residue for agents, grouped by cause, one fork per chain: (a) C2084 duplicates: the function goes inline in its
   header once (41 objects); (b) conflicting declarations: one declaration from the real header, callers adapted (31);
   (c) private class copies: the header-completion work already planned (56); (d) per-file specialisation tricks and
   the 49 `lost` objects: find one form that matches in the shared unit (often the original had no trick); (e) FLAGS
   that differ (11): check which flag is right for the object.
4. Names: the exe's `.\X.cpp` log strings name 16 objects (DAThreadManager, ECWinApp x2, OfferManager, DADM,
   ..\FMOD\FMODInterface, cexoapp, AddInsManager, svmachinecommands, GameModeDialog, GameModeLoading,
   cvirtualmachinecommands, cambientdialogmanager, ccutscene, CConversation, D3DGraphicsCapabilities); the rest take
   the majority file's name.
5. Template code stays in the template files; its placement is the /ORDER file's job (section 4's data-proven names
   extend it), and the STL instances an object emitted come with the restored object's real container use.

## 7. Scale run (2026-12-02, Claude Sonnet 5.5)

Trial's 328 clean objects restored in address order, one commit each (`restore --check --revert-on-fail`, script
scratch driver), 25 per batch with lint --strict after each; build_objs + measure_link + final_link tu_map+comdat +
layout after 100, 200 and all. Findings: (1) `T x(0);` globals were not recognised as external definitions, so units
carried a second definition of globals their kept files define (33 LNK4006): tu_restore now makes them `extern`.
(2) Gate by the link: Morph, ModelHierarchyReader, GUICommunityFeatures, ObjectNodeClothBlueprint restores lose
template-instance emission (unresolved/duplicate COMDATs) and were reverted. (3) Data-order gate (per-object
in-order count of the data the unit defines must not drop): 8 objects reverted. Results are in the report that came
with the merge.

## 8. Compile-error residue (2026-12-02, Claude Sonnet 5.5, branch claude/other-exe-tu-a)

Trial: 98 objects failed to compile at the start. Source fixes, by cause, all verified function-by-function (a changed
file must keep every function that matched):
- same global declared differently (a file-private `extern int DAT_00AF046C`, `g_graphicsThreadId` as DWORD/int,
  `g_emptyString` as int, `g_viewState` as int, `Multithreading::GetCurrentThreadId` as int/DWORD): one type
  everywhere (unsigned int; ECString; Renderer::RenderContext). 36 files, 0 lost.
- private `namespace Stub { ... }` / `namespace Quaternion { ... }` blocks beside the real classes (Stub.h,
  Quaternion.h): include the header; `String *` parameters of ResMan/ResourceSource (a forward-declared `class String`
  against `namespace String`) are ECString; `Animation::X` inside a unit with class Animation::Animation is `::Animation::X`.
- tu_restore: file-local helpers are hoisted before their first caller (merging sorts the callers by address);
  an unannotated copy of a function the unit defines annotated is dropped (matched by qualified tail and parameter
  types); `NOMINMAX` first for the three objects whose merged includes put windows.h before PhysX.
- not fixable by a source edit (left, with the cause): the exe's second copy of one function in one object
  (Vector3::Zero 0x004D4F10: two translation units grouped as one by tu_map), header-inline bodies that exist so a
  factory unit can supply a base destructor (ADMaterialNameAffinity.h, GraphicsDriverManager.h, RoomBoundsMap.h),
  per-file `template <>` specialisations (13), private class copies (GraphicsDevice/GfxDevice/GraphicsObj for
  Eclipse::IGraphicsInternal in 7 files; Renderer::Renderer stand-ins in the FBI*/Submission* files).
- merged and compiling but losing same-unit inlining (functions reverted): the inline body a file kept to get the call
  inlined is the annotated function in the merged unit (IGraphicsInternal GuiMovies, ObjectNode 0x0055EF20,
  Equipment 0x007980B0, CNetLayerInternal, MeleeRing).

## 9. No holding files: displaced functions go to their own object's file (2026-12-02, Claude Opus 5.5)

The eviction to `<target>_Rest.cpp` made every restore a possible new holding file (a run of 20 restores took the
repo's `*_Rest.cpp` count from 130 to 136, and `_Rest_Rest_Rest_Rest_Rest` chains exist). tools/tu_restore.py now never
creates a holding file (`<stem>_Rest.cpp` or `0x<address>_*.cpp`):
- The target's functions of other objects go, before the merge, to the file of their OWN tu_map object: the existing
  file (not the target, not a holding file, engine) holding most of that object's functions; else a new file named for
  that object in the target's folder: `<MainClass>.cpp` (the class most of its keyed functions belong to, then its other
  tu_map keys), and when a file of that name holds other objects' functions, `<MainClass>_<FirstFunction>.cpp`
  (`RotatePaperdollLeftMessage_GetType.cpp`). Never an address, never `_Rest`. The move into an existing file is the
  same merge (the file is rebuilt as that object's unit, functions in address order; `--check` covers it).
- The restored object's own target: the file holding most of its functions, as before; when that is a holding file,
  the file named for the object (same rule).
- A file left without annotated functions is deleted, so `_Rest` and `0x` files only shrink and dissolve. Template code
  of the object in a `_Rest` file moves with it (it was the target's before the eviction); 0x template files keep theirs.
- `restore --file src/.../X_Rest.cpp` restores every object with functions in X in one step (address order): X
  dissolves. A restore that would create a holding file is refused.
- A unit restored with `--end` (its first line records `0xS..0xE`) counts as one object (its file is not broken up
  again by a later restore of a neighbour).
- All steps are planned in memory and written together; `--check` / `--revert-on-fail` cover every file written;
  the before-state comes from the plain manifest when it has every function of the file, else from daocheck now.
  The data-order gate stays the driver's (scratch compare after a batch), unchanged.

Tests (worktree turest, reverted after): `--file src/Messaging/RotatePaperdollLeftMessage_Rest.cpp` (2 objects, both
only there: `RotatePaperdollLeftMessage_GetType.cpp`, `RotatePaperdollLeftMessage_Clone.cpp`; the class's file is the
restored factory unit 0x00607A20..0x00607DA0), `--file src/GUI/RunClientScriptMessage_Rest.cpp` (2 objects over 6
files: 3 files deleted, one displaced object's 2 functions into its own PrintToLogMessage.cpp), `restore 0x00A45650`
(MapSuperAbstractionSearchEnvironment.cpp holds 2 objects: the other one's 3 functions to a new SearchEnvironment.cpp;
the old tool refused here because the `_Rest` name was taken), and a 0x file (the only engine one, UnlockErfSource,
stays untouched: `--dry` only; for real on ActionOrientationFollowsCurve.cpp renamed to `0x007DCD30_*.cpp`: merged
into ActionSnapToWalkmesh.cpp, the 0x file deleted). `*_Rest.cpp` 130 -> 127, `0x*.cpp` 47 (48 -> 47 for the renamed
one), no new holding file; every function that matched still matches (4/4, 30/30, 8/8, 3/3), daocheck exit 0 on every
written file.
