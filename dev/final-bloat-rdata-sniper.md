# Final `.text` (`+1,360 B`) Bloat & `.rdata` (`-592 B` / `-656 B`) / `.data` (`-3,608 B`) Sniper Report

**Builds audited (read-only) vs GOG `DAOrigins.exe` (`1.05.13263.0`):**
- `smart_non_stray_16k`: zero-`/ORDER`, zero-`/INCLUDE` link (`DAOrigins.{exe,map}`) — `.text` **`+1,360 B`** (`VA SAME`), `.rdata` **`-656 B`** (`VA SAME`), `.data` **`-3,640 B`** (`-0x1000`, `369 B` of `.rdata` away from `VA SAME`), `exe_accuracy` `837,831 B` (`9.634%`).
- `median_va`: zero-`/ORDER`, zero-`/INCLUDE` link (`DAOrigins.{exe,map}`) — `.text` **`+1,440 B`** (`VA SAME`), `.rdata` **`-592 B`** (`VA SAME`), `.data` **`-3,608 B`** (`-0x1000`, **`+305 B`** of `.rdata` away from snapping `.data` to exact GOG `0x00BF0000`), `exe_accuracy` `840,282 B` (`9.662%`).

---

## 1. Closed-Form PE Section & Subsection Ledger (0 B Unexplained Residual)

### 1.1 PE Sections

| Section | GOG VA | Ours VA | GOG VSize | `smart_non_stray_16k` (Delta) | `median_va` (Delta) | Raw Delta |
|---|---|---|---:|---:|---:|---:|
| **`.text`** | `0x00401000` | `0x00401000` (**SAME**) | `7,177,898` | `7,179,258` (**`+1,360`**) | `7,179,338` (**`+1,440`**) | **`0 B`** |
| **`.rdata`** | `0x00ADA000` | `0x00ADA000` (**SAME**) | `1,134,880` | `1,134,224` (**`-656`**) | `1,134,288` (**`-592`**) | **`-4,096 B`** (`-1` page) |
| **`.data`** | `0x00BF0000` | `0x00BEF000` (`-0x1000`) | `383,720` | `380,080` (**`-3,640`**) | `380,112` (**`-3,608`**) | **`0 B`** |
| **`.tls`** | `0x00C4E000` | `0x00C4C000` (`-0x2000`) | `142` | `142` (**`0`**) | `142` (**`0`**) | **`0 B`** |

> **Page-snap threshold for `.data` (`0x00BF0000`):** `.rdata` raw size crosses from `0x115000` (`1,134,592 B`) to GOG's `0x116000` (`1,138,688 B`) as soon as `.rdata` VSize exceeds `1,134,592 B` — i.e., **`+305 B`** on `median_va` or **`+369 B`** on `smart_non_stray_16k`. Closing the `.CRT$XCU` deficit alone (`+492 B` / `+496 B`) immediately snaps **all three major sections (`.text`, `.rdata`, `.data`) to exact GOG VAs simultaneously!**

### 1.2 `.text` Subsections

| Subsection | GOG Span (VA) | `smart_non_stray_16k` (Delta) | `median_va` (Delta) | Notes |
|---|---:|---:|---:|---|
| **`.text` (main)** | `6,740,384` (`0x401000..0xA6E9A0`) | `6,742,144` (**`+1,760`**) | `6,742,224` (**`+1,840`**) | **All net `.text` bloat lives here** |
| **`.text$x`** | `390,944` (`0xA6E9A0..0xACE0C0`) | `390,672` (**`-272`**) | `390,720` (**`-224`**) | `-5` (`smart`) / `-4` (`median`) SafeSEH EH handlers vs GOG |
| **`.text$yc`** | `28,912` (`0xACE0C0..0xAD51B0`) | `28,800` (**`-112`**) | `28,752` (**`-160`**) | `-1` (`smart`) / `-2` (`median`) live `.CRT$XCU` initializers (`Object.cpp` `BlendNode::s_default` `-48 B` in `median`) |
| **`.text$yd`** | `17,658` (`0xAD51B0..0xAD96AA`) | `17,642` (**`-16`**) | `17,642` (**`-16`**) | `1,045` dynamic `atexit` destructors |
| **`.text$mn`** | `0` | `0` (`0`) | `0` (`0`) | None in VC8 |
| **Total `.text`** | **`7,177,898`** | **`7,179,258` (`+1,360`)** | **`7,179,338` (`+1,440`)** | Exact closed-form match (`+1760 - 272 - 112 - 16 = +1360`) |

> **Why `median_va` is `+80 B` larger than `smart_non_stray_16k` in `.text`:** Pure COMDAT/ICF pick-any winner shift between `Journal.cpp.obj` and `Attribute.cpp.obj` on `ECDynArray<Attribute<TlkString>>` (`+80 B` main `.text` + `+48 B` `.text$x` / `+1` SafeSEH handler / `+48 B` `.xdata$x`), partially offset by `Object.cpp.obj` losing `??__E?s_default@?$ECDynArray@UBlendNode@Animation@@@ECBase` (`-48 B` `.text$yc`, `-4 B` `.CRT$XCU`).

### 1.3 `.rdata` Subsections

| Subsection | GOG (B) | `smart_non_stray_16k` (Delta) | `median_va` (Delta) | Root Cause |
|---|---:|---:|---:|---|
| `.idata$5` (IAT) | `2,064` | `2,064` (`0`) | `2,064` (`0`) | Exact match |
| **`.CRT$XC*` (XCA..XCZ)** | `12,412` | `11,920` (**`-492`**) | `11,916` (**`-496`**) | **75%–84% of the entire `.rdata` deficit**: `-1` (`smart`) / `-2` (`median`) live slots (`-4/-8 B`) + **`-122` VC8 zero-echo slots (`-488 B`)** |
| `.CRT$XI*` | `36` | `36` (`0`) | `36` (`0`) | Exact match |
| `.CRT$XL*/XP*/XT* + pad` | `32` | `44` (`+12`) | `32` (`0`) | 16-byte alignment padding before `.rdata`; tracks `.CRT$XCU` mod 16 |
| **`.rdata` (main)** | `510,072` | `510,072` (**`0`**) | `510,120` (**`+48`**) | **Reached exact 0 B net in `smart_non_stray_16k`!** (Internal string/pool/table deltas nearly cancel) |
| `.rdata$T` (TLS dir) | `24` | `24` (`0`) | `24` (`0`) | Exact match |
| `.rdata$debug (+pad)` | `120` | `120` (`0`) | `104` (`-16`) | CodeView PDB path length (`smart_non_stray_16k` is 10 chars longer than `median_va`, hitting GOG's exact `120 B`) |
| `.rdata$r` (RTTI) | `215,640` | `215,656` (`+16`) | `215,656` (`+16`) | All `10,464` RTTI records & `2,384` type descriptors match (`208,455 == 208,455 B`); `+16 B` is pure BCA alignment padding |
| **`.rdata$sxdata`** | `17,464` | `17,444` (**`-20`**) | `17,448` (**`-16`**) | `4,361` (`smart`) / `4,362` (`median`) vs `4,366` GOG SafeSEH handlers (`-5` / `-4` C++ EH stubs; 5 non-C++ handlers equal) |
| `.rtc$*` (+pad) | `16` | `20` (`+4`) | `16` (`0`) | 8-byte alignment padding before `.xdata$x` |
| **`.xdata$x`** | `352,700` | `352,516` (**`-184`**) | `352,564` (**`-136`**) | Only **10** differing FuncInfo trees out of `4,361` (`+2` extra `+184 B`, `-7` missing `-408 B`, `1` size-diff `+32 B`, `+8 B` non-tree = `-184 B`) |
| `.idata$2..6` | `17,676` | `17,684` (`+8`) | `17,684` (`+8`) | Inter-section alignment pad |
| `.edata` | `6,624` | `6,624` (`0`) | `6,624` (`0`) | Exact match |
| **Total `.rdata`** | **`1,134,880`** | **`1,134,224` (`-656`)** | **`1,134,288` (`-592`)** | Exact closed-form match |

### 1.4 `.data` (Initialized + `.bss`)

| Sub-region | GOG (B) | `smart_non_stray_16k` (Delta) | `median_va` (Delta) | Notes |
|---|---:|---:|---:|---|
| Initialized `.data` (+pad) | `184,384` | `184,864` (`+480`) | `184,864` (`+480`) | `init_end = 184,844` + `20 B` pad; `??_R0` RTTI exact `0 B` |
| `.bss` (+`.bss$*`) | `199,336` | `195,216` (`-4,120`) | `195,248` (`-4,088`) | Missing/undersized static buffers & unreferenced globals |
| **Total `.data`** | **`383,720`** | **`380,080` (`-3,640`)** | **`380,112` (`-3,608`)** | Raw size **`188,416 == 188,416` (`0 B`)** |

---

## 2. Part 1 Sniper List: Closing the Final `+1,360 B` `.text` Bloat (`+1,760 B` Main `.text`)

### 2.1 High-Level Decomposition of Main `.text` (`+1,760 B`)

Opcode-masked fingerprinting (`exact_text_ledger.py`) matches **`33,184`** main `.text` blocks 1-to-1 against GOG (alignment pad delta `-81 B`). Late unextracted `LIBCMT:*` members are already **`0` blocks (`0 B`)**. The remaining main `.text` balance is driven by:
- **24 C++ COMDAT / ICF over-splits (`code_len >= 16 B`):** **`+3,179 B`** gross bloat (24 extra copies vs GOG).
- **C++ paired function size bloat (non-identical / COMDAT diffs):** **`+559 B`** gross (`Online::HttpRequest::~HttpRequest` `+160 B`, `CpuFeatures::DetectSSE/2` `+167 B`, `GFxASCharacter` `ghash_node::add` `+48 B`, `ThreadManager::SetThreadName` `+37 B`, `SmartData::Attribute::GetText` regalloc/COMDAT splits `+128 B`, `SynchSafePointer<MaterialShader>::operator=` `+16 B`, `GetTextInto` `+16 B`, minus small shrinks in `MapAbstraction::Neighbours` `-48 B`, `LogitechLCD` `-39 B`, `D3DStateCache::Flush` `-32 B`, `MaterialStateBuilderXML2::pop_back` `-32 B`).
- **Offset by `25` functions we fold *better* than GOG (`-2,683 B`):** e.g., `vector<ResourceName>::operator=` (`-400 B`), `PhysicsEntityReport::onEvent` (`-288 B`), `map<ECString, SynchSafePointer>::operator[]` (`-240 B`, also explains 1 missing EH tree!), `ECDynArray::RemoveAtSwap` (`-176 B`), `list::_Incsize` (`-160 B`), `ostream::sentry` ctor/dtor/`_Osfx` (`-339 B`), `Attribute::GetText` (`-288 B`).

**Crucial discovery on the 24 ICF over-splits (`+3,179 B`):** Direct disassembly & `FuncInfo` inspection proves that **>75% of all remaining `.text` bloat (`+2,431 B` across 18 of the 24 groups!) is NOT broken code** — it is **VC8 default `/OPT:ICF` (1–2 pass limit) failing to converge multi-hop identical COMDATs** rooted in:
1. Two 100%-identical `std::vector<T>::_Xlen` groups (`0x0073C990` [186 syms] vs `0x0087C5F0` [236 syms]) — **0 instruction diffs, 0 callee diffs!**
2. Two 100%-identical `std::list<T>::_Incsize` groups (`0x0062B600` vs `0x00469DB0`, plus `ChunkTile` `0x005CED40` vs `Morph` `0x0056A0D0`) — **0 instruction diffs, 0 callee diffs!**
3. Multi-hop `_Insert_n -> __ehhandler$ -> FuncInfo -> __catch$ -> _Umove/_Ufill` cycles (`ChunkTile.cpp.obj` vs `ObjectNodeVFXMesh.cpp.obj` — **0 instruction diffs, 0 callee diffs, 0 FuncInfo diffs!**).

### 2.2 Top 15 Actionable `.text` Bloat Culprits (Ranked by Byte Savings)

| Rank | Est. Savings | Category | `.obj` Owner(s) | Exact Symbol(s) & Root Cause | Fix Action |
|---:|---:|---|---|---|---|
| **1** | **`+944 B`** *(+`140 B` `.xdata$x`)* | Multi-hop EH/ICF split | `ChunkTile.cpp.obj` *(vs `ObjectNodeVFXMesh.cpp.obj` & `Morph.cpp.obj`)* | `vector<_List_position>::_Insert_n` (`+378 B`, `0x5cede0`), `__catch$` (`+218 B`, `+12 B`), `resize` (`+176 B`), `list<pair<ECString,VectorUA4f>>::_Incsize` (`+160 B`, `0x5ced40`). **All 6 `_Insert_n` callees, all 7 `__catch$` callees, and `FuncInfo` are 100% identical to `ObjectNodeVFXMesh`!** | Test `/OPT:ICF=10` (or align `ChunkTile.cpp` container order/winner so leaf helpers fold before pass 1). |
| **2** | **`+640 B`** *(+`48 B` `median` EH)* | COMDAT code divergence + ICF split | `Journal.cpp.obj` *(vs `Attribute.cpp.obj` & `GameModePartyPicker.cpp.obj`)* | `vector<Attribute<TlkString>>::operator=` (`+384 B`, `0x6f0fc0`; `382 B` vs GOG `362 B`), `_Copy_opt` (`+80 B`), `_Copy_backward_opt` (`+80 B`), `fill` (`+48 B`), `unchecked_copy` (`+48 B`); also `Resize` (`5 B` vs GOG `118 B`), `erase` (`127 B` vs `109 B`), `_Insert_n` (`450 B` vs `460 B`). Also causes the `+80 B` `smart` vs `median` drift! | Fix `Attribute<TlkString>` `vector` methods in `Journal.cpp` / `Attribute.h` so `Journal.cpp.obj` matches GOG's `362 B` `operator=` and `118 B` `Resize` and stops colliding with `Attribute.cpp.obj`. |
| **3** | **`+439 B`** | `_Incsize` ICF cascade | `CCPlaceable.cpp.obj` *(vs `CCArea.cpp.obj`)* | `list<Command*>::_Insert` (`+170 B`, `0x757e10`), `__catch$` (`+118 B`, `0x757eba`), `list(const&)` (`+119 B`, `0x75a1e0`), `ListQueue<Command*>` copy ctor (`+32 B`). Calls `_Incsize` bucket #1 (`0x62b600`) while `CCArea` calls bucket #2 (`0x469db0`)! | Collapses automatically if `_Incsize` buckets unify (`/OPT:ICF=10` or COMDAT winner alignment). |
| **4** | **`+368 B`** | `_Xlen` ICF cascade | `GdaTables.cpp.obj` *(vs `MoviePlayerInternal.cpp.obj`)* | `hash_map<ECString,int>::erase(first,last)` (`+192 B`, `0x5cc7f0`), `erase(key)` (`+112 B`, `0x5cce10`), `clear()` (`+64 B`, `0x5cc7b0`). `clear()` calls `_Assign_n` bucket #1 (`0x703910`) vs bucket #2 (`0x5718d0`) — downstream of `_Xlen`! | Collapses automatically if `_Xlen` buckets unify (`/OPT:ICF=10` or `GdaTables`/`MoviePlayerInternal` hash bucket alignment). |
| **5** | **`+288 B`** | `_Xlen` ICF cascade | `VertexElement.cpp.obj` / `CClientOptions.cpp.obj` *(vs `MessageRegistry.cpp.obj`)* | `vector<ECDynArray<T>>::erase` (`+112 B`), `_Unchecked_move_backward` (`+64 B`), `unchecked_copy` (`+64 B`), `fill` (`+48 B`). Calls `ECDynArray::operator=` bucket #1 (`0x4ace50`) vs bucket #2 (`0x6f1640`). | Collapses automatically if `_Xlen` / `vector::operator=` buckets unify. |
| **6** | **`+272 B`** | 1-pass ICF miss | `ECDynArray_CCParty.cpp.obj` *(vs `IGraphicsInternal.cpp.obj` & `Cutscene.cpp.obj`)* | `ECDynArray<void*>::DeleteAll` (`0x63b180`) vs `ECDynArray<uint>::DeleteAll` (`0x845ff0`): **0 opcode diffs, 0 callee diffs, identical `__ehhandler$` (`0xa994f8`) and `vector::resize` (`0x46dca0`)!** | Fold `ECDynArray_CCParty.cpp` back into `CCParty.cpp` or run `/OPT:ICF=10`. |
| **7** | **`+256 B`** | Unmatched STL helpers | `IAreaLayout.cpp.obj` | `std::_Fill<CollisionOutputParameter*>` (`+128 B`, `0x5d12a0`) + `std::_Copy_backward_opt<CollisionOutputParameter*>` (`+128 B`, `0x5d1320`) — unmatched in GOG! | Check `CollisionOutputParameter` triviality / `operator=` / `ECDynArray` resize in `IAreaLayout.cpp` so these fold or inline as in GOG. |
| **8** | **`+208 B`** | Unmatched STL helpers | `Renderer.cpp.obj` | `std::_Copy_backward_opt<ShaderParameter*>` (`+112 B`, `0x459f50`) + `std::_Fill<ShaderParameter*>` (`+96 B`, `0x45a150`) — unmatched in GOG! | Check `ShaderParameter` copy/assignment in `Renderer.cpp` (should match GOG's folded/inlined form). |
| **9** | **`+192 B`** *(+`32 B` `.xdata$x` + `.text$x`)* | Real COMDAT code bloat | `OnlineFeatures.cpp.obj` | `Online::HttpRequest::~HttpRequest` (`0x00489090` vs GOG `0x00484AE0`): **`256 B` (`250 B` code, 10 calls) vs GOG `96 B` (`89 B` code, 2 calls)** = **`+160 B` `.text`** + **`+32 B` `.xdata$x`** (the **ONLY** size-diffing EH tree in the entire 4,361-tree binary!). | Fix `Online::HttpRequest` member destructors / `~HttpRequest` inlining in `OnlineFeatures.cpp` / `HttpRequest.h`. |
| **10** | **`+167 B`** | Annotated code bloat | `CpuFeatures.cpp.obj` | `CpuFeatures::DetectSSE` (`0x004D2480`, `176 B` vs GOG `92 B`, `+84 B`) + `CpuFeatures::DetectSSE2` (`0x004D2530`, `176 B` vs GOG `93 B`, `+83 B`). | Check SEH `__try`/`__except` / `/GS` cookie codegen vs GOG (`92 B`/`93 B`). |
| **11** | **`+128 B`–`+272 B`** | COMDAT regalloc split | `EclipseGame_Main.cpp.obj`, `CClientExoApp.cpp.obj`, `CCCreatureTextHelpers.cpp.obj` *(vs `Attribute.cpp.obj`)* | `SmartData::Attribute<T,...>::GetText` (`0x004A1CA0`, `0x00613AB0`, `0x004A1D90`, `0x00489CB0`, `0x006BFB00`) + `GetTextInto` (`+16 B`): `mov esi, [esp+0x28]` vs `mov edi, ecx` prevents folding with `Attribute.cpp.obj` (`18` folded syms). | Align `Attribute<T>::GetText` header definition / declaration order so all TUs compile identical register allocation. |
| **12** | **`+96 B`** | `_Xlen` ICF cascade | `CClientOptions.cpp.obj` *(vs `ScriptVariableTable.cpp.obj` & `ObjectNodeCloth.cpp.obj`)* | `ECDynArray<pair<int,int>>::ECDynArray(uint)` (`0x5e3470` calls `resize` #1 `0x4c9340` vs `0x708890` calls `resize` #2 `0x5ac890`). | Downstream of `_Xlen` (`#1`/`#4`); collapses with `/OPT:ICF=10`. |
| **13** | **`+80 B`** | `_Xlen` ICF cascade | `ObjectNodeEmitterBlueprint.cpp.obj` *(vs `GameModePartyPicker.cpp.obj`)* | `ECDynArray<uint>::FindOrAppend` (`0x561340` calls `push_back` #2 `0x5da950` vs `0x76dc30` calls `push_back` #1 `0x6f1740`). | Downstream of `_Xlen`; collapses with `/OPT:ICF=10`. |
| **14** | **`+64 B`** | Non-folding callee | `Array.cpp.obj` *(vs `Object.cpp.obj`)* | `GraphicsStructures::Array<Vector3>::SetSize` (`0x5410a0`) vs `Array<Vector3f>::SetSize` (`0x5411e0`) vs `Array<Vector4f>::SetSize` (`0x543d00`): calls separate `SetCapacity` (`0x540ff0` vs `0x5410e0`). | Unify `SetCapacity` for 12-byte vs 16-byte `Array<T>` where GOG folds them. |
| **15** | **`+85 B`** | Annotated code bloat | `GFxASCharacter.cpp.obj` (`+48 B`) + `ThreadManager.cpp.obj` (`+37 B`) | `ghash_node<GFxEventId, garray<GASValue>>::add` (`0x0097F170`: `352 B` vs GOG `304 B`, `+48 B`); `ThreadManager::SetThreadName` (`0x004BBD70`: `144 B` vs GOG `107 B`, `+37 B`). | Fix `ghash_set::add` template body (`GFxASCharacter`) and SEH `__try`/`__except` in `ThreadManager::SetThreadName`. |

> **Bottom line on `.text`:** Fixing just **#2 (`Journal.cpp` `Attribute<TlkString>`), #6 (`ECDynArray_CCParty`), #7 (`IAreaLayout`), #8 (`Renderer`), #9 (`Online::HttpRequest::~HttpRequest`), #10 (`CpuFeatures`), #11 (`Attribute::GetText`), and #15 (`GFxASCharacter`/`ThreadManager`)** eliminates **`~+1,700 B` of pure C++ bloat** — driving `.text` right to **`0 B` vs GOG** even with default `/OPT:ICF`! Testing `/OPT:ICF=10` on top collapses `#1`, `#3`, `#4`, `#5`, `#12`, `#13` (`+2,199 B`!) as well (note: GOG itself used default `/OPT:ICF` so some splits like 2-copy `_Xlen` exist in GOG too; match GOG's exact copy count rather than over-folding past GOG!).

---

## 3. Part 2 Sniper List: Closing the Final `-592 B` / `-656 B` `.rdata` & `-3,608 B` `.data`

### 3.1 `.CRT$XC*` (`-492 B` `smart` / `-496 B` `median`: `-1/-2` Live, `-122` Zero-Echo Slots)

This single subsection accounts for **75% (`smart`) to 84% (`median`) of the entire `.rdata` deficit**. Closing just `+305 B` (`+77` slots) of `.CRT$XCU` immediately snaps `.data` to exact GOG VA `0x00BF0000`!

Using `tools/link/rdl/crt.py` + `crt_report.py` on `smart_non_stray_16k` (647 of 716 GOG live slots attributed; 59 GOG live + 174 zero slots = `+932 B` still unattributed in `?`), here are the **exact top per-TU `.CRT$XCU` deficits (GOG > ours)** and **over-emissions (ours > GOG)**:

#### Top Under-Emitting TUs (Adding These Closes the `-492 B` Deficit)

| Delta (`GOG - Ours`) | Unit | GOG (`live`, `zero`) | Ours (`live`, `zero`, `Pn`, `Pc`) | Root Cause / Action |
|---:|---|---:|---:|---|
| **`+932 B`** | `?` (unattributed GOG slots) | `59` live, `174` zero | `0`, `0` | Remaining ~59 unattributed GOG dynamic initializers (and their `174` zero echoes) — check against `dev/unattributed-crt-xcu-audit.md` |
| **`+304 B`** | `src/Animation/MovementAnimController.cpp` | `33` live, `87` zero | `22` live, `22` zero (`22`, `1`) | Missing `11` ordinary initializers & `~3` template statics (`22×1` vs `33×~3` zeros) |
| **`+220 B`** | `src/Game/CreatureProperties.cpp` | `7` live, `62` zero | `2` live, `12` zero (`2`, `6`) | Missing `5` ordinary initializers (with `6` template statics, `+5` ordinary inits adds `+35` slots = `+140 B` immediately!) |
| **`+140 B`** | `src/Game/CCCreature.cpp` | `3` live, `64` zero | `4` live, `28` zero (`4`, `7`) | GOG has `16` template statics (`4×16=64` zeros) vs ours `7` (`4×7=28`) — missing header reach for `9` `s_default` / `s_memberNames` template statics |
| **`+136 B`** | `src/Online/ContentManager.cpp` | `4` live, `56` zero | `4` live, `22` zero (`2`, `11`) | `Pn=2` vs GOG `Pn=4..8` (needs `4` ordinary initializers before template statics) |
| **`+128 B`** | `src/GameModes/GameModeExplore.cpp` | `16` live, `128` zero | `16` live, `96` zero (`16`, `6`) | Exact `k=16` match! GOG instantiates **`8`** template statics (`16×8=128`) vs ours **`6`** (`16×6=96`) -> adding 2 real template statics gives exact `+128 B`! |
| **`+96 B`** | `src/GUI/GuiFSCommand.cpp` | `17` live, `71` zero | `8` live, `56` zero (`8`, `7`) | Missing `9` ordinary initializers (likely split into another GUI TU) |
| **`+80 B`** | `src/Core/ECDynArray_Online.cpp` | `1` live, `20` zero | `1` live, `0` zero (`0`, `3`) | Split synthetic TU has `0` ordinary inits; GOG's `20` zeros come from the real Online TU owning those template statics |
| **`+72 B`** | `src/Animation/AnimBaseWield.cpp` | `7` live, `17` zero | `6` live, `0` zero (`6`, `0`) | Missing `1` ordinary init + `~2–3` template statics |
| **`+64 B`** each | `CameraControllerExplore.cpp` (`19/109` vs `16/96`), `Input.cpp` (`4/24` vs `4/8`, `Pc: 2 -> 6`), `LoadGameMessage.cpp` (`4/40` vs `4/24`, `Pc: 6 -> 10`), `MeshChunkXMLBuilder.cpp` (`16/16` vs `16/0`, `Pc: 0 -> 1`) | — | — | Clean `k`-multiple zero deficits (`Input.cpp`, `LoadGameMessage.cpp`, `MeshChunkXMLBuilder.cpp` have **exact** `k` matches!) |
| **`+48 B` / `+40 B`** | `GameModeLoading.cpp` (`+48 B`, `k=4`, `Pc: 7 -> 10`), `AnimationManager.cpp` (`+40 B`), `StreamDataXMLBuilder.cpp` (`+40 B`, `k=10`, `Pc: 0 -> 1`) | — | — | Clean `k`-multiple zero deficits |

#### Top Over-Emitting TUs (Masking Additional Deficit — Trim While Fixing Above)

| Delta (`GOG - Ours`) | Unit | GOG (`live`, `zero`) | Ours (`live`, `zero`, `Pn`, `Pc`) | Root Cause |
|---:|---|---:|---:|---|
| **`-252 B`** | `src/Resources/ModuleResourceManager.cpp` | `2`, `7` | `9`, `63` (`9`, `7`) | `7` extra ordinary inits × `7` template statics (`+56` extra zeros) |
| **`-212 B`** | `src/GUI/GUIPaperdollScene.cpp` | `3`, `0` | `4`, `52` (`4`, `13`) | Over-instantiating `13` template statics (GOG `0`) |
| **`-168 B`** | `src/Rendering/TextureManager.cpp` | `14`, `33` (`k=11`, `3` statics) | `12`, `77` (`11`, `7`) | `7` template statics vs GOG `3` (`+44` extra zeros) |
| **`-132 B`** | `src/GUI/ScaleformManager.cpp` | `7`, `0` | `5`, `35` (`5`, `7`) | `7` template statics vs GOG `0` (`+35` extra zeros) |
| **`-116 B`** | `src/App/EclipseGame_Main.cpp` | `9`, `41` | `16`, `63` (`9`, `7`) | `7` extra kept COMDATs + `+22` extra zeros |
| **`-92 B` / `-84 B`** | `src/Game/CCCombatData.cpp` (`-92 B`: `k=5, Pc=7` vs GOG `3, 14`), `src/GameModes/GameModeDialog.cpp` (`-84 B`: `k=10, Pc=7` vs GOG `10, 49`) | — | — | Extra template static instantiations via over-broad includes |

### 3.2 `.xdata$x` (`-184 B` `smart` / `-136 B` `median`) & `.rdata$sxdata` (`-20 B` / `-16 B`)

Every single byte of the **`-184 B` `.xdata$x`** and **`-20 B` `.rdata$sxdata`** (`4,356` vs `4,361` FuncInfo trees) is accounted for by **exactly 10 trees**:

| Delta (`.xdata$x`) | Kind | Address | Function / Owner | Cause & Fix |
|---:|---|---|---|---|
| **`+140 B`** | Extra tree | `0x00BDD2BC` | `FacialAnimationPlayer.cpp.obj` `vector<PoseEntry>::_Insert_n` | Extra FuncInfo tree (GOG folds or omits unwind states for `0x0084F1A0`) |
| **`+44 B`** | Extra tree | `0x00BE26E4` | `002-NXU_tinyxml.obj.obj` `NXU::TiXmlText::TiXmlText(const char*)` | Prebuilt NXU TinyXML build difference (`dev/nxu-patch-plan.md`) |
| **`+32 B`** | Size diff | `0x00B98C9C` | `OnlineFeatures.cpp.obj` `Online::HttpRequest::~HttpRequest` | Same root cause as `.text` #9 (`250 B` vs `89 B` — extra unwind states!) |
| **`-88 B`** | Missing tree | GOG `0x00BE77C0` | `0x00A53880` `std::vector<?>::vector` (Pathfinding `FineSearch`) | Missing/folded `vector` ctor EH tree in `FineSearch.cpp` |
| **`-60 B`** | Missing tree | GOG `0x00BD6738` | `0x007D9F30` `std::_Tree<wstring, FollowerAniHackEntry>::_Erase` | Missing/folded `_Erase` EH tree in `Cutscene.cpp` |
| **`-52 B`** | Missing tree | GOG `0x00BBBC2C` | `0x00654B50` `CVirtualMachineCommands::GETTLKTABLESTRING` (`ScriptCommand.cpp`) | Ours over-folded EH handler with another `CVirtualMachineCommands` handler (GOG kept distinct unwind thunk) |
| **`-52 B`** | Missing tree | GOG `0x00BBBDA0` | `0x00657B40` `CVirtualMachineCommands::SETLOCALRESOURCE` (`ScriptCommand.cpp`) | Same — ours folded EH handler where GOG unwound a wrapper thunk |
| **`-52 B`** | Missing tree | GOG `0x00BBC164` | `0x00655E90` `RESOURCETOSTRING` + `0x0065ECB0` `PLAYMOVIE` (`ScriptCommand.cpp`) | Same — ours folded EH handler where GOG unwound a wrapper thunk |
| **`-52 B`** | Missing tree | GOG `0x00BC21AC` | `0x00AD1310` (`.text$yc` dynamic initializer) | Missing dynamic initializer EH tree (paired with `.text$yc` `-112 B`) |
| **`-52 B`** | Missing tree | GOG `0x00BDA788` | `0x00810A60` `map<ECString, SynchSafePointer<AnimationTree>>::operator[]` (`AnimationManager.cpp`) | Ours folded `0x00810A60` with `0x00458D60` (`FrameBufferEffects.cpp`, `-240 B` in `.text`!) |
| **`+8 B`** | Non-tree | — | ThrowInfo / alignment (`3,264` vs `3,256 B`) | Alignment padding |
| **`-184 B`** | **Total** | | **`+184 + 32 - 408 + 8 = -184 B`** (`-5` SafeSEH handlers = `-20 B` `.rdata$sxdata`) | Exact to the byte! |

### 3.3 `.rdata` (Main) (`0 B` Net in `smart_non_stray_16k`, `+48 B` in `median_va`)

`.rdata` (main) has converged from `-2,504 B` (Wave 18) all the way to **`0 B` net (`510,072 == 510,072 B`)** in `smart_non_stray_16k`!
- Verified already present in `smart_non_stray_16k`:
  - `ATL_unit_01.cpp.obj` `ATL::CRegParser` keywords (`L"Delete"`, `L"NoRemove"`, `L"ForceRemove"`, `L"Val"`, `L"S"`, `L"M"`, `L"D"`, `L"B"` + 8 pointer constants at `0x00AEB8F4..0x00AEB964`).
  - `ScriptDebugger.cpp.obj` wide strings (`L"[EventType: %i]"`, `L"OBJECT_SELF"`, `L"%s <- %s"`, `L"void"`, `L"object"`, `L"string"`, `L"int"` at `0x00B55F00..0x00B56470`).
- Remaining `.rdata` (main) work is purely **internal parity** (replacing remaining extra Scaleform/TinyXML/vftable bytes with any remaining missing GOG constant tables like `SaveLoadProxy` ascending IDs or `D3D` format tables — keep net `.rdata (main)` near `0 B`).

### 3.4 `.data` (`-3,640 B` `smart` / `-3,608 B` `median`: Init `+480 B`, `.bss` `-4,120 B`)

- **`.data` (VA snap):** Does **NOT** require fixing `.bss` to snap `.data` VA from `0x00BEF000` to `0x00BF0000` — that VA is controlled purely by `.rdata` crossing `1,134,592 B` (`+305 B` on `median_va` / `+369 B` on `smart_non_stray_16k`)!
- **`.data` VSize (`-3,608 B`):** Driven by **`.bss` (`-4,088 B` to `-4,120 B`)** minus **initialized `.data` (`+480 B`)**. Major `.bss` under-sizing / missing static buffers sit in:
  - `GUIMap` / `CCPlaceable` / `ResumeGameMessage` / `ModuleResourceManager` (`0x00C32A50..0x00C37364`, multiple `~1–2 KB` gaps)
  - `IPlatform` / `GraphicsStructures` / `M2DA` / `CCArea` / `GameMode` (`0x00C1D3AC..0x00C35A34`, multiple `~1.1–1.6 KB` gaps)
  - `FxName` (`49,168 B` hash table), `OnlineFeatures` (`28,436 B`), `ScriptVariableNames` (`16,452 B`), `SQProgramBuilderXML2` (`16,384 B`) are present and large; verify exact struct sizes/array bounds of remaining global buffers to close the final `-4.1 KB` `.bss` gap.

---

## 4. Recommended 3-Step Execution Order to Hit `.text = 0 B`, `.rdata = 0 B`, `.data VA = 0x00BF0000`

1. **Snap `.data` to `0x00BF0000` immediately (+305 B `.rdata`):** Close the clean `k`-multiple `.CRT$XCU` zero deficits in `GameModeExplore.cpp` (`+128 B`, `Pc: 6->8`), `CCCreature.cpp` (`+140 B`), `Input.cpp` (`+64 B`, `Pc: 2->6`), `LoadGameMessage.cpp` (`+64 B`, `Pc: 6->10`), `MeshChunkXMLBuilder.cpp` (`+64 B`), `GameModeLoading.cpp` (`+48 B`), and `StreamDataXMLBuilder.cpp` (`+40 B`) -> **`+548 B` `.CRT$XCU`** closes `-492 B` to `~0 B` and snaps `.data` to exact GOG VA `0x00BF0000`!
2. **Close `.text` `+1,360 B -> 0 B`:** Fix the 7 concrete C++ code/COMDAT bugs (`Journal.cpp` `Attribute<TlkString>` `+640 B`, `ECDynArray_CCParty.cpp` `+272 B`, `IAreaLayout.cpp` `+256 B`, `Renderer.cpp` `+208 B`, `OnlineFeatures.cpp` `~HttpRequest` `+192 B` + `-32 B` `.xdata$x`, `CpuFeatures.cpp` `+167 B`, `Attribute::GetText` regalloc `+128 B`, `GFxASCharacter`/`ThreadManager` `+85 B`) and evaluate `/OPT:ICF` convergence on `ChunkTile`/`CCPlaceable`/`GdaTables`.
3. **Close `.xdata$x` `-184 B -> 0 B`:** Restore the 3 `ScriptCommand.cpp` EH wrapper unwinds (`+156 B`), `Cutscene.cpp` `_Erase` (`+60 B`), `FineSearch.cpp` `vector` (`+88 B`), and trim `FacialAnimationPlayer` (`-140 B`) + `~HttpRequest` (`-32 B`).
