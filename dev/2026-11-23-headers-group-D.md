# Shared stand-in headers, group D (2026-11-23)

Group D: 21 shared headers carrying a stand-in std::wstring, 109 direct includers; 188 affected units transitively
(`tools/bighdr/grp_affected.py`). Baseline on master fe0e15d4e: 392 functions, 320 MATCH.
Final on the branch: 325 MATCH, none worse, no annotation lost, no stand-in added.

## Done

| Header | What changed | Gain |
|---|---|---|
| `Console/ConsoleFunc.h` | real `ECBase::ECString` member; constructor takes `const ECString&` (0x00844C10 assigns it with ECString::operator=(const ECString&) 0x004C2AB0, pushing the argument unchanged). `Console/TemplateConsoleFunc.h` forwards the same reference (reached only through this header). FindMatchingFunctions loses its `#define std` hack and private ECDynArray; GetMatchingNames its private std::vector (unkCC is ECDynArray<ECString>) | +2 |
| `InputWordLegacyTypes.h` | its stand-in wstring, vector and ECString copies replaced by ECString.h + ECDynArray.h | +3 (with InputWord.h) |
| `InputWord.h` | forward-declared `class std::wstring` removed; ToIniText returns ECString. Parse splits into ECDynArray<ECString> (GetOrDefault, Back); SetPerformActionKeys passes literals to SetKey(const ECString&); ResetKeys and AddEntry lose their #define isolation hacks; AddEntry appends through the vector's out-of-line push_back (explicit specialization) | |

## Kept, with the reason

| Header | Blocked by |
|---|---|
| `CItem.h` | an includer (`0x00759E50 CCItem::RegisterHandler_AttachRuneToItemMessage`) reaches `Messages/Private/MemberFunctionMessageHandler.h` -> `CTlkTable.h`, which defines its own ECBase::ECString (coordinator fixes those centrally) |
| `HideGUIScreenMessage.h`, `LoadExternalSaveMessage.h` | message headers: their RegisterHandler includers reach CTlkTable.h's ECString copy (same) |
| `InputMapper/Entry.h` | `0x0087C950 InputMapper::CollectMessages` includes `InputModes.h` under `#define std InputModesStd`, which renames the whole STL (<xutility> included inside the rename); InputModes.h (outside the group) must be fixed first. Entry's string is ECString by evidence (its copy binds to 0x004C2510) |
| `EC/Cutscene/Actor/ClipRecord.h` | `0x007E04E0 Actor::Actor` includes `Graphics/SceneContainers.h` (group C), which defines its own std::wstring/allocator |
| `CastRecord.h` | needs two changes outside the group: (1) ECString.h without `using BaseString::operator=` (the original's `ev->ownScript = L"ability_core"` converts implicitly and calls ECString::operator=(const ECString&) 0x004C2AB0; with the using-declaration the base's operator=(const wchar_t*) is picked and inlined). Measured over all 1,735 ECString.h includers: +1 MATCH (0x007E71C0), 0 lost, 0 worse. (2) `ReadClothMeshGroup` (0x0058ECE0) includes `GraphicsStructures/MeshChunk.h` under `#define wstring MeshWString`; with the real string it grows 70 bytes: MeshChunk.h needs its own fix. With both, CastRecord.cpp goes 0 -> 3 MATCH. Prepared: `dev/2026-11-23-headers-group-D/castrecord.patch` (includes the ECString.h probe line) |
| `GUI/ScaleformTokenObserver.h` | `0x0051A4A0 GuiMovie::AddTokenObserverWithID` calls 0x004C3780, which builds `ECString(value, 0)` and appends it: ECString's own `append(unsigned long)`, missing from ECString.h (and named `std::basic_string<...pool...>::append` in the library: it calls ECString members, so it is ECString's). With that member declared: AddTokenObserverWithID byte-identical (name only, score 8 -> 4), ScaleformTokenObserver.cpp +1. Prepared: `dev/2026-11-23-headers-group-D/scaleformtoken.patch` |
| `GraphicsStructures/RemoteMaterial.h` | `0x0054F230 Object::Object` includes headers under a std rename (StringAllocator.h then fails), and `InstantiateAsCrust` reaches `GraphicsStructures/ObjectNode.h`'s own ECString |
| `G2DA.h` | its includers `M2DA.h` (own std::vector/list) and `GraphicsStructures/Font.h` carry their own stand-ins; outside the group |
| `CooldownEntry.h` | no failing function among its includers (nothing to gain); a switch also needs the real SmartData::Attribute, which breaks Tick (own Attribute specialization), Remove (a `struct Core` stand-in for an LTCG convention) and FindOrCreate (own std::list) |
| `Graphics/Material{EffectParam,Logic,Param,RequiredStream,Semantic,Technique,Pass,}Temp.h` | the Material*Temp family shares the DAO_DECL_<TYPE> guard protocol with about ten more headers outside the group (Material.h, MaterialInternalParamTemp.h, MaterialEffectStageTemp.h, MaterialParamSetTemp.h, MaterialLogicTestTemp.h, MaterialParamSetRef.h, MaterialArtEffectTexture.h, MaterialTechnique.h): their std copies (vector with Count/SlotAt/first) and renamed-std includes break as soon as the real types appear. Measured with `tools/bighdr/guarded_switch.py`: MaterialRequiredStreamTemp +1 and MaterialSemanticTemp +1, but 9 of the 12 includers stop compiling. Needs the whole family switched together |

## Findings for others

- ECString.h's `using BaseString::operator=;` contradicts the exe: the original's string assignments from a literal go
  through the implicit conversion to ECString and ECString::operator=(const ECString&). Removing it: +1, 0 lost over
  1,735 units.
- 0x004C3780 is ECString's own `append(unsigned long)` (it constructs ECString(value, 0) and calls
  ECString::append(const ECString&) 0x004C36A0), not the pool basic_string's append. For addr-lib-agent.
- 0x0040D670 is named `std::vector<std::wstring>::vector`; InputWord::Parse's ECDynArray<ECString>(0) lands there
  (byte-identical, name only). For addr-lib-agent.
- The message RegisterHandler files all reach CTlkTable.h's ECString copy through MemberFunctionMessageHandler.h.
