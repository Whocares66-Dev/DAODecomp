# Cluster FF: a real Gff4::FlatFile header (2026-11-24)

Branch worktree-agent-af9288aee54f68acd, off master e0aa39c4e.

## The class (include/Gff4/FlatFile.h)

`Gff4::FlatFile : public Gff4::File`, 0xAC bytes (a compile-time size check is in the header).

| Offset | Member | Evidence |
|---|---|---|
| +0x00 | `File` base: head (7 words), templates `ECDynArray<Template>` at +0x1C | its members call File's members on `this` (AllocStruct 0x00A2BD90 -> File::GetTemplateView 0x004D9D50, File::GetStructAlignment 0x004D96A0); the destructor 0x0056CE50 ends with the template array's destructor 0x004DDC20, as File's implicit destructor does |
| +0x2C | `data`, `ECDynArray<unsigned char>` | constructor 0x00A2C3C0 count-constructs it (0x00485630); AppendData 0x00A2B800 grows it |
| +0x3C | `alignment` | AppendData reads/writes it; the constructor stores 1 |
| +0x40 | `refs`, `ECHashMap<unsigned, unsigned, hash_compare<unsigned>>` | the constructor calls hash_map's constructor 0x00A2B6A0, then zeroes +0x68/+0x6C (ECHashMap's default key and value); GetRefAtOffset 0x00A2AEB0 calls ECHashMap::Find 0x008170B0; every Append* inserts through 0x00827140 |
| +0x70 | `image`, `ECDynArray<unsigned char>` | BuildImage, Reset; the destructor tidies it |
| +0x80 | `strings`, `WStringMap<unsigned int>` | constructor 0x004F6EB0, destructor 0x00461370; AddString 0x0056B220 |

The destructor `~FlatFile() {}` on this header matches 0x0056CE50 byte for byte (it scored 4 on master), which confirms
the layout and the File base.

The constructor stores the GFF header words after building every member (0x00A2C47E), so the base is not built by
File::File 0x004DEE40. The constructor's own file (0x00A2C3C0_Gff4_File_File.cpp) is left on its private layout
(it matches): moving it needs a second, inline File constructor that only builds head and templates; not done.

Signatures settled from the callers that only match one way:
- `File::GetTemplateView(TemplateView* out, unsigned index)` returns `out` (added to File.h): callers keep the returned
  pointer (FlatRef::GetStructListElement 0x00569220, MeshChunkXMLBuilder 0x0057FBE0). A by-value form makes the compiler
  copy or re-derive the address.
- `FlatFile::GetRootRef(FlatRef* out)` and `GetRefAtOffset(FlatRef* out, unsigned)` return `out`: MeshBuilderXML2::
  EndElement 0x00580D60 keeps the returned pointer in ebp.
- `ECHashMap::Find(const K&)` declared in ECBase/ECHashMap.h (0x008170B0, out of line).
- The template array's push_back (0x004DEC40) is declared out of line in FlatFile.h.

## FlatRef.h

The fake `Gff4::File` (with AllocStructArray/GetTemplateView), `Buf`, and `FlatFile : File` (pad + AppendUIntArray,
AddString, GetOffsetFirstRefAt) are gone: FlatRef.h forward-declares `FlatFile`; files that call its members include
Gff4/FlatFile.h. The macro injections into the fake class (`#define AddString(arg) AddString(arg); ...`,
`#define GetTemplateView(...)`, `#define File FlatRefFileBase`) are removed from FillGff, EndElement, ReadXMLJoint,
ReadXMLShape, GetRootRef and GetRefAtOffset.

Also moved onto real types on the way:
- MeshChunkXMLBuilder.cpp: its fake `std::list` and `stdext::hash_map` are replaced by the real
  `stdext::hash_map<ECString, ECString, ECHashParams<ECString>>`, with operator[] (0x004889D0) and lower_bound
  (0x00A28B50) declared out of line. New header ECBase/ECStringHashParams.h: the ECString hash traits (Crc32Wide, as
  lower_bound 0x00A28B50 hashes).
- ReadXMLNodeMesh 0x0059E5F0: its fake std::wstring and ECString are replaced by the real ECString (now MATCH).
- MeshBuilderXML2's constructor 0x005831F0: its fake std::vector, ECDynArray, SynchSafePointer and Gff4::File are
  replaced by the real headers.
- XMLToGff4Converter's constructor 0x005A60D0: its fake WStringMap and its `GraphicsStructures::File` with
  `/alternatename` pragmas are gone (real FlatFile, WStringMap, ECDynArray<unsigned int>).
- EndElement 0x00580D60: its fake ECDynArray is gone (ECDynArray::Back; the out-of-line At 0x005C1770 declared as a
  specialization for `<XMLBuilder*>`).

## Measurement

308 files (every unit reaching FlatRef.h, FlatFile.h, File.h, MeshChunkXMLBuilder.h, ECHashMap.h,
ECStringHashParams.h, plus every changed file), checked here and in an export of master e0aa39c4e checked the same
way: 277 -> 303 MATCH of 322 functions; 26 better, 0 worse, every unit compiles. Stand-ins: 54 private class
definitions removed from src, none added.

Back to MATCH (22 of the 24 lost to the renames, plus 4 that failed on master): the Append* family (AppendArray,
AddBlob16, AppendByteArray, AppendUIntArray, AppendUShortArray, AppendVector4Array, WriteUIntList), AllocStruct,
AllocStructArray, AddDwordArray, AddCountedBlock, SetRootTemplate, AddSortedTemplate, AddAlignedTemplate (was 4),
~FlatFile (was 4), FillGff, WriteGff, MeshBuilderXML2::MeshBuilderXML2, ReadXMLShape, ReadXMLJoint, BuildMMH,
BuildPHY, MeshChunkXMLBuilder::WriteVertexDeclarators, EndElement (was 28), ReadXMLNodeMesh (was 92),
XMLToGff4Converter::XMLToGff4Converter (was 12).

## Left

- AddString 0x0056B220 (name-only, as on master, unchanged): it calls 0x00569F00, which returns bool (`find(key) !=
  end()`, `setne al`; AddString tests `al`). That is a WStringMap member, not std::map::count; WStringMap.h needs a
  `bool Contains(const ECString&)` (fork N2's header). On the real map's count it is 1 byte off.
- Still on private layouts, all matching: the FlatFile constructor 0x00A2C3C0 (see above), BuildImage 0x00A2BF50,
  MakeSortedStruct 0x00A2B720, MakeAlignedStruct 0x00A2BB00, FieldAlignmentGreater 0x00A2A630,
  GetOffsetFirstRefAt 0x00A2AEE0. Reset 0x00A2C240 (12 on master) too: it calls 0x00A2BA50 with a bool, which is
  likely an ECDynArray<unsigned char> member (Clear(bool)?), and hash_map::clear 0x0082BD10 out of line.
- StoreSpawnVolumeData 0x0059D560: its private extension `SpawnVolumeFile` no longer derives from FlatFile (no data,
  nonvirtual calls; still MATCH); the file keeps its own ECDynArray and `_SECURE_SCL 0`, its own rewrite.
- Messages/Private/ObserverArray.h (item 2): not done. Its fake ECDynArray has an inline default constructor, an
  inline copy constructor and DestroyAll; its users (Journal, ConversationRecord, CodexGroup, PartyTactics, ...) call
  DestroyAll and rely on the inline constructors. The real ECDynArray.h lacks DestroyAll (0x0068F840) and has the
  count and copy constructors out of line; ECDynArray.h belongs to fork N2. Needs for N2: DestroyAll(bool), and the
  inline-vs-out-of-line constructor question per user.

## For addr-lib-agent (verify first)

1. 0x00569F00 (`std::map<std::wstring,?>::count`): returns bool (`find != end`, `setne al`), called on a WStringMap
   (AddString 0x0056B220 on +0x80): a WStringMap member, e.g. `WStringMap<?>::Contains` (INFERRED name).
2. 0x00A2B720 (`Gff4::FlatFile::MakeSortedStruct`): its body never reads `this`, and Gff4::File's own members call it
   on a 0x2C-byte File (`File::SetRootTemplate` 0x004DE780, `AddBuiltTemplate` 0x004DF060, `ExpandStructTemplates`
   0x004DE0D0): a File member that FlatFile inherits (`Gff4::File::MakeSortedStruct`)? Likewise 0x00A2BB00
   MakeAlignedStruct calls File::GetTypeAlignment/GetTypeSize on its `this`. Left as FlatFile members here, as the
   library has them.
3. 0x00A2B560 is named `std::_Sort<...,Gff4::File::FieldAlignmentGreater>` while its siblings (0x00A2A670 ...) say
   `Gff4::FlatFile::FieldAlignmentGreater`: one class, two spellings.
4. 0x00827140 (unnamed): the refs map's insert, `stdext::_Hash<...hash_map<unsigned int,unsigned int>...>::insert(const
   value_type&)` (every FlatFile Append* calls it on +0x40).
5. 0x004889D0 / 0x00A28B50: the XML attribute map's operator[] and lower_bound, `stdext::hash_map<ECString,ECString,...>`
   with a Crc32Wide hash (0x004CA9A0).
