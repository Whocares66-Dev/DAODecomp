# `.rdata` / `.data` / `.bss` / `.CRT$X*` closure ledger: pure link vs GOG 1.05

Measured on `agy/w18-rdata-data-closures` after `git merge agy/addr-parity` (fast-forward to `86f659ff9a`, the
integrated state with the 11 harvested Wave 17-19 branches). Built here with `tools/link/build_objs.py --set plain
--jobs 6` (1,653 units, 0 failed), `tools/link/pure_link.py --jobs 6` (2,093 objects, 427 library members, zero
`/FORCE`) and `tools/link/data_compare.py --jobs 4`. The ledger is produced by `python tools/link/rdl/run.py`
(about 75 s); the per-item rows are in `dev/rdata-data-ledger.tsv` (each row's delta is pure minus GOG; per section
the rows sum to the section delta exactly). Supersedes the section accounting of `dev/rdata-data-audit.md`
(Wave 12), several of whose mechanisms turned out wrong (section 9).

## 1. Section deltas after the merge

| Section | GOG `VirtualSize` | pure | delta | W17 gate (`5bdaa01c07`) |
|---|---:|---:|---:|---:|
| `.text` | 7,177,898 | 7,181,642 | **+3,744** (raw +4,096: one page) | +2,128 |
| `.rdata` | 1,134,880 | 1,129,424 | **-5,456** | -6,224 |
| `.data` (init + `.bss`) | 383,720 | 379,984 | **-3,736** | -3,432 |

`.rdata` subsections (GOG boundaries derived from the image: IAT, `_cinit`'s `__xc_a/__xc_z/__xi_a/__xi_z`
operands, TLS callbacks, debug directory, TLS directory, the SafeSEH handler run, the import and export directories;
ours from the map):

| Subsection | GOG | pure | delta | What it is (details in the section named) |
|---|---:|---:|---:|---|
| `.idata$5` (IAT) | 2,064 | 2,064 | 0 | |
| `.CRT$XCA..XCZ` | 12,412 | 8,692 | **-3,720** | +3 live initializer slots, -933 zero slots (section 3) |
| `.CRT$XI*` | 36 | 36 | 0 | |
| `.CRT$XL*..XT*` + pad | 32 | 40 | **+8** | 16-byte alignment pad before `.rdata`; follows `.CRT$XCU`'s size |
| `.rdata` (main) | 510,072 | 507,568 | **-2,504** | section 6 |
| `.rdata$T` | 24 | 24 | 0 | |
| `.rdata$debug` | 120 | 104 | **-16** | CodeView record: the PDB path of the build (section 7) |
| `.rdata$r` | 215,640 | 215,648 | **+8** | records identical; base-class-array alignment padding (section 5) |
| `.rdata$sxdata` | 17,464 | 17,520 | **+56** | 4,366 vs 4,380 SafeSEH entries = +14 EH handler stubs (section 4) |
| `.rtc$*` | 16 | 16 | 0 | |
| `.xdata$x` | 352,700 | 353,412 | **+712** | 4,361 vs 4,375 EH FuncInfo trees (section 4) |
| `.idata$2..6` | 17,676 | 17,676 | 0 | |
| `.edata` | 6,624 | 6,624 | 0 | |
| **total** | **1,134,880** | **1,129,424** | **-5,456** | |

`.data`: initialized part GOG 184,384 (up to the first `.bss` item at `0x00C1D040`; the last non-zero byte is
`0x00C1D024`) vs ours 184,604 + 4 bytes boundary pad = **+224**; `.bss` GOG 199,336 vs ours 195,376 = **-3,960**.

Every `.rdata` byte outside the CRT tables, EH and RTTI is one of: paired (one of our items placed at its GOG
address by data_compare or by relocation pairing), moved (same content found elsewhere), extra (ours only), missing
(GOG only), or zero/padding. Totals:

| Part | paired GOG/ours | content-moved | extra (ours) | missing (GOG) | zero/pad GOG/ours | delta |
|---|---:|---:|---:|---:|---:|---:|
| `.rdata` main | 413,046 / 413,166 | 72,939 | 5,941 | 6,559 | 17,528 / 15,522 | -2,504 |
| `.data` init | 168,612 / 168,616 | 4,939 | 4,040 | 3,795 | 7,038 / 7,009 (+4 boundary) | +224 |
| `.bss` | 159,909 / 160,698 | - | - | - | 39,427 / 34,678 | -3,960 |

(`paired` differs between the sides where two of our items sit on one address of the other image: strings and
vftables ours merges that GOG keeps twice, 516 B; or the reverse, 636 B.) Because small pointer-only items cannot be
placed by content, the split between "moved" and "extra/missing" is approximate for items under ~8 bytes; the
location view below (anchor gaps) is exact: the paired items that keep their order in both images form a chain
(10,140 anchors in `.rdata` main) and every byte between two consecutive anchors is a gap whose delta is located and
attributed (`gap` rows of the TSV; 1,364 gaps in `.rdata` main, sum exactly -2,504).

## 2. Tools (`tools/link/rdl/`, measurement only)

`sections.py` (subsection table), `crt.py` + `crt_report.py` (`.CRT$XCU` reconstruction per object, verified slot
for slot against our image: 2,168 predicted = 2,168 linked), `ehtrees.py` (FuncInfo trees of both images paired
through their handler stub and function), `rtti.py` (COL/CHD/BCA/BCD records by class name), `pairing.py` (our map
symbols to GOG addresses through equal relocation offsets of paired functions and data, seeded by learned names and
address-library function names), `coverage.py` (byte classes), `gaps.py` (anchor-gap ledger), `ledger.py` (TSV),
`run.py` (all of them).

## 3. `.CRT$XC*` (-3,720 B) and `.CRT$XL..XT` pad (+8 B)

GOG: 3,103 slots = XCA + 3 XCC + 3,098 XCU (713 live, 2,385 zero) + XCZ. Ours: XCA + 3 XCC + 2,168 XCU (716 live,
1,452 zero) + XCZ. So **+3 live slots (+12 B), -933 zero slots (-3,732 B)**.

**How VC8 makes the zero slots** (found here; `dev/rdata-data-audit.md` §2.2 blamed linker COMDAT folding, which is
wrong: discarded duplicates' associative `.CRT$XCU` sections are removed, not zeroed). The compiler keeps one
non-COMDAT `.CRT$XCU` contribution for the unit's ordinary dynamic initializers. Each time it emits a COMDAT
(associative) `.CRT$XCU` section for a template static data member's initializer (`ECDynArray<T>::s_default` with a
class `T`, `NamedMemberLookup<...>::s_memberNames`, `VectorAtOrEmpty<T>::s_default`, ...), it starts a new
non-COMDAT fragment that begins with as many **zero dwords as ordinary initializers emitted so far**. Template
statics are instantiated at the end of the unit, so a unit with `k` ordinary initializers and `c` template-static
initializers carries `k*c` zero slots, and these stay even when the COMDAT itself is a discarded duplicate. Verified
with minimal units (`k=3,c=1` gives 3 zeros; `k=2,c=2` gives 4) and over all 1,653 objects (1,452 zeros predicted =
linked). Consequences:

- The zero count is a per-unit fingerprint: the number of ordinary dynamic initializers and the number of distinct
  template statics the unit instantiates (header reach). Splitting units does not add zeros by itself.
- GOG's `.CRT$XCU` shows, per unit, `k` live ordinary slots followed by runs of `k` zeros (one per template static,
  plus the live COMDAT slot when that unit was the first to instantiate it), so `c` can be read off the exe.

Per-unit comparison (GOG initializers attributed to our objects through `rdl_pairs`, the data they construct and the
`??__F` destructor they register; 568 of 716 GOG live slots attributed). Where GOG's live count equals ours and its
zeros are a multiple of our `k`, GOG's template-static count follows (60 units, **net -1,256 B** of the -3,732):

| unit | k | template statics ours -> GOG | B |
|---|---:|---|---:|
| `src/GameModes/GameModeExplore.cpp` | 16 | 4 -> 8 | -256 |
| `src/Camera/GameModeCombat.cpp`, `src/Camera/GameModeFlyCam.cpp`, `src/GameModes/GameModeFixed.cpp` | 4 | 0 -> 6 | -96 each |
| `src/Animation/MovementAnimController.cpp` | 22 | 1 -> 2 | -88 |
| `src/Game/FormPackage.cpp` | 1 | 0 -> 18 | -72 |
| `src/GameModes/GameModeGUI.cpp` | 9 | 6 -> 8 | -72 |
| `src/GameModes/GameModeDead.cpp`, `src/Input/Input.cpp` | 4 | 2 -> 6 | -64 each |
| `src/Scripting/ScriptCommandCore.cpp` | 4 | 7 -> 11 | -64 |
| `src/App/CClientOptions.cpp` | 4 | 7 -> 9 | -48 |
| `src/Game/AbilityChains.cpp`, `src/Game/CCParty.cpp`, `src/Input/PlayerSteering.cpp` | 4 | 3 -> 6 | -48 each |
| `src/Game/CreatureProperties.cpp` | 2 | 0 -> 6 | -48 |
| `src/GameModes/GameModePregame.cpp` | 4 | 5 -> 8 | -48 |
| `src/Animation/LookAt.cpp` | 2 | 2 -> 6 | -32 |
| `src/GameModes/GameModeMovie.cpp` | 4 | 5 -> 7 | -32 |
| `src/Rendering/CCVisualEffect.cpp` | 2 | 0 -> 4 | -32 |
| `src/Rendering/MaterialObject.cpp` | 1 | 1 -> 8 | -28 |
| `src/GUI/PortraitRenderer.cpp` | 2 | 3 -> 6 | -24 |
| `src/Game/CCCombatData.cpp`, `src/Rendering/ObjectNodeMeshBlueprint.cpp`, `src/Network/CNetLayer.cpp` | 5 | +1 | -20 each |
| `src/App/CClientExoApp.cpp`, `src/GUI/ExploredAreaMap.cpp`, `src/Game/CProjectile.cpp`, `src/Rendering/Font.cpp`, `src/Rendering/MaterialShaderManager.cpp`, `src/Resources/GdaTables.cpp` | | +1..+4 | -16 each |
| over-instantiating: `src/Rendering/LightManagerDefault.cpp` (5: 4 -> 0) +80, `src/GameModes/GameModeLoading.cpp` (3: 5 -> 0) +60, `src/Online/OfferManager.cpp` (2: 9 -> 2) +56, `src/GUI/GUIPaperdoll.cpp` (1: 13 -> 0) +48, `src/Audio/SoundManager.cpp` (3: 5 -> 2) +36, `src/Online/DADM.cpp` +24, `src/World/CCModule.cpp` +24, `src/GUI/GUICharGen.cpp` +20, `src/GUI/ScaleformManager.cpp` +20, `src/GameModes/GameMode.cpp` +16, `src/Rendering/AgeMapKey.cpp` +16 | | | |

The rest (**-2,464 B**) is in units whose GOG block could not be separated from a neighbour; largest: 127 GOG
live + 366 zero `.CRT$XCU` slots attributed to no unit (-1,972 B, mostly initializers we do not define),
`src/GUI/FloatyLayer.cpp` (GOG 32 live + 214 zero vs ours 32 + 32; -728), `src/Online/ContentManager.cpp` (-156),
`src/Core/ECDynArray.cpp` (-132), `src/Game/CCCreature.cpp` (k 4: GOG 64 zeros = 16 statics vs ours 8; -124),
`src/GUI/GUIPaperdollScene.cpp`, `src/GUI/IGUISystem.cpp`, `src/World/World.cpp` (-92 each),
`src/Rendering/TexManager.cpp` (-88), `src/Game/CCPlaceable.cpp`, `src/Core/ECDynArray_Online.cpp` (-80 each),
`src/Game/CCObject.cpp` (-76); and the other way `src/Resources/ModuleResourceManager.cpp` (+272: 17 ordinary + 51
zeros, none found in GOG's table), `src/Conversation/Cutscene.cpp` (+252: ours 9 ordinary vs GOG 3),
`src/Core/ECDynArrayInstantiations.cpp` (+188, a holding unit GOG does not have), `src/GUI/GuiFSCommand.cpp`
(+148), `src/Animation/FacialAnimationManager.cpp` (+124: **35 ordinary initializers vs GOG 4**),
`src/App/EclipseGame_Main.cpp` (+108: 13 vs 5), `src/Rendering/ConstructMorphMergeObjectTask.cpp` (+104),
`src/Rendering/MeshChunkXMLBuilder.cpp` (+52: 16 vs 3), `src/Rendering/StreamDataXMLBuilder.cpp` (+40: 10 vs 0).
Full list: `rdl_crt_report.txt` and the `.CRT$XCU` rows of the TSV.

Artificial initializers: the `g_emit*` member-pointer globals (43 files) give 3 of our 3 extra live slots
(`ECDynArrayInstantiations.cpp`, `MaterialObjectInstance.cpp`, `AgeMapKey.cpp`) and 10 COMDAT initializers that
`/OPT:REF` drops but whose zero fragments stay (16 zero slots).

The `+8` before `.rdata` is the 16-byte alignment after `.CRT$XTZ`; it moves with the `.CRT$XCU` size.

## 4. `.xdata$x` (+712 B) and `.rdata$sxdata` (+56 B)

GOG 4,361 C++ EH FuncInfo trees (349,444 B) + 3,256 B other EH data (throw info, catchable types); ours 4,375 trees
(350,156 B) + 3,256 B. SafeSEH: one entry per handler stub, +14 = the 14 extra trees; the 5 non-C++ handlers are
equal. Note GOG's load configuration says `SEHandlerTable 0, count 4` although the sorted 4,366-entry table is in its
`.rdata` (`0x00B8EC30`): the load configuration was rewritten after the link (`dev/image.md` §4 assumed
`/SAFESEH:NO`).

| delta | tree(s) | cause |
|---:|---|---|
| +660 | 11 trees ours, GOG folded the function with another (identical code and tables): `std::vector<_List_position>::_Insert_n` (`ChunkTile.cpp`, 140), `MovementAnimController::PlayTransition` (84), `CResLST::CResLST` (`ObjectTimer.cpp`, 60), `ChunkPool<SubAction>` ctor (`SubActionPoolLifecycle.cpp`, 60), `PartyTacticEntry::Reset` (`CScriptLocation.cpp`, 52), `GameModeExplore::UpdateSelectedTargetMarker`, `EclipseGame::LoadCoreRimFiles`, `VfxManager::MoveAttachedEffects`, `ECDynArray<CCVisualEffect*>` ctor (`CCObject.cpp`), `AreaGridMap::~AreaGridMap`, `CCTrigger::SetLocation` (44 each) | ICF splits: our two copies differ (code or EH table) where GOG's were identical (`dev/eh-icf-splits-audit.md`) |
| +52 | `std::_Insertion_sort<StageEntry*, PartyPickerEntryLess>` (`GameModePartyPicker.cpp`) | no EH tree for it in GOG |
| +280 / -104 | NXU TinyXML (`libobjs/nxustream2` 000-m, 002, 003): 6 trees ours only; `NXU::TiXmlAttribute::Print`, `NXU::TiXmlElement::Parse` GOG only | prebuilt library build differs from GOG's (`dev/image.md` §1) |
| -76, -68 | `CVirtualMachineCommands::GETM2DARESOURCE` (`0x00654150`), `ClientScriptCommand::GET2DASTRING` (`0x006D52F0`) | GOG trees with no counterpart in our image (our function folded or without the tree) |
| -24, -8 | `GUI::ScaleformManager::CreateAtlasImage` (maxState 5 vs GOG 8), `ReverbChannelGroup_SetPreset` (1 vs 2) | fewer unwind states: locals with destructors missing from our source |

Sum: +660 +52 +280 -104 -144 -32 = **+712**.

## 5. `.rdata$r` (+8 B) and type descriptors

All 10,464 RTTI records (COL, CHD, BCA, BCD) match by class name, offsets and attributes (208,455 B both sides; the
old "+20 B DAThreadManager COL" was a boundary error: GOG's `.rdata$r` starts at `0x00B5A1D8`, 8-aligned). The +8 B
are zero padding after base class arrays (4n+1 bytes), which depends on record order and closes with object order.
Type descriptors: 2,384 = 2,384; three differ in name only (equal size): `?A0x2df6e4b4` vs our `?A0x88e6d39a` for
`LangBarLoader` and `StatusWindowLoader` (anonymous-namespace name, which the compiler derives from the source file: `GFxIMEManager.cpp`)
and `EnumerateOpVisitor@?BGJ@` vs our `?BEO@` (local class number in `GASActionBuffer::Execute`).

## 6. `.rdata` main (-2,504 B)

Kinds (approximate for small items): extra 5,941 B = 3,737 pointer tables (vftables and member tables whose slots
differ), 1,273 other, 424 float/double pools, 376 wide strings, 131 strings; missing 6,559 B = 2,327 pointer tables,
2,118 other (integer and byte tables), 1,024 strings, 740 float pools, 350 wide strings; zero bytes -2,006 B.

Largest located gaps (TSV `gap` rows, owner = the unit whose code references the exe bytes, else the unit of the
anchor before):

| delta | GOG (bytes) | owner | what |
|---:|---|---|---|
| -659 | `0x00B110FE` (661) | `src/Save/SaveLoadProxy.cpp` | ascending integer tables (`1,2,3,...`, `0x86,0x87,...`), no code references: unreferenced `extern const` ID constants of the save/load unit (same kind as the restored 843 `COMMAND_*` IDs) |
| +393 | `0x00B59BF8` | `src/Animation/LeanController.cpp` anchor | zlib/libjpeg message strings (`incompatible version`, `buffer error`, ...) ours places here, GOG elsewhere |
| -287 | `0x00AE5A3C` (289) | `src/ThirdParty_DirtySDK/TagField.cpp` | DirtySDK byte tables (`07 07 07 07 ...`, base-64/hex maps) |
| -266 | `0x00AE6E6D` (474) | `src/ThirdParty_DirtySDK/Xml.cpp` | `XmlDecodeEntity` tables (256-byte maps) |
| +194 | `0x00AEEA8E` | `src/Online/PRCGUIShared.cpp` anchor | the TinyXML library member's entity strings (`&apos;`, `&quot;`, ...) and `utf8ByteTable`: GOG's TinyXML build differs (`dev/image.md` §1) |
| -164 | `0x00B2EA08` (164) | `src/Rendering/D3DRenderTarget.cpp` / `D3DDriver_Funcs.cpp` | D3D format size table (`2,4,4,4,...`) |
| -156 | `0x00B2B354` (193) | `src/Rendering/DDSResourceHelper.cpp` | `DDS ` header template / format table |
| +145, +129, +72, +72, +55 | | `GFxTextFilter`, `GFxLoadStates`, `GFxShapeNoStyles`, `GASNumberObject`, `GFxSetBackgroundColor` | Scaleform float pools and vftables ours only |
| -132, -127, -91 | `0x00AE4B7C`, `0x00AE0C5C`, `0x00AE282B` | `ThirdParty_Fesl/DefaultConnectionManager.cpp`, `TxnPacket.cpp`, `FeslUnknown_0041F830.cpp` | Fesl string pointer tables and strings |
| +128 | | `src/App/ECLog.cpp` anchor | `SmartData::MemberIteratorImpl`, `MapMemberIteratorImpl`, `GRefCountBase<GImage>` vftables ours places here |
| -127 | `0x00B4AE98` | `src/ThirdParty_Scaleform/GFxAction.cpp` | `GASLocalFrame` neighbourhood tables |
| -125 | `0x00ADED64` | `src/Rendering/SQProgramBuilderXML2.cpp` | STL error strings (`list<T> too long`, `invalid map/set<T> iterator`, `vector<T> too long`): GOG keeps copies per unit |
| -124, -58 | `0x00B58BC4`, `0x00B58E78` | `src/Network/CNetLayer.cpp`, `CNetLayerInternal.cpp` | network constant blocks, no code references (`NetLayerConstants.cpp` kind) |
| -119, -104, -59 | | `GFxStyledText`, `GFxTextField`, `GASObjectProto` | Scaleform string tables |
| -92 | `0x00AE87BA` (138) | `src/ThirdParty_ATL` (anchor `FeslUnknown_00437630.cpp`) | `ATL::CRegParser` keywords `L"Delete"`, `L"NoRemove"`, `L"ForceRemove"`, `L"Val"` |
| +106 | | `src/Physics/ClothMeshPrototype.cpp` | `NxShapeDesc`/`NxStream` vftables and PhysX descriptor constants ours only |
| -78, -76 | `0x00B397B0`, `0x00AEEB5B` | NXU / `003-tinyxml` | TinyXML vftables / strings (library build) |
| -70 | `0x00B39A58` | `src/Audio/SoundOcclusionCache.cpp` | float pool |
| -69 | `0x00B58850` | `src/Scripting/ScriptDebugger.cpp` | wide strings `[Ev...` |
| -68, -67, -60, -58, -56 | | `CharGenResetCreatureMessage.cpp`, `CProjectile.cpp`, `Cutscene.cpp` (`ListItemLocation`), `ECDynArrayInstantiations.cpp`, `CCVisualEffect.cpp` (`ProjectileCache`) | float/int constant pools of these units |
| -64 | `0x00B45110` | CRT `938-m.obj` (`sinh`) | CRT math table |
| -56, -54 | | `GameModeExplore.cpp`, `LightState.cpp` | wide strings, integer table (`5,7,1,6`) |

The 80 gaps of 32 B or more sum to -2,034 B; 1,284 smaller gaps (alignment and pool fragments) to -470 B.

## 7. `.rdata$debug` (-16 B)

GOG's CodeView record names the original build machine's PDB (96 characters); ours names
`<checkout>\build\pure-exe\DAOrigins.pdb`, so this delta depends on the checkout path (-16 here, -32 in
`DAODecomp-addr-parity`, -48 in the main checkout). PE metadata, outside the byte goal (`dev/image.md` §4).

## 8. `.data` (+224 B) and `.bss` (-3,960 B)

`.data` initialized: extra 4,040 B (3,605 pointer tables), missing 3,795 B (1,882 pointer tables, 1,533 other, 335
strings), zero -29, paired +4, boundary +4.
Located (gaps of 64 B or more):

| delta | GOG | owner | what |
|---:|---|---|---|
| +1,093 / -460 | `0x00BF31E1` / `0x00BF1088` | `src/Online/OnlineFeatures.cpp` | ours places `MemberFunctionMessageHandler<...>` type descriptors and string pointer tables differently |
| -534 | `0x00C1735A` (553) | `src/ThirdParty_Scaleform/GFxFontGlyphPacker.cpp` | a 553-byte initialized table (`21 00 01 00 22 00 03 00 ...`) we do not define |
| +276 | `0x00C1D019` | `LeanController.cpp` anchor | Fesl `g_chunkCmd*` legacy-command records ours places at the end |
| -219, -196, -112, -104, +156 | `0x00BF19F0`, `0x00BF1750`, `0x00BF1888`, `0x00BF15FD`, `0x00BF148C` | `ThirdParty_Fesl/LegacyCommands.cpp`, `ChunkService.cpp`, `LocationServiceCommands.cpp`, `AchievementServiceCommands.cpp` | Fesl legacy-command tables (`DAT_00BF19E4`, `g_gsumCommandTable`, `PTR_s_localizedMessage_00bf1488`, ...): record layout or order differs |
| +223 / +179 / +91 | | `Journal.cpp`, `CClientExoApp.cpp`, `InvokeCallbackMessage.cpp` anchors | type descriptors / `s_classInfo` placed differently |
| -199 | `0x00BFB5AC` | `src/GUI/DragonAgeGUISystem.cpp` | `s_classInfo` (`{-1, 0}`) records of GUI messages we do not define |
| +164 / -160 | | `src/Rendering/MaterialManager.cpp` | type descriptor placement |
| -164 / +140 | `0x00BF9384` | `src/Physics/PHYToXMLBuilder.cpp`, `PHYToBlueprintBuilder.cpp` | the `SetShapeCollisionMask` name-pointer table: ours 84 B, GOG 248 B |
| -141 | `0x00C06987` | `src/GameModes/GameModeExplore.cpp` | `s_classInfo` / message statics |
| -137 | `0x00C14F18` | NXU hull / `LightManagerDefault.cpp` | NXU float constants and CRT `std::locale` statics |

`.bss`: all zero, so only addresses tell items apart; pairs cover 159,909 / 160,698 B (+789 B where two of our
items pair into one GOG range: CRT `__cflush`/`__crtheap` and `<common>` symbols), the remaining -4,749 B is unpaired
zero space. By GOG 4 KB window (net of the located gaps): `0x00C1D000` **-2,684** (a 2,596-byte block right after
`DirtySDK::g_socketState` with no code references: a static buffer of `src/ThirdParty_DirtySDK/DirtyNetWin.cpp`'s
unit), `0x00C2B000` **-1,391** (1,047 B next to `ECDynArray<TaskQueue*>::s_default`, referenced from
`src/Core/ThreadManager.cpp`, `src/Rendering/IGraphicsInternal.cpp`, `src/App/ECLog.cpp`), `0x00C30000..0x00C36FFF`
**-2,027** (Rendering/Messaging statics: `MaterialObjectInstance` -1,196, `MeshChunkXMLBuilder` -448,
`StreamDataXMLBuilder` -283, `FrameBufferEffect` -260, and the `GetType::s_guard` statics of the Messaging units,
which GOG keeps in one 3,744-byte run and ours spreads), `0x00C39000..0x00C3BFFF` -263 (LCD, FacialAnimation, Expat,
D3D enumeration buffers ours places differently), `0x00C4B000..0x00C4DFFF` +2,655 (`LookAt::s_modelEyeRotation`
1,328 B and `s_limitsRadians` 744 B, `__acmdln` and other `<common>` data ours places at the end). The `.bss` gap
rows of the TSV list every located difference; unlike `.rdata`, a `.bss` gap's owner is a hint (the unit referencing
the GOG side or the anchor before it).

## 9. Closed since the earlier audits (verified in this build)

- 843 `COMMAND_*` script command IDs (`ScriptCommandCore.cpp`, 3,372 B): present, identical, same order.
- The 13 tables that lacked `const` (`HandlerMapInsert` `DAT_00AE12A0`, `ProtoSSL` `g_asn1OidTable`,
  `g_sslTrustedCertificates`, `g_ssl3MacPad1/2`, ..., `ProtoUpnp` commands, `TxnPacket` `DAT_00ae1108`,
  `StateMachine` `DAT_00AE1998`): all in `.rdata`.
- `libcpmt` `cerr`/`wcerr` members: no longer linked; RTTI records and type descriptors now equal (above).
- `L"GROUP_MASK_CONTROLLERS"` restored (`PHYToXMLBuilder.cpp`); the 64 scalar `.text$yc` initializers
  (`dev/missing-62-yc-inits.md`) restored.
- Wrong in `dev/rdata-data-audit.md`: zero `.CRT$XCU` slots are compiler fragments (section 3), not linker folding;
  "multi-TU splits restore them" does not hold. The `.rdata$r` "+672 B" and "+20 B" were boundary/padding effects.

## 10. Fix list: disjoint work packages

Bytes are pure minus GOG (a fix removes them). Each file appears in exactly one package, so the packages can run in
parallel worktrees. Kinds: **T** = template-static initializer count of the unit (`.CRT$XCU` zero slots, `k*c`, section
3: instantiate the template statics GOG's unit instantiated through inline header code, or stop instantiating extra
ones); **N** = ordinary dynamic initializers that GOG does not have in that unit; **E** = EH tree (section 4: ICF
split, missing unwind states, missing/extra tree); **D** = data item (sections 6 and 8). After a change: rebuild the
touched units, `pure_link.py`, `python tools/link/rdl/run.py`.

| Pkg | File | Fixes | Bytes |
|---|---|---|---:|
| A GameModes/Camera | `src/GameModes/GameModeExplore.cpp` | T 4->8 statics (k 16); E `UpdateSelectedTargetMarker` ICF split; D `s_classInfo`/message statics in `.data` (`0x00C06987`), wide strings `0x00B15E34` | -256, +44, -141, -56 |
| | `src/GameModes/GameModeGUI.cpp`, `GameModeDead.cpp`, `GameModeFixed.cpp`, `GameModePregame.cpp`, `GameModeMovie.cpp` | T 6->8, 2->6, 0->6, 5->8, 5->7 | -72, -64, -96, -48, -32 |
| | `src/Camera/GameModeCombat.cpp`, `src/Camera/GameModeFlyCam.cpp` | T 0->6 each (k 4) | -96, -96 |
| | `src/GameModes/GameModeLoading.cpp`, `src/GameModes/GameMode.cpp` | T 5->0, 5->3 (over-instantiation) | +60, +16 |
| | `src/GameModes/GameModePartyPicker.cpp` | E `std::_Insertion_sort<StageEntry*>` has no tree in GOG | +52, +4 sxdata |
| B Game/Input/Animation | `src/Animation/MovementAnimController.cpp` | T 1->2 (k 22); E `PlayTransition` ICF split | -88, +84 |
| | `src/Game/FormPackage.cpp`, `src/Input/Input.cpp`, `src/Input/PlayerSteering.cpp`, `src/Game/AbilityChains.cpp`, `src/Game/CCParty.cpp`, `src/Game/CreatureProperties.cpp`, `src/Animation/LookAt.cpp`, `src/Game/CCCombatData.cpp` | T (section 3 table) | -72, -64, -48, -48, -48, -48, -32, -20 |
| | `src/Game/CCCreature.cpp`, `src/Game/CCPlaceable.cpp` | T (GOG 16 statics vs 8; block shared with a neighbour) | -124, -80 |
| | `src/Game/CCObject.cpp` | T/N (GOG 5 live + 14 zeros, ours 5 COMDAT only); E `ECDynArray<CCVisualEffect*>` ctor ICF split | -76, +44 |
| | `src/Game/CProjectile.cpp`, `src/Game/SubActionPoolLifecycle.cpp` | T 2->6; D constant pool `0x00B23A10`; E `ChunkPool<SubAction>` ctor ICF split | -16, -67, +60 |
| | `src/Animation/FacialAnimationManager.cpp` | N 35 ordinary initializers vs GOG 4 | +124 |
| C Scripting/App/Conversation | `src/Scripting/ScriptCommandCore.cpp` | T 7->11 (k 4) | -64 |
| | `src/Scripting/ScriptCommand.cpp`, `src/Scripting/ClientScriptCommand.cpp` | E GOG trees of `GETM2DARESOURCE` (`0x00654150`) and `GET2DASTRING` (`0x006D52F0`) have no counterpart | -144, -8 sxdata |
| | `src/Scripting/CScriptLocation.cpp` | E `PartyTacticEntry::Reset` ICF split | +52 |
| | `src/App/CClientOptions.cpp`, `src/App/CClientExoApp.cpp` | T 7->9, 6->8 | -48, -16 |
| | `src/App/EclipseGame_Main.cpp` | N 13 ordinary initializers vs GOG 5; E `LoadCoreRimFiles` ICF split | +108, +44 |
| | `src/Conversation/Cutscene.cpp` | N 9 vs 3 ordinary initializers; D pool `0x00B230F4` | +252, -60 |
| D GUI | `src/GUI/FloatyLayer.cpp` | T/N GOG 32 live + 214 zeros vs ours 32 + 32 | -728 |
| | `src/GUI/GUIPaperdollScene.cpp`, `src/GUI/IGUISystem.cpp`, `src/GUI/PortraitRenderer.cpp`, `src/GUI/ExploredAreaMap.cpp` | T | -92, -92, -24, -16 |
| | `src/GUI/GUIPaperdoll.cpp`, `src/GUI/GUICharGen.cpp`, `src/GUI/GuiFSCommand.cpp` | T over-instantiation (13->0, 5->0), GuiFSCommand 6 ordinary + 36 zeros not in GOG | +48, +20, +148 |
| | `src/GUI/ScaleformManager.cpp` | T 1->0; E `CreateAtlasImage` 5 vs 8 unwind states | +20, -24 |
| | `src/GUI/DragonAgeGUISystem.cpp` | D `s_classInfo` records at `0x00BFB5AC` | -199 |
| E Rendering | `src/Rendering/LightManagerDefault.cpp`, `src/Rendering/AgeMapKey.cpp` | T over-instantiation (4->0, 5->1) | +80, +16 |
| | `src/Rendering/CCVisualEffect.cpp`, `MaterialObject.cpp`, `Font.cpp`, `MaterialShaderManager.cpp`, `ObjectNodeMeshBlueprint.cpp` | T | -32, -28, -16, -16, -20 |
| | `src/Rendering/TexManager.cpp` | T (GOG 22 zero slots, ours 0); D `.tga`/default-texture name pool `0x00B2B2BC` | -88, -59 |
| | `src/Rendering/MeshChunkXMLBuilder.cpp`, `src/Rendering/StreamDataXMLBuilder.cpp` | N 16 vs 3, 10 vs 0; D `.bss` statics (452 B at `0x00C32068`, 283 B at `0x00C32238`) | +52, +40, -448, -283 |
| | `src/Rendering/ConstructMorphMergeObjectTask.cpp` | N/T 5 ordinary + 25 zeros not in GOG | +104 |
| | `src/Rendering/D3DRenderTarget.cpp`, `src/Rendering/D3DDriver_Funcs.cpp`, `src/Rendering/DDSResourceHelper.cpp` | D format-size table `0x00B2EA08` (164 B), DDS header/format table `0x00B2B354` | -164, -156 |
| | `src/Rendering/MaterialObjectInstance.cpp`, `src/Rendering/FrameBufferEffect.cpp` | D `.bss` statics at `0x00C30274` (1,196 net), `0x00C1EDAC` (260) | -1,196, -260 |
| | `src/Rendering/SQProgramBuilderXML2.cpp` | D per-unit copies of the STL `too long`/`invalid iterator` strings at `0x00ADED64` | -125 |
| | `src/Rendering/VfxManager.cpp` | E `MoveAttachedEffects` ICF split | +44 |
| F World/AI/Core/Online/Audio/Network/Resources | `src/World/ChunkTile.cpp`, `src/World/CCTrigger.cpp`, `src/AI/AreaGridMap.cpp`, `src/Core/ObjectTimer.cpp` | E ICF splits (`vector<_List_position>::_Insert_n`, `SetLocation`, `~AreaGridMap`, `CResLST` ctor) | +140, +44, +44, +60 |
| | `src/World/World.cpp`, `src/World/CCModule.cpp` | T (GOG 28 zero slots, ours 4) / over-instantiation 8->0 | -92, +24 |
| | `src/Online/ContentManager.cpp`, `src/Online/OfferManager.cpp`, `src/Online/DADM.cpp` | T (GOG 56 zero slots, ours 18) / over-instantiation 9->2 / 9->6 | -156, +56, +24 |
| | `src/Audio/SoundManager.cpp`, `src/Audio/CContent_FMOD.cpp` | T 5->2; E `ReverbChannelGroup_SetPreset` 1 vs 2 unwind states | +36, -8 |
| | `src/Core/ECDynArray.cpp`, `src/Core/ECDynArray_Online.cpp`, `src/Core/ECDynArrayInstantiations.cpp` | T/N: holding units whose explicit instantiations GOG has in the users' units | -132, -80, +188 |
| | `src/Core/ThreadManager.cpp` | D `.bss` next to `ECDynArray<TaskQueue*>::s_default` (`0x00C2B598`, 1,047 B) | -1,047 |
| | `src/Resources/ModuleResourceManager.cpp`, `src/Resources/GdaTables.cpp` | N 17 ordinary + 51 zeros not in GOG; T 0->1 | +272, -16 |
| | `src/Network/CNetLayer.cpp`, `src/Network/CNetLayerInternal.cpp`, `src/Network/NetLayerConstants.cpp` | T 0->1; D unreferenced constant blocks `0x00B58BC4` (124 B), `0x00B58E78` (58 B) | -20, -182 |
| G Third-party and Save | `src/Save/SaveLoadProxy.cpp` | D unreferenced `extern const` ID tables at `0x00B11104..0x00B11396` (like `COMMAND_*`) | -659 |
| | `src/ThirdParty_DirtySDK/TagField.cpp`, `Xml.cpp`, `DirtyNetWin.cpp` | D `const` byte tables `0x00AE5A3C` (289 B), `0x00AE6E6D` (474 B); `.bss` block after `g_socketState` (2,596 B) | -553, -2,596 |
| | `src/ThirdParty_Fesl/DefaultConnectionManager.cpp`, `TxnPacket.cpp`, `FeslUnknown_0041F830.cpp`, `LegacyCommands.cpp`, `ChunkService.cpp`, `LocationServiceCommands.cpp`, `AchievementServiceCommands.cpp` | D string pointer tables (`.rdata` -132, -127, +91) and legacy-command records (`.data` -475) | -643 |
| | `src/ThirdParty_ATL/` | D `ATL::CRegParser` keywords (`Delete`, `NoRemove`, `ForceRemove`, `Val`) at `0x00AE87BA` | -92 |
| | `src/ThirdParty_Scaleform/GFxFontGlyphPacker.cpp` | D the 553-byte `.data` table at `0x00C1735A` | -534 |
| | `src/ThirdParty_Scaleform/GFxTextFilter.cpp`, `GFxLoadStates.cpp`, `GFxShapeNoStyles.cpp`, `GASNumberObject.cpp`, `GFxSetBackgroundColor.cpp`, `GFxAction.cpp`, `GFxStyledText.cpp`, `GFxTextField.cpp`, `GASObjectProto.cpp` | D float pools / vftables / string tables that differ | +473, -409 |
| | `src/Physics/PHYToXMLBuilder.cpp`, `src/Physics/ClothMeshPrototype.cpp` | D `SetShapeCollisionMask` table (GOG 248 B, ours 84 B); `NxShapeDesc`/`NxStream` vftables and descriptor constants GOG lacks | -164, +106 |
| H after A-G | the 43 files with `g_emit*` globals | remove the artificial initializers once their members are emitted naturally (3 live slots + 16 zero slots) | +76 |
| - | NXU TinyXML, CRT members, `.rdata$debug` | prebuilt library builds (+176 `.xdata`, TinyXML strings and vftables) and the PDB path: not source fixes | |

The unattributed 127 live + 366 zero GOG `.CRT$XCU` slots (-1,972 B) are initializers we do not define; their
targets are in `rdl_crt.json` (`gog_attr` entries without a unit) and belong to the package of the unit that owns
the data they construct.

## 11. Limits

- `.CRT$XCU` per-unit numbers rely on attributing GOG initializers through the data they construct; 148 of 716 GOG
  live slots stay unattributed, so rows 4-5 are estimates. The rule itself (`k*c`) is exact.
- `.rdata`/`.data` item kinds for pieces under ~8 bytes are approximate (pointer-only pieces cannot be placed by
  content); the gap totals are exact.
- `.bss` attribution is by address and references only.
