# Shared stand-in headers, group B (2026-11-23)

Group B of `build/out/header-groups.json`: 14 shared headers that carried a stand-in `std::wstring`, plus the 111 src
files including them; with the headers' transitive includers, 162 units and 281 functions. Baseline on master
`fe0e15d4e`: 201 MATCH. Final: 211 MATCH, nothing worse. Each step was measured on all 162 units
(`tools/bighdr/measure.py`, `compare.py`).

## Done

| Header | String it really is (from the exe's calls) | Includers changed | Gained |
|---|---|---|---:|
| `RandomGenerator.h` | `ECString` (`ECString(const char*)`, `operator=`, `CheckedSubstring`) | `RandomGenerator.cpp`, 2 EngineServices | +2 |
| `CombatTreeSetRecord.h` | `ECString` (`operator=` from two string globals `DAT_00C38C08`/`DAT_00C38C24`) | 3 | +2 |
| `GraphicsStructures/MeshChunkXMLBuilder.h` | `ECString` | `MeshChunkXMLBuilder.cpp`, `MeshXMLBuilder::Finish`, `MeshBuilderXML2::EndElement` | +3 |
| `SoundPlayParams.h` | `ECString` | `UpdateDucking` (rewritten on `<map>`/ECString/ECDynArray), `PlayPhaseSound` | +1 |
| `XMLParser2/XMLBuilderBase.h` | `ECString`; the pool string's `(pointer, count)` constructor out of line | 7 AnimationTreeBuilder files, `XMLBuilderBase.cpp` | +2 |
| `DADM/PacketBuffer.h` | the pool string (its `(pointer, count)` constructor, 0x004C2540) | 7 DADM files | 0 (all already matched) |

Stand-ins removed on the way: the six headers' `namespace std` string blocks; `#define wstring`/`#define vector`/
`#define std`/`#define operator` renames in their includers; a `std::basic_string` explicit specialization and a
stand-in vector in `UpdateDucking`; `StringTemporary`/`AttributeKeyTemporary` helpers (now literals passed to
`const ECString&`, AGENTS.md's string rule); a padding subclass (`PhaseSoundParams`); empty `ECMemory` classes;
a private placement `operator new`.

Two out-of-line library members are declared as explicit specializations of the real `basic_string` (the
`VC8StringOperations.h` pattern): the pool string's `basic_string(const wchar_t*, size_type)` in `PacketBuffer.h`
and in `XMLBuilderBase.cpp`. A shared `PoolStringOperations.h` next to `ECString.h` would be the right home; that
header is outside this group.

## Kept as they are, and why

| Header | Why | What would unblock it |
|---|---|---|
| `CreatureProperty.h` | Switching gains 0 and leaves `CreatureProperty::Create` (0x00796230) at score 37 (was 20): the exe stores its vector argument in a stack slot above the temporaries (+0x34); ours lands at +0x18. The 7 includers' rename hacks were all removable. | the slot order in `Create` (a local declaration shape not found) |
| `MapTrail.h` | the exe calls `ECDynArray<MapTrailPoint>::operator[]` out of line (0x0080D430) in `GetPoint`, so `points` is an `ECDynArray`; `ECDynArray.h` has `operator[]` inline, and its out-of-line constructors would carry `ECDynArray` names where the library names `std::vector<MapTrailPoint>`'s. `LoadFromResource` also grows a 12-byte frame difference with the real `Gff4::ListReader`. | `ECDynArray.h` (out-of-line `operator[]` as the exe has it), and the vector/ECDynArray constructor names reconciled with addr-lib |
| `SmartData/TokenPath.h` | `SplitText` (0x005C8070) calls `ECString::find(wchar_t, unsigned)` out of line (0x004C1000); `ECString.h` does not declare it (stage 1b measured that declaring it costs `BuildPrimitiveBlueprint`). | `ECString.h` |
| `GraphicsStructures/SceneCamera.h` | an includer (`PortraitRenderer::Setup`) also includes `Graphics/SceneContainers.h`, whose stand-in `std::allocator` collides with the real library. | `Graphics/SceneContainers.h` (another group) |
| `NamedWStringMap.h` | 46 of its 58 includers include `InputModes.h`, which has its own `namespace std` block. | `InputModes.h` (outside every group) |
| `Online/DatedRecord.h` | carries copies of `ECFileAccess::ImageTextInfo` and `std::map`; the real `ECFileAccess/ImageTextInfo.h` is itself a stand-in header. | `ECFileAccess/ImageTextInfo.h` |
| `GUI/InvokeCallbackMessage.h` | a message header (copies `Messages::Message`/`GameMessage`): left for the coordinator's central fix of `Messages/Private/MemberFunctionMessageHandler.h` and `CTlkTable.h`. | that fix |
| `GUI/ComposeMorphTask.h` | a 200-line header of copied classes (`Multithreading::Event/Task/SynchSafePointer`, `std::basic_stringstream`, `std::ios_base`, `ECString`, `ECDynArray`, two `GraphicsStructuresManager`s); its two includers would need decompiling again on the real headers. Not attempted. | a class-by-class rewrite |
| `DADM/PacketBuffer.h` (part) | its stand-in `std::deque<unsigned int>` stays: the exe's `pop_front_value` (0x004A64F0) is not a `std::deque` member; `push_back` (0x0048DD20) is out of line. | a decision on `pop_front_value` (a DADM helper, or an LTCG-shaped call) |
