# `.bss` (`-4,192 B`) & `.data` (`+544 B` / `+576 B`) Closure Sniper Report

**Builds audited (read-only) vs GOG `DAOrigins.exe` (`1.05.13263.0`):**
- `smart_non_stray_16k` (`C:\project\DAODecomp-claude-parity\build\no-order-audit\smart_non_stray_16k\DAOrigins.{exe,map}`):
  - `.data` VA `0x00BEF000` (GOG `0x00BF0000`, `-0x1000`), Raw `188,416 == 188,416 B` (**`0 B`**), VSize `380,072` vs GOG `383,720` (**`-3,648 B`**).
  - Initialized `.data` (+4 B boundary pad to `.bss`): `184,928` vs GOG `184,384` (**`+544 B`**).
  - `.bss` (`.bss` + `.bss$eg0` + `.bss$inf1` + `.bss$inf2`): `195,144` vs GOG `199,336` (**`-4,192 B`**).
- `median_va` (`C:\project\DAODecomp-claude-parity\build\no-order-audit\median_va\DAOrigins.{exe,map}`):
  - `.data` VSize `380,104` vs GOG `383,720` (**`-3,616 B`**): Initialized `.data` `184,960` (**`+576 B`**), `.bss` `195,144` (**`-4,192 B`**).
- *Continuity vs `dev/final-bloat-rdata-sniper.md` (`+480 B` init / `-4,088 B`..`-4,120 B` `.bss`):* Subsequent merges (`g10-ecdynarray-h-and-paperdoll`, `g10-online-features-115-oob-and-material-pass`) shifted `.data` init by `+64 B` (`+480 -> +544 B`) and `.bss` by `-72 B` (`-4,120 -> -4,192 B`) on `smart_non_stray_16k` while keeping raw `.data` exact (`188,416 B`).

---

## 1. Closed-Form `.data` (Initialized) Ledger (`+544 B` `smart` / `+576 B` `median`, 0 B Residual)

### 1.1 Exact Byte-Class Partition (0 B Unexplained Residual)

Every byte of initialized `.data` (`GOG 0x00BF0000..0x00C1D040 = 184,384 B`, `smart 0x00BEF000..0x00C1C260 = 184,928 B`, `median 0x00BEF000..0x00C1C280 = 184,960 B`) partitions with **0 B residual**:

| Byte Class | GOG (B) | `smart_non_stray_16k` (Delta) | `median_va` (Delta) | Root Cause |
|---|---:|---:|---:|---|
| **RTTI `??_R0` TypeDescriptor payload (4-aligned)** | `153,296` *(2,384 TDs)* | `153,296` (**`0`**) | `153,296` (**`0`**) | All 2,384 TypeDescriptors match exact size (3 hash/local-class name diffs only, 0 B delta) |
| **`__bad_alloc_Message` (`"bad allocation"`) pointers** | `392` *(98 ptrs)* | `1,088` (**`+696`**, *272 ptrs*) | `1,088` (**`+696`**, *272 ptrs*) | **`+174` extra per-TU copies of VC8 `<exception>`'s `static const char *_bad_alloc_Message`!** (`+121` in Scaleform `+484 B`, `+53` outside Scaleform `+212 B`) |
| **RTTI `??_R0` 8-byte alignment pad** | `1,224` | `1,308` (**`+84`**) | `1,332` (**`+108`**) | Pure TU/symbol ordering alignment (`8n+4` TDs followed by 8-aligned items; explains `+24 B` of the `+32 B` `median` vs `smart` gap) |
| **Other zero/alignment runs** | `200` | `192` (**`-8`**) | `184` (**`-16`**) | Inter-object alignment padding |
| **Other non-zero initialized `.data`** | `29,272` | `29,044` (**`-228`**) | `29,060` (**`-212`**) | Net of extra CRT/Scaleform/Fesl tables minus missing/cross-section tables (Section 1.3) |
| **TOTAL initialized `.data`** | **`184,384`** | **`184,928` (`+544`)** | **`184,960` (`+576`)** | **Exact `0 + 696 + 84 - 8 - 228 = +544 B`** (`0 + 696 + 108 - 16 - 212 = +576 B`) |

### 1.2 #1 Root Cause of the `.data` Init Surplus: `__bad_alloc_Message` (`+696 B`, `+174` Copies)

VC8's `<exception>` declares `static const char *_bad_alloc_Message = "bad allocation";` (a non-`const` pointer, so each TU that includes `<new>`/`<exception>`/`<vector>`/`<string>` emits a 4-byte non-COMDAT `.data` relocation pointing to `"bad allocation"` — GOG `0x00ADDC70`, `smart` `0x00AE0D24`, `median` `0x00AE0D1C`).

| Region | GOG Ptrs (B) | `smart` Ptrs (B) | Delta | Action |
|---|---:|---:|---:|---|
| **Scaleform (`src/ThirdParty_Scaleform/*.cpp`)** | `39` (`156 B`) | `160` (`640 B`) | **`+121` (`+484 B`)** | **Single largest `.data` init fix in the repo!** Scaleform uses `GArray`/`GHash`, not STL; 121 Scaleform TUs pull in `<new>`/`<exception>` unnecessarily via our Scaleform headers/PCH. |
| **Engine / Fesl / CRT (non-Scaleform)** | `59` (`236 B`) | `112` (`448 B`) | **`+53` (`+212 B`)** | Trimming unneeded `<new>`/`<vector>`/`<string>` header reach in non-STL Engine/Fesl TUs closes the remaining `+212 B`. |
| **Total `__bad_alloc_Message`** | **`98` (`392 B`)** | **`272` (`1,088 B`)** | **`+174` (`+696 B`)** | Removing just the `+121` Scaleform copies (`-484 B`) drops `.data` init from `+544 B` to **`+60 B`** immediately! |

*(Note: `smart` and `median` contain the exact same `.data` symbol set — 0 symbol differences; their `+32 B` delta is purely alignment padding from link order.)*

### 1.3 Actionable Non-TD, Non-`__bad_alloc_Message` `.data` Init Diffs (`-236 B` Net: `-228 B` Non-Zero, `-8 B` Zero)

| Delta (B) | Symbol / Table | Owner (`.obj` / TU) | Root Cause & Fix |
|---:|---|---|---|
| **`+108 B`** | `__LDenorm`, `__LEps`, `__LInf`, `__LNan`, `__LSnan`, `__LRteps`, `__LXbig` (`0x00C1BCF0..0x00C1BD5B`) | `libcpmt:xlvalues.obj` | **Extra CRT member NOT in GOG!** Verified by byte scan: `libcpmt:xfvalues.obj` (`104 B` at GOG `0x00C14FA8`) and `libcpmt:xvalues.obj` (`136 B` at GOG `0x00C15010`) exist in GOG, while `xlvalues.obj` (`+108 B` `.data` + `+8 B` `.bss`) does not. Eliminate `long double` `<limits>`/`<cmath>` pulls. |
| **`+44 B`** | `g_gfxStandardMemberTable` (`1,316 B` vs GOG `1,272 B` at `0x00C19850`) | `src/ThirdParty_Scaleform/GFxASCharacter.cpp` | Oversized standard-member record array (`+44 B`). |
| **`+40 B`** | `DirtySDK::g_protoUpnpStateCmds` (`pva=0x00BF1290`, `refs=0`) | `src/ThirdParty_DirtySDK/ProtoUpnp.cpp` | Unreferenced non-`const` `.data` array; make `const` (moves to `.rdata`) or remove if dead. |
| **`+24 B`** | `PHYXMLUnusedNames::s_Density`, `s_Volume`, `s_GROUP_MASK_*` (`6 × 4 B`) | `src/Physics/PHYToXMLBuilder.cpp` | 6 unpaired 4-byte string pointers (`refs=0`). |
| **`-16 B`** | `FixedArray<Math::Vector4f>::s_default` (GOG `.data` `0x00BF4CF0`, ours `.bss` `0x00C2E700`) | `src/Math/Geometry.cpp` | **Wrong section:** GOG statically initializes in `.data`; ours zero-inits in `.bss` (`-16 B` `.data`, `+16 B` `.bss`). |
| **`-12 B`** | `AnimWeightRequests::s_defaultRequest` (GOG `.data` `0x00C11C50`, ours `.bss` `0x00C3707C`) | `src/Animation/AnimWeightRequests.cpp` | **Wrong section:** GOG statically initializes in `.data`; ours puts in `.bss` (`-12 B` `.data`, `+12 B` `.bss`). |
| **`-8 B`** | Static after `PointUA4f::GetOne` guard (GOG `.data` `0x00BF20D4`, ours `.bss` `0x00C242E8`) | `src/Rendering/ShadowMaps.cpp` | **Wrong section:** GOG statically initializes in `.data`; ours puts in `.bss` (`-8 B` `.data`, `+8 B` `.bss`). |
| **`-200 B..+150 B`** | `FeslCore` legacy command tables (`0x00BF1094..0x00BF1B70`), `GFxFontGlyphPacker` / `GFxTagLoaders`, `PHYToXMLBuilder` `SetShapeCollisionMask`, `DragonAgeGUISystem` / `GameModeExplore` `s_classInfo` | `FeslCore.cpp`, `GFxTagLoaders.cpp`, `GFxFontGlyphPacker.cpp`, `PHYToXMLBuilder.cpp`, `DragonAgeGUISystem.cpp` | Remaining minor table-layout and `s_classInfo` discrepancies (sum with CRT/NXU diffs to `-412 B`, closing `-236 B` net). |

---

## 2. Closed-Form `.bss` Ledger (`-4,192 B`, 0 B Residual)

### 2.1 High-Level Closed-Form Breakdown (`smart_non_stray_16k` & `median_va` Identical)

Pairing all `1,728` `.bss` map symbols + `1,339` referenced static atoms yields **`2,696` unique GOG `.bss` anchors** (`2,419` exact-size matches). Every byte of the **`-4,192 B`** deficit (`195,144 - 199,336`) is accounted for with **0 B residual**:

| Component | Count | Delta (B) | Notes |
|---|---:|---:|---|
| **Swapped / moved static blocks** *(same bytes in both images, different neighboring public anchor)* | `10` pairs | **`+68`** | Includes the **`4,096 B` `007-NXU_helper.obj.obj` `_keyValue[2048] + _keyBuffer[2048]`** phantom (`+4,092 B` after `Event.cpp` vs `-4,096 B` after `CLCDOutput.cpp` -> net `-4 B` align!), `FrameBufferEffect` `256 B` (`+260` vs `-256` -> `+4 B`), `TokenStringObserver` `ECDynArray<TokenPath>::s_default` (`+140` vs `-112` -> `+28 B`), `Console` (`+64` vs `-36` -> `+28 B`), `GUICommunityFeatures`/`CCWayPoint`/`GUILogin`/`ArmyControl`/`ScaleformManager`/`PhysicsCloth` (`+12 B` net). |
| **True missing / undersized `.bss` blocks** *(Table 2.2)* | `154` intervals | **`-5,657`** | **Top 3 blocks alone = `-4,015 B` (95.8% of the net `.bss` deficit)!** |
| **True oversized / extra paired `.bss` intervals** *(Table 2.3)* | `104` intervals | **`+982`** | Led by CRT `491-m.obj __cflush` (`+264 B`), `Journal` (`+52 B`), `006-NXU_hull` (`+28 B`), `EclipseGame_Main` (`+24 B`), `PlatformWin32` (`+24 B`), `LodManager` (`+16 B`). |
| **Unpaired extra `.bss` atoms** *(excl. `TokenStringObserver` `140 B` above)* | `75` atoms | **`+379`** | Dominated by CRT/libcpmt (`+325 B`: `libcpmt:wlocale.obj` `+76 B`, `449-m.obj` `+44 B`, `093-m.obj` `+37 B`, `libcpmt:xlocale.obj` `+36 B`, `007-m`/`261-m`/`nlsdata2` `+72 B`, `libcpmt:*values` `+24 B`) + `LightManagerDefault` `UnitW` (`+24 B`) + `EclipseGFxImageLoader` (`+20 B`) + `DirtyLibWin` (`+8 B`). |
| **Cross-section globals** *(ours `.bss` -> GOG `.data` init)* | `3` atoms | **`+36`** | `Geometry.cpp` `FixedArray<Vector4f>::s_default` (`+16 B`), `AnimWeightRequests.cpp` `s_defaultRequest` (`+12 B`), `ShadowMaps.cpp` (`+8 B`). |
| **TOTAL `.bss` DELTA** | | **`-4,192`** | **Exact closed-form sum: `+68 - 5,657 + 982 + 379 + 36 = -4,192 B`!** |

> **Debunked phantom (`0 B` real delta):** Earlier map-only audits flagged `Event.cpp` (`+4,092 B`) and `CLCDOutput.cpp` (`-4,096 B`). COFF section inspection proves **`007-NXU_helper.obj.obj` owns a `4,104 B` non-COMDAT `.bss` section** (`_keyValue` `2,048 B` @ `+0`, `_keyBuffer` `2,048 B` @ `+2048`, `NXU::gSaveCooked` @ `+4096`). Neither `Event.cpp` nor `LogitechLCD/CLCDOutput.cpp` has any missing `4 KB` buffer!

### 2.2 Top Actionable Missing / Undersized `.bss` Blocks (`-5,657 B` Total)

| Rank | Missing (B) | GOG VA Range | Owning TU (Proven Anchor / Refs) | Kind | Exact Forensic Detail & Fix |
|---:|---:|---|---|---|---|
| **1** | **`-2,596 B`** | `0x00C1DBE4..0x00C1E608` | `src/ThirdParty_DirtySDK/DirtyNetWin.cpp` *(between `DirtySDK::g_socketState` `0x00C1DBE0` and `DirtyNet.cpp` `g_socketInAddrBuf` `0x00C1E608`, 0 B gaps on both neighbors)* | Unreferenced static buffer (`0` reloc refs) | **`61.9%` of the entire net `.bss` deficit in ONE TU!** Static `0xA24`-byte buffer (unused/debug/host-lookup static in EA DirtySDK `dirtynetwin.c`) immediately following `SocketState *g_socketState`. |
| **2** | **`-1,047 B`** | `0x00C2B5A1..0x00C2B9B8` | `src/Rendering/IGraphicsInternal.cpp` / `src/App/ECLog.cpp` boundary *(between `ThreadManager` `0x00C2B59C` + `bool g_fullscreen` `0x00C2B5A0` and `ECLog::s_iniPath[260]` `0x00C2B9B8`)* | Unreferenced static buffer (`0` reloc refs; `3 B` pad + `1,044 B`) | **`25.0%` of net `.bss` deficit!** Likely a `1,024 B` (`wchar_t[512]` / `char[1024]`) + `20 B` static buffer in `ECLog.cpp` or the TU owning `g_fullscreen` (note: in GOG, `g_fullscreen` sits at `0x00C2B5A0` next to `ThreadManager`/`ECLog`, 50 KB away from `IGraphicsInternal::g_gameRenderingEnabled` at `0x00C1F370`!). |
| **3** | **`-372 B`** | `0x00C33928..0x00C33A9C` | `src/GUI/DragonAgeGUISystem.cpp` *(right after the 4×`56 B` `MapWithDescriptor` globals `DAT_00c33848..DAT_00c338f0`, before `LoadGameMessage.cpp` `0x00C33A9C`)* | Unreferenced static block (`0` reloc refs) | **`8.9%` of net `.bss` deficit!** **Ranks 1–3 sum to `-4,015 B` (`95.8%` of the `-4,192 B` net deficit)!** |
| **4** | **`-200 B`** | `0x00C1F37C..0x00C1F3C0` (`-68 B`) + `0x00C1F4AC..0x00C1F530` (`-132 B`) | `src/Rendering/LightState.cpp` | Unreferenced static buffers (`0` reloc refs) | Immediately follow `LightState::s_defaultIrradiancePtr` (`0x00C1F378`) and `g_lightStateVec4Array14` (`0x00C1F490`). |
| **5** | **`-168 B`** *(3×`-56 B`)* | `0x00C2B08C..0x00C2B0C8` (`OfferManager`), `0x00C316C0..0x00C316F8` (`SpeedTreeForest`), `0x00C327B0..0x00C327E8` (`ChunkTile`) | `src/Online/OfferManager.cpp`, `src/Rendering/SpeedTreeForest.cpp`, `src/World/ChunkTile.cpp` | **Missing dynamic-init `ECString` globals** (`L"paperdoll"` + `L"player"`) | **DOUBLE WIN (`.bss` + `.CRT$XCU` + `.text$yc` + `.text$yd`)!** GOG `.text$yc` proves `0x00ACE9A0` (`OfferManager`), `0x00ACF5A0`/`0x00ACF5C0` (`SpeedTreeForest`), and `0x00AD0180`/`0x00AD01A0` (`ChunkTile`) each construct `ECString(L"paperdoll")` (`28 B`) + `ECString(L"player")` (`28 B`) = `56 B` (from a shared header `static const ECString`). None of these 3 pairs exist in `src/` yet! |
| **6** | **`-136 B`** | `0x00C2A908..0x00C2A990` | `src/Online/OnlineFeatures.cpp` | Referenced missing globals (`REFS: 0x00C2A908, 0x00C2A948` from `OnlineFeatures.cpp`) | Two missing/moved globals between `ECDynArray<ErfSource*>::s_default` (`0x00C2A8D8`) and `ECDynArray<AddInRecord>::s_default` (`0x00C2A990`). |
| **7** | **`-148 B`** | `0x00C3F960` (`-60`), `0x00C3F59C` (`-48`), `0x00C3EE44` (`-24`), `0x00C3EF2C` (`-16`) | CRT (`162-m.obj`, `368-m.obj`, `007-m.obj`, `449-m.obj`) | CRT library build / unreferenced internal statics | Offset by `+452 B` extra CRT `.bss` (Table 2.3). |
| **8** | **`-56 B`** | `0x00C2B2F8..0x00C2B330` | `src/Online/ContentManager.cpp` / `PRCContent.cpp` | Referenced globals (`REFS: 0x00C2B2F8, 0x00C2B314`) | `DAT_00c2b314` (`L"paperdoll"`) / sibling `L"player"` placement gap after `DAT_00c2b2f0`. |
| **9** | **`-40 B`** | `0x00C1DA28..0x00C1DA50` | `src/ThirdParty_Fesl/ConnectionManagerImpl.cpp` | Unreferenced static (`0` reloc refs) | Immediately after `DAT_00C1DA20` (`ConnectionManagerImpl*`), before `DirtyLibWin::g_netCrit`. |
| **10** | **`-32 B`** | `0x00C3EC48..0x00C3EC58` (`-16 B`) + `0x00C3EC68..0x00C3EC78` (`-16 B`) | `src/ThirdParty_PhysX/PhysX_unit_01.cpp` | Referenced globals (`fn@0x008DB5F0`, `fn@0x008DF220`) | Missing tail fields / globals after `DAT_00C3EC3C` (`GlobalContext`) and `DAT_00C3EC64`. |
| **11** | **`-24 B`** | `0x00C326D4..0x00C326EC` | `src/World/ChunkManager.cpp` | Unreferenced static (`0` reloc refs) | Between `ChunkManager::s_globalFlags` and `FixedArray<IRoomLayout*>::s_default`. |
| **12** | **`-20 B`** each | `0x00C3166C..0x00C31680` (`SpeedTreeForest`), `0x00C4BDE8..0x00C4BDFC` (`ScaleformRenderer`) | `SpeedTreeForest.cpp`, `ScaleformRenderer.cpp` | Unreferenced statics (`0` reloc refs) | After `g_debugSpeedTreeWorldTime` and `g_scaleformVertexCacheEnabled`. |
| **13** | **`-16 B`** | `0x00C1D1A4..0x00C1D1B4` | `src/Resources/ECResMan.cpp` | **Missing dynamic-init global** (`0x00ACE1E0` `.text$yc`, `0x00AD5200` `.text$yd`) | `ECDynArray`/vector right after `g_resourceSourceSkipNames` (`0x00C1D194`). |
| **14** | **`-776 B`** | `135` remaining gaps (`1 B..17 B` each) | `OnlineFeatures` (`-17`), `ADNodeShadowCasterAffinity` (`-16`), `TextureInternal` (`-16`), `Renderer` (`-15`), `PlatformWin32` (`-12`), `LightManagerDefault` (`-12`), `QueuePopFront` (`-12`), `ScriptVariableKey` (`-12`), `Math` (`-12`), `ThreadedGraphicsDriver` (`-12`), `ChunkManager` (`-12`), + 124 tiny alignment/pad gaps (`-658 B`) | Alignment padding & tiny statics | Closes naturally as object order and padding converge. |

### 2.3 Top Extra / Oversized `.bss` Contributors (`+1,465 B` Gross: `+982` Paired + `+379` Unpaired + `+36` Cross + `+68` Swap Net)

| Extra (B) | Symbol / Unit | Root Cause & Fix |
|---:|---|---|
| **`+452 B`** *(net CRT `.bss`)* | `491-m.obj __cflush` (`+264 B`), `libcpmt:wlocale.obj` (`+76 B`), `449-m.obj` (`+44 B`), `093-m.obj` (`+37 B`), `libcpmt:xlocale.obj` (`+36 B`), `libcpmt:{xf,x,xl}values` (`+24 B`), `LIBCMT:nlsdata2.obj ___lc_handle` (`+24 B`), `467-m`/`ncommode`/`<common>` (`+68 B`), minus CRT neg (`-148 B`..`-216 B`) | Extra `libcpmt` locale/values members pulled in by our C++ `<iostream>`/`<locale>`/`<limits>` includes. Trimming `libcpmt:wlocale`/`xlocale`/`xlvalues` recovers `+120 B` `.bss` and `+108 B` `.data`! |
| **`+52 B`** | `Journal.cpp.obj` `ECDynArray<ConversationRecord*>::s_default` (`g=4, o=56`) | Trailing static / guard bytes in `Journal.cpp.obj`. |
| **`+36 B`** | `Geometry.cpp` (`+16 B`), `AnimWeightRequests.cpp` (`+12 B`), `ShadowMaps.cpp` (`+8 B`) | Cross-section: statically initialized in GOG `.data`, zero-initialized in ours `.bss`. |
| **`+28 B`** each | `TokenStringObserver.cpp` `ECDynArray<TokenPath>::s_default` (`140 B` vs GOG `112 B` gap), `Console.cpp` `Console::s_result` (`+64` vs `-36`), `006-NXU_hull.obj` `NXU::countpolyhit` (`+28 B`) | Check `sizeof(SmartData::TokenPath)` (`140` vs `112 B` = `5` vs `4` `ECString`s!) and `Console::s_result` static neighbors. |
| **`+24 B`** each | `EclipseGame_Main.cpp` (`0x00C1D1F0`), `PlatformWin32.cpp` `g_splashScreen` (`g=4, o=28`), `LightManagerDefault.cpp` `UnitW` (`s_vector` 20 B + `s_guard` 4 B, `refs=0`) | Remove dead `LightManagerDefault` `UnitW` (`+24 B`, `refs=0`); verify `SplashScreen` / `EclipseGame_Main` static layout. |
| **`+20 B`** each | `CCParty.cpp` (`0x00C34234`), `CCCreature.cpp` (`0x00C355B4`), `EclipseGFxImageLoader.cpp` (`g_eclipseGFxImageLoader`, unpaired `20 B`) | Check static/guard sizing & pairing. |
| **`+16 B`** | `LodManager.cpp` `g_lodManager` (`368 B` vs GOG `352 B` at `0x00C33B20`) | `sizeof(LodManager)` is **`+16 B` oversized** (`0x170` vs GOG `0x160`)! |

---

## 3. Post-Snap `.data` (`0x00BEF000 -> 0x00BF0000`) Verification: First Real Non-Zero Byte Divergence

Once `.rdata` crosses `1,134,592 B` and `.data` snaps `+0x1000` from `0x00BEF000` to GOG's exact **`0x00BF0000`**:

1. **Bytes `+0x00000..+0x000CB` (`204 B`) match GOG byte-for-byte** (modulo `type_info::vftable` relocation `0x00B39738` vs GOG `0x00B3A118` inside `.rdata`):
   - `+0x00000`: `??_R0?AVDAThreadManager@Eclipse@@@8` (`DAThreadManager.cpp.obj`)
   - `+0x00028`: `??_R0?AVThreadManager@Multithreading@@@8`
   - `+0x00054`: `??_R0?AVbad_alloc@std@@@8`
   - `+0x00070`: `??_R0?AVexception@std@@@8`
   - `+0x0008C`: `??_R0?AVlogic_error@std@@@8`
   - `+0x000AC`: `??_R0?AVlength_error@std@@@8`
2. **FIRST real non-zero `.data` byte divergence is at `+0x000CC` (`0x00BF00CC`):**
   - **GOG `0x00BF00CC..0x00BF0107`:**
     - `0x00BF00CC`: `0x00ADDC70` -> `"bad allocation"` (**`std::_bad_alloc_Message`** emitted by `DAThreadManager.cpp.obj` / `EclipseGame_Main.cpp.obj`!)
     - `0x00BF00D0`: `0x00000101` (`g_splashScreenActive = 1`, `g_removeQueuedSceneObjectsEnabled = 1`)
     - `0x00BF00D4`: `100.0f` (`g_framesPerSecond`)
     - `0x00BF00D8..0x00BF0107`: `10.0f`, `100.0f`, ptrs to `"g"`, `"d"`, `"g"`, `"g"`, `5`, `5`, `2`, `12`, `4`, `6.2831855f` (`2*pi`), followed at `0x00BF0108` by `??_R0?AVTask@Multithreading@@@8`.
   - **`smart_non_stray_16k` at `+0x000CC`:** Missing the 4-byte `std::_bad_alloc_Message` pointer at `+0x000CC`, so `EclipseGame_Main.cpp.obj` starts 4 bytes early with `01 01 00 00` (`g_splashScreenActive`, `g_removeQueuedSceneObjectsEnabled`), `100.0f` (`+0xD0`), `100.0f` (`+0xD4`), and then diverges completely at **`+0xD8`** with `SpeedTree::s_lodNearDistanceSq = 400.0f`, `3600.0f`, `-1` instead of GOG's `10.0f`, `100.0f`, `"g"/"d"/"g"/"g"`, `5/5/2/12/4/2*pi`!
   - **`median_va` at `+0x000CC`:** `SmartDataIAttributeDtor.cpp.obj` (`??_R0?AVIAttribute@SmartData@@@8`) is linked right between `DAThreadManager.cpp.obj` and `EclipseGame_Main.cpp.obj`, diverging immediately at `+0x000CC`.

---

## 4. Unclaimed `src/Game/*.cpp` Fixes Landed in This Branch

Audited all 48 unclaimed `src/Game/*.cpp` files against `.CRT$XCU`, `.data`, `.bss`, and emit order:

| File | Fix | Byte Impact | Verification |
|---|---|---|---|
| `src/Game/CCCombatData.cpp` | Removed unused `#include "CScriptEvent.h"` and dead explicit instantiations of `ECDynArray<CScriptEvent::ResourceName>::GetOrDefault` / `std::vector<CScriptEvent::ResourceName>::resize` (already defined in `CScriptEvent.cpp`, `ECDynArray_CScriptEvent.cpp`, etc.), eliminating the 7th spurious COMDAT `.CRT$XCU` static. | **`-20 B` `.CRT$XCU`** (`Pn=5, Pc=7->6, Z=35->30`, exact GOG match!) | `daocheck`: 12/12 MATCH (`0 B` diff) |
| `src/Game/Equipment.cpp` | Restored missing header reach (`CreatureAbilities.h`, `CClientOptions.h`, `CodexEntry.h`) for the 3 missing `SmartData::Attribute` template statics (`AbilityInstance*`, `ECString`, `TlkString`). | **`+12 B` `.CRT$XCU`** (`Pn=1, Pc=3->6, Z=3->6` -> exact GOG `2` live + `6` zero slots!) | `daocheck`: 34/34 MATCH (`0 B` diff) |
| `src/Game/EffectList.cpp` | Restored missing dynamic initializer `0x00AD4D70` (`ECBase::ECDynArray<EffectMatcher>::s_default` — unique to `EffectList.cpp` across all 2,093 objects, 0 duplicate-symbol risk). | **`+4 B` `.CRT$XCU`** (`+1` missing live slot!), **`+48 B` `.text$yc`** (`36 B` exact code + align) | `daocheck`: 19/19 MATCH (`0 B` diff, incl. `0x00AD4D70` exact 36 B!) |

**Documented follow-ups outside exclusive scope (require `include/` or non-`Game/` edits):**
- `src/Game/ItemLocation.cpp`: `ItemLocation::s_invalidLocation` (`0x00C1CEF8`) is statically initialized in GOG `.data` (`0` `.CRT$XCU` slots), but `~ItemLocationKey() {}` in `include/ItemLocationKey.h` forces VC8 to emit a dynamic `atexit` registration (`Pn=1, Pc=6, Z=6` = `+28 B` `.CRT$XCU` over-emission).
- `src/Game/CRules.cpp`: `0x00AD4760` (`DAT_00c4be08`) is exact (`Pn=1, Pc=0, Z=0`); the adjacent GOG `L"paperdoll"` / `L"player"` initializers (`0x00AD4770`/`0x00AD4790`) are already annotated in `src/Animation/AnimationConstants.cpp`.
- Already exact in unclaimed `src/Game/*.cpp`: `CAppearance.cpp` (`Pn=3, Pc=8, Z=24`), `CProjectile.cpp` (`Pn=1, Pc=6, Z=6`, local static `s_trailObjects` present), `CreatureAbilities.cpp` (`Pn=4, Pc=6, Z=24`), `TutorialControl.cpp` (`Pn=4, Pc=6, Z=24`).

---

## 5. Fast-Path 0-Byte Closure Sequence for `.data` & `.bss`

1. **Close `.data (init)` (`+544 B -> ~0 B`):**
   - Strip accidental `<new>`/`<exception>`/`<string>` pulls from Scaleform headers (`-484 B` across 121 TUs) and eliminate `libcpmt:xlvalues.obj` (`-108 B`) + `ProtoUpnp::g_protoUpnpStateCmds` (`-40 B`) -> **`-632 B`**, bringing `.data (init)` right to `~0 B`!
   - Fix the 3 cross-section globals (`Geometry.cpp` `+16 B`, `AnimWeightRequests.cpp` `+12 B`, `ShadowMaps.cpp` `+8 B`) to move `36 B` from `.bss` to `.data (init)`.
2. **Close `.bss` (`-4,192 B -> ~0 B`):**
   - Restore the **Top 3 static buffers** (`DirtyNetWin.cpp` `+2,596 B`, `IGraphicsInternal`/`ECLog` `+1,047 B`, `DragonAgeGUISystem.cpp` `+372 B`) -> **`+4,015 B`** (`95.8%` of the entire deficit!).
   - Restore the 3 missing `L"paperdoll"`/`L"player"` header-static pairs (`OfferManager`, `SpeedTreeForest`, `ChunkTile` -> `+168 B` `.bss` + `.CRT$XCU`/`.text$yc`/`.text$yd`), `LightState.cpp` (`+200 B`), `OnlineFeatures.cpp` (`+136 B`), and `ECResMan.cpp` (`+16 B`), while trimming extra `libcpmt:wlocale`/`xlocale`/`xlvalues` (`-120 B`), `LightManagerDefault::UnitW` (`-24 B`), and `LodManager` (`-16 B`).
