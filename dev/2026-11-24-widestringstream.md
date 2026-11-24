# WideStringStream: the engine's string-stream wrapper (2026-11-24)

One real header, `include/WideStringStream.h`, for the class behind three set-asides once read as LTCG
(dev/2026-11-24-sameunit.md). The class name is INFERRED from the library's own `ResetWideStringStream`.

## The class, from the exe

| Member | Address | Evidence |
|---|---|---|
| `std::wstringstream stream` at +0, sizeof 0x88 | | users keep a 0x88-byte local; the ctor builds the stream as a complete object at +0 |
| `WideStringStream()` | 0x004D2A20 | `push 1; push 3; call basic_stringstream(openmode, flag); mov eax,esi; ret`: no argument, no flag of its own, so a member, not a base. MATCH |
| `~WideStringStream()` | 0x004D2640 | empty body compiles to it (folded with the stream's vbase destructor). MATCH |
| `ECString str() const` | 0x004D2660 | default ECString, `Assign(stream.str().c_str())`, return. MATCH (unnamed upstream) |
| `WideStringStream* ResetWideStringStream(ECString)` | 0x0050F440 | __thiscall, string by value (ret 0x1C), clears state, writes the text through ECString's 0x004C4BC0, returns this |
| `operator<<(const char*)` | inline | clear, then write: AddResponse's `ss << "(" << label << ") "` builds the label argument first |

## Units (baseline check-952b2da8f.jsonl)

| Unit | Before | After |
|---|---|---|
| src/Core/WideStringStream.cpp (new): 0x004D2640, 0x004D2660, 0x004D2A20 | absent | 3 MATCH |
| GuiFSCommand::GetObjectNameByID 0x007160B0 | score 328 | 0 bytes differ (dtor name) |
| GameModeDialog::AddResponse 0x00690810 | score 572 | 0 bytes differ (dtor name) |
| ReadXMLModelHierarchy 0x0059DE20 | 1611 | 1437 (VectorFrontOrNull, below) |
| Parse{Vector3,Matrix4,Float,IntAndVector3,Floats}Text | name | name (dtor name only) |
| Parse{Vector4,IntList,FloatList}Text | MATCH | name (dtor name only): master's copies declared the std vbase-destructor name |
| ReadXMLBoundingBox, ReadXMLJointRevolute, LoadIrradianceFile | name | name (dtor name only) |
| ReadXMLJointSpherical | name | name (dtor name + its private String's constructor) |
| Console::ExecuteFile, Morph::NodeInfo::WriteXML, ReadXMLStreamData, ResetWideStringStream | as master | unchanged (kept, below) |

All the "name" units above differ only in 0x004D2640's library name; they match once it is renamed
`WideStringStream::~WideStringStream` (dev/to-addr-lib-2026-11-24-widestringstream.tsv).

## Kept, by cause

- **0x0050F440 ResetWideStringStream** (MATCH on master's private copy): its body calls ECString's unnamed member
  0x004C4BC0 (string in ecx, the stream's wostream part as the argument). ECString.h is frozen: it needs
  `std::wostream& <name>(std::wostream* os)` declared there (address 0x004C4BC0). Then the file defines
  `WideStringStream::ResetWideStringStream` on the real header.
- **Console::ExecuteFile 0x00844640**: blocked by Resources.h (its own std::wstring, C2371 with the real one).
- **ReadXMLStreamData 0x005B48A0**: on the real XML_Document_Node.h, ECString and ECDynArray it compiles but scores
  934 (attribute temporaries passed differently: the file's ReadContext/stand-in idioms need a per-function rewrite
  with the string rules' literal helpers).
- **Morph::NodeInfo::WriteXML 0x0056B500** (MATCH on master): on the real class it schedules differently (score 3043);
  its private copy puts the wostream behind a virtual basic_ios base. Needs its own look, with its private vector,
  ECDynArray and Map copies.
- **ReadXMLModelHierarchy**: `VectorFrontOrNull` 0x00599C40 is __thiscall on the ECDynArray<ECString> (library:
  GraphicsStructures::VectorFrontOrNull<ECString>); ECDynArray.h (frozen) needs it as a member, then this unit should
  be at 0 bytes differing.

## For later

- The 6 WideStringStream files owned by other forks (build/out/wss-later.json): ScaleformAtlasReader.cpp,
  Joint.cpp, FBRenderTargetResource.cpp, MaterialArtMatrix4x4f.cpp, MaterialArtVector4f.cpp, XMLBuilderBase.cpp.
- The Parse*Text units still declare `class GraphicsStructures` privately (thiscall readers whose `this` is unknown).
- ECString.h needs: 0x004C4BC0 (above). ECDynArray.h needs: VectorFrontOrNull 0x00599C40 as a member.
