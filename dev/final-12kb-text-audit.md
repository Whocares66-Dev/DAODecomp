# Wave 13 → Wave 16 Forensic Ledger: Closing the Final `+12,208 B` `.text`, `-4,032 B` `.rdata`, and `-1,248 B` `.data`

**Snapshot audited:** Wave 13 (`881b87984b`) pure-MSVC link (`build/pure-exe/DAOrigins.{exe,map}`, `build/link/pure/{pe-w13/pe_compare.json,layout-w13.json,diff-w13.json}`) vs GOG `DAOrigins.exe` (`1.05.13263.0`).

---

## 1. Executive Closed-Form Section Ledger

Every section below reconciles to **0 bytes unexplained residual**.

| Section / Sub-group | Ours (B) | GOG (B) | Delta (B) | Notes |
|---|---:|---:|---:|---|
| **`.text` (PE VirtualSize)** | **`7,190,106`** | **`7,177,898`** | **`+12,208`** | `+0.17%` (`+3` raw pages, `+12,288 B` raw) |
| ├─ main `.text` span (`0x401000..text$x`) | `6,751,856` | `6,740,384` | **`+11,472`** | `6,751,851` len + `5` pad vs `6,740,373` + `11` pad (`+11,467 B` vs GOG span) |
| ├─ `.text$x` span (`text$x..text$yc`) | `392,544` | `390,944` | **`+1,600`** | `392,535` len + `9` pad vs `390,935` + `9` pad (`+1,591 B` vs GOG span) |
| └─ `.text$yc` + `.text$yd` span | `45,706` | `46,570` | **`-864`** | `.text$yc` `27,942` + `10` pad (`-960 B`) + `.text$yd` `17,754` (`+96 B`); `-874 B` len sum |
| **`.rdata` (PE VirtualSize)** | **`1,130,848`** | **`1,134,880`** | **`-4,032`** | `-0.35%` (`-1` raw page, `-4,096 B` raw) |
| ├─ `.idata$5` (IAT) | `2,064` | `2,064` | **`0`** | Exact match |
| ├─ `.CRT$X*` + pad | `7,952` | `12,484` | **`-4,532`** | `-240 B` (`-60` ptrs) + `-4,292 B` (`-1,073` VC8 zero-echo dwords) |
| ├─ main `.rdata` | `508,384` | `510,068` | **`-1,684`** | Strings, vftables, float constants, read-only tables |
| ├─ `.rdata$T` (TLS directory) | `24` | `24` | **`0`** | Exact match |
| ├─ `.rdata$debug` (+pad to 16B) | `88` | `128` | **`-40`** | `86+2` vs `120+8` (shorter local `.pdb` path) |
| ├─ `.rdata$r` (RTTI + pad to 16B) | `215,664` | `215,632` | **`+32`** | `+20 B` length (`215,652` vs `215,632`) + `+12 B` alignment pad |
| ├─ `.rdata$sxdata` (SafeSEH) | `17,604` | `17,464` | **`+140`** | `4,401` vs `4,366` handlers (**`+35` handlers**, all in `.text$x`) |
| ├─ `.rtc$*` (+pad to `.xdata$x`) | `20` | `16` | **`+4`** | `16+4` vs `16+0` |
| ├─ `.xdata$x` (EH FuncInfo/unwind) | `354,748` | `352,700` | **`+2,048`** | Directly coupled to the `+35` extra SafeSEH/EH handlers |
| ├─ `.idata$2/$3/$4/$6` (+pad) | `17,676` | `17,676` | **`0`** | Exact match |
| └─ `.edata` (exports) | `6,624` | `6,624` | **`0`** | Exact match |
| **`.data` (PE VirtualSize)** | **`382,472`** | **`383,720`** | **`-1,248`** | `-0.32%` (**`0 B` raw size delta**: `188,416 == 188,416`) |
| ├─ initialized `.data` (+pad) | `187,456` | `~184,356` | **`+3,100`** | `187,440` len + `16` pad; `??_R0` RTTI is **exact `0 B`** (`2,384` items, `158,152 B`) |
| └─ `.bss` + 70 `.bss$*` groups | `195,016` | `~199,364` | **`-4,348`** | `191,396` `.bss` + `3,620` `.bss$*` |
| **`.tls`** | **`142`** | **`142`** | **`0`** | Exact match |
| **`.rsrc`** | **`1,156,268`** | **`1,156,268`** | **`0`** | Exact match |

**Closed-form checks:**
- `.text`: `+11,472 + 1,600 - 864 = +12,208 B` (equivalently `+11,467 + 1,591 - 874 + 24 [inter-group pad] = +12,208 B`).
- `.rdata`: `0 - 4,532 - 1,684 + 0 - 40 + 32 + 140 + 4 + 2,048 + 0 + 0 = -4,032 B`.
- `.data`: `+3,100 - 4,348 = -1,248 B`.

---

## 2. Main `.text` Closed-Form Ledger (`+11,472 B` span)

### 2.1 By Source Track (Prebuilt Libraries vs Compiled C++ TUs)

| Track | Ours VAs | Ours (B) | GOG fns | GOG (B) | Delta (B) |
|---|---:|---:|---:|---:|---:|
| **`cpp` (our compiled `.cpp` TUs)** | `30,995` | `6,100,542` | `30,652` | `6,089,267` | **`+11,275`** |
| `lib:nxustream2` (PhysX `NxuStream2`) | `1,071` | `279,722` | `1,034` | `279,228` | **`+494`** |
| `lib:libcmt` (VC8 CRT) | `842` | `165,738` | `964` | `166,126` | **`-388`** |
| `lib:tinyxml` | `101` | `15,088` | `104` | `14,976` | **`+112`** |
| `lib:zlib` | `50` | `23,651` | `48` | `23,616` | **`+35`** |
| `import_thunk` | `224` | `5,620` | `221` | `5,652` | **`-32`** |
| `lib:libcpmt` | `56` | `4,263` | `53` | `4,287` | **`-24`** |
| `lib:expat` | `257` | `76,224` | `257` | `76,224` | **`0`** |
| `lib:libjpeg` | `293` | `81,008` | `293` | `81,008` | **`0`** |
| **Total Main `.text` Span** | **`33,889`** | **`6,751,856`** | **`33,626`** | **`6,740,384`** | **`+11,472`** |

All 7 prebuilt libraries + import thunks combined are within **`+197 B`** of GOG (`expat` and `libjpeg` are already exact `0 B`). Nearly **98.3%** (`+11,275 B`) of the main `.text` delta lives in our compiled `cpp` track.

### 2.2 Closed-Form Decomposition of the `cpp` Track (`+11,275 B`)

After 1-to-1 matching every annotated function, proven COMDAT, adjacent `__catch$`/sub-function (`D3DStateCache::UnbindTextures`, `AbstractSearch::~AbstractSearch`), and re-pairing 57 mis-attributed/unproven COMDATs against unmatched GOG functions by exact instruction-shape signature:

| Component | Count | Delta (B) | Share of `+11,275 B` |
|---|---:|---:|---:|
| **1. TRUE COMDAT over-splits** (duplicate non-ICF VAs claiming an already-occupied GOG fn) | `60` extra VAs | **`+10,222`** | **90.7%** |
| **2. TRUE extra unmatched C++ functions** (no matching function in GOG) | `123` VAs | **`+4,376`** | **38.8%** |
| **3. TRUE missing GOG C++ functions** (no matching function in ours) | `49` fns | **`-3,383`** | **-30.0%** |
| **4. Primary 1-to-1 matched extent diffs** (NONMATCHINGs, alignment, 3B LogitechLCD) | `17` non-zero pairs | **`+43`** | **0.4%** |
| **5. Re-paired 1-to-1 matched extent diffs** | `57` pairs | **`+9`** | **0.1%** |
| **6. NVAPI stubs net** (`-1,242 B` merged daodb extents + `207` 6B stubs `+1,250 B`) | `207` stubs | **`+8`** | **0.1%** |
| **Closed-form Sum** | | **`+11,275`** | **100.0%** |

### 2.3 TRUE COMDAT Over-Splits by Subsystem (`+10,222 B` across 60 VAs)

These 60 VAs are sibling template/STL instantiations that **ICF-folded together in GOG** (identical machine code after linking) but **failed to fold in our build** (usually because of a minor template-argument/type difference, different allocator/container member, or a non-folding callee like `SynchSafePointer::operator=` or `ECDynArray::Clear`).

| Subsystem | Extra Bytes | Key Culprit TUs & Symbols |
|---|---:|---|
| **Rendering** | **`+4,496 B`** | `ConstructMorphMergeObjectTask.cpp` (`vector<SynchSafePointer<Morph>>`: `_Insert_n` `+387`, `resize` `+240`, `__catch$` `+146/+139`, `insert` `+144`, `push_back` `+144`, `ECDynArray` `+112`), `MaterialObjectManager.cpp` (`_Tree<ECString,SynchSafePointer>` `_Insert` `+512`, `insert` `+512`), `TextureManager.cpp` (`_Tree::insert` `+432`, `_Buynode` `+137`), `CD3DEnumeration.cpp` (`ECDynArray<D3DMULTISAMPLE_TYPE>::Clear` `+224`), `ValueRef.cpp` (`WStringMap<SynchSafePointer<int>>` `+176`), `LodManager.cpp` (`+144`), `ObjectBlueprint.cpp` (`+112`) |
| **Resources** | **`+1,696 B`** | `ResMan.cpp` (`_Hash<ECString,ListQueue*>::insert` **`+1,456 B`** — single largest over-split in the binary!), `GdaTables.cpp` (`_Hash<ECString,int>` `+128`) |
| **Core** | **`+970 B`** | `StringMap_B.cpp` (`_Insert_n` `+378`), `GraphicsVectorArray.cpp` (`Array<Vector4f>::operator=` `+192`), `ThreadManager.cpp` (`vector<Thread*>::resize` `+192`), `ContainerLinkDefsD.cpp` (`WStringMap<uint>` `+128`) |
| **Game** | **`+878 B`** | `CCPlaceable.cpp` (`list<Command*>::_Insert` `+170`, `FixedArray<void*>::Resize` `+128`, `list<Command*>` ctor `+119`), `AbilityChains.cpp` (`vector<pair<uint,uint>>::reserve` `+237`), `CDataArrays.cpp` (`Array<Vector4f>::PushBack` `+128`) |
| **Conversation** | **`+496 B`** | `CAmbientDialogManager.cpp` (`_Hash<uint,AmbientDialogEntry*>::_Copy` `+388`) |
| **World** | **`+422 B`** | `TemplateInstantiations.cpp` (`__catch$?_Insert_n` `+218`), `ChunkTile.cpp` (`vector<_List_position>::resize` `+176`) |
| **ThirdParty_STL** | **`+384 B`** | `STL_unit_01.cpp` (`list<pair<const uint,uint>>::_Insert` `+170` + `__catch$` `+118`) |
| **Scripting / Online / GUI / Camera / Anim / GameModes** | **`+880 B`** | `ScriptCommand.cpp` (`hash_map<ECString,int>::operator[]` `+208`), `GUIPaperdollScene.cpp` (`Map<uint,SynchSafePointer<Morph>>` `+160`), `CCameraFixedPolicy.cpp` (`+144`), `OnlineFeatures.cpp` (`DatedRecord::~DatedRecord` `+112`), `VertexElement.cpp` (`+112`) |

### 2.4 Top TRUE Extra Unmatched C++ VAs (`+4,376 B` across 123 VAs)

| Bytes | TU | Symbol | Why Extra |
|---:|---|---|---|
| `+576 B` | `src/ThirdParty_FaceFX/FxArray.cpp` | `FxArray<FxLinkFn::Param>::PushBack` (`+336`), `Reserve` (`+240`) | Extra instantiation (also pulls `+2` EH handlers!) |
| `+336 B` | `src/AI/ClientAIMaster.cpp` | `InsertListElementAfter<CAIEvent*>` (`+192`), `ECList<CAIEvent*>::Insert` (`+144`) | Uninlined/split helper vs GOG |
| `+245 B` | `src/Resources/ECResMan.cpp` | `vector<ECString>::_Construct_n` (`+133`), `vector<ECString>(n,v)` (`+112`) | Extra `vector<ECString>` ctor instantiation (+1 EH handler) |
| `+144 B` | `src/World/CCArea.cpp` | `StringMap<ECDynArray<uint>*,ECString>::Insert` | Did not fold with `0x0084D460 StringMap<uint>::Insert` (`-144 B` missing!) |
| `+144 B` | `src/Online/AchievementContainerOps.cpp` | `std::char_traits<char>::compare` | Pulled out-of-line in C++ (cross-track match to GOG `0x0051AF70`) |
| `+143 B` | `src/Game/CCPlaceable.cpp` | `__catch$` (`+118`, `+25`) | Coupled to `list<Command*>` over-split |
| `+128 B` | `src/Scripting/ScriptCommand.cpp` | `EffectMatcherVector::EffectMatcherVector` | Extra ctor not inlined/folded |
| `+128 B` | `src/World/TemplateInstantiations.cpp` | `Attribute<MapLocation*,...>::GetText` | Known `diff-w13.json` vfslot diff (7 insn diffs vs GOG `0x006BFB00`) |
| `+128 B` | `src/GUI/GUIPaperdollScene.cpp` | `HeadPreset::MaterialVector` copy ctor | Extra copy ctor |
| `+112 B` | `src/Data/AttributeMemberLookup.cpp` | `ECHashMap<uint,ECString,...>` ctor | Extra hash_map ctor (+1 EH handler) |

### 2.5 Top TRUE Missing GOG C++ Functions (`-3,383 B` across 49 fns)

- `0x0069C7D0` `std::vector<std::wstring>::operator=` (`-400 B`)
- `0x008276B0` `Physics::PhysicsScene::PhysicsEntityReport<NxShape*>::onEvent` (`-288 B`)
- `0x0050BA70` `ECBase::ECDynArray<void*>::RemoveAtSwap` (`-176 B`)
- `0x00481830` `std::list<OnlineRec28>::_Tidy` (`-160 B`) and `0x0060FBB0` `std::list<GuiListEntry>::clear` (`-160 B`)
- `0x004B1BF0` `SmartData::Attribute<uint,NoMemberLookup,...>` (`-144 B`)
- `0x004D40B0` `ostream::sentry::sentry` (`-144 B`), `0x0040B0E0` / `0x0040A750` `wostream::_Osfx` (`-112 B`, `-83 B`)
- `0x00610070` `stdext::_Hash<GUI::SharedMapHashTraits>::_Hash` (`-144 B`)
- `0x00401CE0` `GAcquireInterface::vector deleting destructor` (`-96 B`, also in `diff-w13.json` vfslot diff!)

### 2.6 Late Unextracted `LIBCMT:` Members (`1,056 B` at `0x00A71250..0x00A7166B`)

Only 7 `libcmt.lib` members were not extracted/placed into `libobjs/libcmt/` and landed at the end of `.text`:
- `LIBCMT:delete2.obj` (`??_V@YAXPAX@Z`, `5 B` at `0x00A71250`) — **critical side effect**: fails to fold with `??3@YAXPAX@Z`, causing an EH-handler ICF split in `.text$x`!
- `LIBCMT:ldiv.obj` (`27 B`), `LIBCMT:gs_report.obj` (`260 B`), `LIBCMT:ceil.obj` (`209 B`), `LIBCMT:floor.obj` (`209 B`), `LIBCMT:initcoll.obj` (`3 B`), `LIBCMT:ftime64.obj` (`343 B`).

---

## 3. Coupled Exception-Handling Ledger (`.text$x` `+1,600 B`, `.rdata$sxdata` `+140 B`, `.xdata$x` `+2,048 B`)

All three EH deltas (`+3,788 B` combined) are locked together by a single root cause: **`+35` extra SafeSEH `__ehhandler$` thunks** (`4,401` vs `4,366`).

- **CRT SEH handlers in main `.text`:** `5` vs `5` (**`0` delta**: `__except_handler4`, `CatchGuardHandler`, `TranslatorGuardHandler`, `__unwind_handler`, `__unwind_handler4`).
- **`.text$x` `__ehhandler$` thunks:** `4,396` vs `4,361` (**`+35` handlers**).
- **Annotated function EH presence:** **0** annotated functions have EH in ours-only, and **0** have EH in GOG-only! Every single annotated function matches GOG's EH presence 100%.

Where do the `+35` extra `__ehhandler$` thunks come from?
1. **`+20` directly from extra/over-split COMDATs** (`16` from the 60 COMDAT over-splits + `4` from extra unmatched COMDATs):
   - `ConstructMorphMergeObjectTask.cpp` (`+3`: `vector<SynchSafePointer<Morph>>` `_Insert_n`, `_Uninit_copy`, `_Uninit_fill_n`), `CCPlaceable.cpp` (`+2`: `list<Command*>`), `FxArray.cpp` (`+2`: `Reserve`, `PushBack`), `PlatformWin32.cpp` (`WStringMap<uint>`), `OnlineFeatures.cpp` (`~DatedRecord`), `STL_unit_01.cpp`, `MaterialObjectManager.cpp`, `TemplateInstantiations.cpp`, `ObjectBlueprint.cpp`, `AbilityChains.cpp`, `CAmbientDialogManager.cpp`, `ThreatTable.cpp`, `GUIPaperdollScene.cpp`, `AttributeMemberLookup.cpp`, `ECResMan.cpp`.
2. **`+38` gross (`+26` net across annotated functions) from 36 annotated EH-handler ICF fold splits**, where two annotated functions shared 1 `__ehhandler$` in GOG but split in ours because their unwind callee failed `/OPT:ICF`:
   - **Example 1 (`GOG 0x00A79B3B` → 3 handlers in ours, `+2`):** `ResMan.cpp` (`call ??3@YAXPAX@Z`), `ECDynArrayInstantiations.cpp` (`call ??_V@YAXPAX@Z` — `LIBCMT:delete2.obj`!), and `SpeedTreeLibrary.cpp` (`call ??3CSpeedTreeRT@@SAXPAX@Z`). Defining `operator delete[]` to match GOG's `operator delete` body/folding immediately collapses this split and removes `LIBCMT:delete2.obj`.
   - **Example 2 (`GOG 0x00AAC408` → 2 handlers in ours, `+1`):** `EclipseGame_Main.cpp` / `FrameBufferFilter.cpp` (`jmp MusicTrack::~MusicTrack`) vs `OfferManager.cpp` / `FileAccess.cpp` (`jmp ~basic_string<ECMemory::StringAllocator>`). In GOG, `MusicTrack::~MusicTrack` folded with `~basic_string`.
   - Each unfolded EH handler adds `4 B` (`.rdata$sxdata`) + `~45 B` (`.text$x` thunk + unwind funclet) + `~58 B` (`.xdata$x` `FuncInfo` + unwind map) ≈ **`~107 B` total** (`35 × 107 B ≈ 3,745 B`, matching our observed `+3,788 B`!).

---

## 4. `.text$yc` / `.text$yd` (`-864 B`) & `.CRT$XCU` (`-4,532 B`) Ledger

### 4.1 `.text$yc` (`-960 B`, `656` vs `716` VAs) and `.text$yd` (`+96 B`, `1,051` vs `1,042` VAs)

Size-histogram comparison of `.text$yc` pinpoints the exact gap: **ours has `69` 16-byte `.text$yc` functions vs GOG's `133` (`-64` functions = `-1,024 B`)**:

| 16-byte `.text$yc` instruction pattern | Ours | GOG | Delta |
|---|---:|---:|---:|
| `fld dword ptr [src]; fstp dword ptr [dst]; ret` (`float` runtime init) | `15` | `45` | **`-30`** (`-480 B`) |
| `fld qword ptr [src]; fstp qword ptr [dst]; ret` (`double` runtime init) | `2` | `30` | **`-28`** (`-448 B`) |
| `mov eax, [src]; mov [dst], eax; ret` (`int` runtime init) | `6` | `10` | **`-4`** (`-64 B`) |
| `push dtor; call atexit; pop ecx; ret` | `37` | `37` | **`0`** |
| `mov ecx, addr; jmp ctor` | `7` | `7` | **`0`** |
| Zero-init (`xor eax, eax; mov [dst], eax; ...`) / byte-copy | `2` | `4` | **`-2`** (`-32 B`) |

**Root cause:** In GOG, 62 scalar globals (`30` floats, `28` doubles, `4` ints) were initialized from non-constant-expression globals (e.g. `const float` in another TU or `g_pi / 180.0f`), so VC8 placed the target variable in `.bss` and emitted a 16-byte `.text$yc` copy. Our source initialized them with compile-time literals, placing them in initialized `.data` instead of `.bss` + `.text$yc`.

### 4.2 Why `.CRT$X*` in `.rdata` Is `-4,532 B` (`7,952 B` vs `12,484 B`)

- **Non-zero pointers:** `665` (`656` `.text$yc` + `9` CRT) vs `725` (`716` `.text$yc` + `9` CRT) → **`-60` pointers (`-240 B`)**.
- **Zero-filled dwords:** `1,323` vs `2,396` → **`-1,073` dwords (`-4,292 B`)**.
- **VC8 compiler mechanism proven via `LookAt.cpp.obj`:** Whenever a TU has `N` non-COMDAT `.CRT$XCU` dynamic initializers (e.g. `LookAt.cpp.obj` `sec 480`, `size=8, nrel=2`) AND instantiates `K` COMDAT class-template static-member initializers (e.g. `ECDynArray<T>::s_default$initializer$`, `sec 481` & `sec 483`), **VC8 `cl.exe` emits a zero-filled `4*N`-byte non-COMDAT `.CRT$XCU` echo (`nrel=0`) immediately after every COMDAT `.CRT$XCU` section** (`sec 482` & `sec 484`). Across our `1,595` plain `.obj` files, `302` such `.CRT$XCU` sections produce exactly `1,310` zero dwords. GOG had `1,073` more zero-echo dwords because its TUs had the `60` extra non-COMDAT dynamic initializers co-occurring with template `s_default` COMDAT initializers (and slightly different TU grouping).

---

## 5. Main `.rdata` (`-1,684 B`) & `.data`/`.bss` (`-1,248 B`) Ledger

### 5.1 Main `.rdata` (`508,384 B` vs `510,068 B` = `-1,684 B`)

Our `508,384 B` main `.rdata` breaks down as:
- ASCII strings (`??_C@_0`): `6,056` VAs, `162,598 B`
- Vftables (`??_7`): `3,129` VAs, `145,900 B` (3,068 identical + 107 unbound in `items.json`; `GASTextField`, `GFxMovieView`, `GFxMovieDef`, `GFxMovie`, `ConnectionStateHandler`)
- Wide strings (`??_C@_1`): `4,039` VAs, `141,158 B`
- Prebuilt library read-only tables (`libcmt`, `expat`, `libjpeg`, `zlib`, `nxustream2`): `33` VAs, `35,764 B`
- Other `const` tables & jump tables: `1,136` VAs, `19,420 B`
- Float/XMM constants (`__real@`, `__xmm@`): `426` VAs, `3,356 B`
- Vbtables (`??_8`): `12` VAs, `156 B` (+ `32 B` lead alignment)

The `-1,684 B` net deficit is driven by missing/unreferenced `const` tables, jump tables, and float constants tied to the 49 missing GOG C++ functions (`-3,383 B`) and `62` missing `.text$yc` scalar initializers, partially offset by a few extra unbound Scaleform/Fesl vftables and string literals.

### 5.2 `.data` (`+3,100 B`) & `.bss` (`-4,348 B`) = `-1,248 B` Net (`0 B` Raw Delta!)

- **RTTI TypeDescriptors (`??_R0` in `.data`):** **Exact `0 B` delta!** Both binaries have **`2,384`** TypeDescriptors totaling **`158,152 B`** (8-byte aligned). Only 3 generated-hash tags differ (`EnumerateOpVisitor` `?BEO@` vs `?BGJ@`; `LangBarLoader`/`StatusWindowLoader` anon-namespace hash), all byte-length-identical (`256 B == 256 B`).
- **Initialized `.data` (`+3,100 B`):** Driven by:
  1. Non-extracted `LIBCMT:` static tables (`LIBCMT:constpow.obj` `__pow10neg`/`__pow10pos` `720 B`, `LIBCMT:nlsdata2.obj` `___initiallocinfo` `216 B`, `LIBCMT:strftime.obj` `___lc_time_c` `184 B`, `LIBCMT:days.obj` `112 B` — `1,232 B` from late CRT objs).
  2. The `62` scalar globals initialized with compile-time literals in `.data` instead of `.bss` + `.text$yc` (`~360 B`).
  3. Unbound/extra initialized static descriptors (`items.json`: `NxTriangleMeshShapeDesc`, `NxPointInPlaneJointDesc`, `NxBoxControllerDesc`, `NxSpringAndDamperEffectorDesc`, `ECDynArray<CollisionOutputParameter>::s_default` `64 B`).
- **Uninitialized `.bss` + `.bss$*` (`-4,348 B`):** Driven by missing/smaller zero-initialized buffers in `.bss` (including the 62 scalar globals shifted into `.data`, missing static guards for missing initializers, and minor sizing differences in unreferenced/unbound `.bss` buffers).

---

## 6. Two Specific Bug Investigations

### 6.1 The ONLY Remaining `function extent` Diff in the Entire Binary (`3 B` at `0x00908ED7 → 0x00908F6F`)

- `layout-w13.json` reports literally **1** `function extent (size or padding) (object boundary)` entry across all `25,170` linked annotated functions:
  - `after: 0x00908ED7` (`src/ThirdParty_LogitechLCD/LgLcdServerLoader.cpp`)
  - `before: 0x00908F6F` (`src/ThirdParty_LogitechLCD/LogitechLCD_unit_02.cpp`)
  - `extent_diff: +3 B` (`0x008DFE45..0x008DFEE0` = `155 B` vs GOG `0x00908ED7..0x00908F6F` = `152 B`).
- **Exact root cause (verified on COFF `.obj` headers & binary bytes):**
  - `LgLcdServerLoader.cpp.obj` is **already 100% byte-exact and 1-byte aligned**: `FUN_00908EB5` (`size=34, align=1, flags=0x60101020`) and `FUN_00908ED7` (`size=152, align=1, flags=0x60101020`).
  - The 3 trailing `0xCC` padding bytes (`0x008DFEDD..0x008DFEE0`) are inserted by `link.exe` **solely because the following function, `FUN_00908F6F` in `src/ThirdParty_LogitechLCD/LogitechLCD_unit_02.cpp`, lacks `#pragma optimize("s", on)`**:
    - `LogitechLCD_unit_02.cpp.obj` `sec 3` (`FUN_00908F6F`): `size=47, align=16, flags=0x60501020` (default `/O2` alignment!)
    - `LogitechLCD_unit_02.cpp.obj` `sec 5` (`lgLcdDeInit`): `size=39, align=1, flags=0x60101020` (has `#pragma optimize("s", on)` on line 29!)
- **Verified 1-line fix (tested with VC8 `cl.exe` in scratch):** Adding `#pragma optimize("s", on)` directly above `// FUNCTION: 0x00908F6F` in `src/ThirdParty_LogitechLCD/LogitechLCD_unit_02.cpp` changes `FUN_00908F6F` to **`size=47, align=1, flags=0x60101020, 0 masked byte diffs vs GOG`**, eliminating the final `function extent` diff in the entire executable (`1 → 0`)! *(Not edited on this branch because `LogitechLCD_unit_02.cpp` is outside this audit's file scope; apply in Wave 16.)*

### 6.2 `crt_start` Measurement Bug in `tools/link/layout.py` — **FIXED**

- **Symptom:** `layout-w13.json` reported `crt_start: {"exe": "0x008E10A6", "ours": "0x00A71250"}` even though `_WinMainCRTStartup` is at `0x008C5A09`.
- **Root cause:** `pure_link.py` extracts 324 matched `libcmt.lib` members into `build/pure-exe/libobjs/libcmt/<nnn>-m.obj` so they link in exe order (`0x008C4436..0x008DFD56`). In `DAOrigins.map`, those objects appear as `090-m.obj`, `467-m.obj`, etc. — NOT `LIBCMT:*.obj`. The old `layout.py` filter `obj.upper().startswith("LIBCMT:")` missed all 324 extracted members and picked the first late archive fallback (`LIBCMT:delete2.obj` at `0x00A71250`).
- **Fix landed in `tools/link/layout.py` (`_crt_start`):** Reads sibling `libobjs/placement.json` to include uniquely-`libcmt` extracted object basenames (excluding the 12 `NNN-m.obj` basenames shared with `tinyxml`/`nxustream2`/`libcpmt` so `000-m.obj` cannot false-match) plus `libcmt` COMDAT symbol names (with an unambiguous CRT-anchor fallback when measuring a copied `.map` without `libobjs/`).
- **Verified result:** `crt_start.ours` now accurately reports **`0x008C4436`** (`090-m.obj`, `??1type_info@@UAE@XZ`, matching GOG's first `libcmt` symbol `0x008E0DCB`, shift `-117,141 B`).

---

## 7. Actionable Wave 16 Target List (Path to `±0 B`)

Ordered by total byte reduction across `.text` + `.rdata` + `.data` per unit of effort:

| Priority | Target | Est. `.text` Impact | Est. `.rdata`/`.data` Impact | Action |
|---|---|---:|---:|---|
| **P0** | **1-line LogitechLCD extent fix** (`LogitechLCD_unit_02.cpp`) | `-3 B` (closes last `function extent` diff: `1 → 0`) | `0 B` | Add `#pragma optimize("s", on)` above `FUN_00908F6F` |
| **P0** | **Fix `operator delete[]` (`??_V@YAXPAX@Z`) & `diff-w13.json` 5 COMDAT + 2 vfslot diffs** | `-300 B` to `-600 B` (`.text` + `.text$x`) | `-200 B` (`.rdata$sxdata` + `.xdata$x`) | Eliminate `LIBCMT:delete2.obj` EH split (`GOG 0x00A79B3B`), fix `GAcquireInterface` vdeldtor (`0x00401CE0`), `Attribute<MapLocation*>::GetText`, `basic_string::operator[]`/`_Copy`, `SynchSafePointer::operator=`, `ECDynArray<pair<uint,uint>>` |
| **P1** | **Top 15 Rendering + Resources COMDAT over-splits** (`ResMan.cpp` `+1,456 B`, `ConstructMorphMergeObjectTask.cpp` `+1,312 B` + 3 EH, `MaterialObjectManager.cpp` `+1,024 B` + 1 EH, `TextureManager.cpp` `+569 B`, `CD3DEnumeration.cpp` `+224 B`, `ValueRef.cpp` `+176 B`, `LodManager.cpp` `+144 B`) | **`-5,200 B`** (main `.text`) + **`-350 B`** (`.text$x`) | **`-450 B`** (`.rdata$sxdata` + `.xdata$x`) | Align container/comparator/allocator types so VC8 `/OPT:ICF` folds them with the kept GOG instance (especially `SynchSafePointer<Morph>` / `SynchSafePointer<MaterialObject>` / `_Hash<ECString,ListQueue*>`) |
| **P1** | **Remaining 45 COMDAT over-splits** (Core `+970 B`, Game `+878 B`, Conversation `+496 B`, World `+422 B`, STL `+384 B`, Scripting/GUI/Camera/Online `+880 B`) | **`-5,000 B`** (main `.text`) + **`-550 B`** (`.text$x`) | **`-700 B`** (`.rdata$sxdata` + `.xdata$x`) | Fix container element/allocator mismatches in `StringMap_B`, `CCPlaceable`, `CAmbientDialogManager`, `AbilityChains`, `TemplateInstantiations`, `STL_unit_01`, `ScriptCommand`, `GUIPaperdollScene` |
| **P2** | **Top extra unmatched C++ COMDATs** (`FxArray.cpp` `+576 B` + 2 EH, `ClientAIMaster.cpp` `+336 B`, `ECResMan.cpp` `+245 B` + 1 EH, `CCArea.cpp` `+144 B`, `AttributeMemberLookup.cpp` `+112 B` + 1 EH) | **`-1,600 B`** (main `.text`) + **`-200 B`** (`.text$x`) | **`-250 B`** (`.rdata$sxdata` + `.xdata$x`) | Remove/inline redundant instantiations so callers hit the exact GOG instance |
| **P2** | **Restore 62 missing 16-byte `.text$yc` scalar initializers** (`30` float, `28` double, `4` int) | **`+992 B`** (`.text$yc` `-960 → ~0 B`) | **`+248 B` to `+2,000 B`** (`.CRT$XCU` + VC8 zero-echoes), shifts `~360 B` `.data → .bss` | Restore non-constexpr initialization on those 62 globals so they match GOG `.bss` + `.text$yc` |
| **P3** | **Annotated EH-handler ICF splits (`36` groups) & `nxustream2` `+494 B` / late `LIBCMT:` `1,056 B`** | **`-500 B`** (main `.text`) + **`-500 B`** (`.text$x`) | **`-800 B`** (`.rdata$sxdata` + `.xdata$x`) + **`-1,232 B`** (`.data` `constpow`/`nlsdata2`/`strftime`) | Fix `MusicTrack::~MusicTrack` & `CSpeedTreeRT::operator delete` folding; check why `nxustream2` `StringToEnum`/`EnumToString` over-split (`+494 B`) and why `constpow`/`ftime64`/`ceil`/`floor` pulled late `LIBCMT:` members |

**Projected outcome after P0–P3:**
- **`.text`:** `+12,208 B` → **`±0–500 B`** (`< 0.01%`, eliminating all 3 extra raw pages!)
- **`.rdata`:** `-4,032 B` → **`±0–1,000 B`** (`.rdata$sxdata` `±0`, `.xdata$x` `±0`, `.CRT$XCU` closed by restoring the 62 `.text$yc` inits!)
- **`.data`:** `-1,248 B` → **`±0–400 B`** (`0 B` raw delta maintained!)
