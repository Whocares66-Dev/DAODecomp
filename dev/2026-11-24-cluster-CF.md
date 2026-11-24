# 2026-11-24: cluster CF, real Gff4::File and Gff4::Block headers

Prerequisite for restoring the Gff4 translation unit (dev/2026-11-24-tu-pilot.md).

## The classes, from the exe

- `include/Gff4/Block.h`: 0x18 bytes, from structs.csv and Block::Block 0x004D9450 (stores all six words; NewBlock
  pushes 0x18). Fields: file +0, typeWord +4, data +8, size +0xC, buffer +0x10, children +0x14. Members by address,
  with the signatures their own matched files compile to (constructor, Clear, FindChild, IsUnset, and the readers and
  writers). The readers/writers at 0x0047xxxx..0x006Exxxx sit beside their first caller in other objects: header-inline
  in the original; kept out of line here as each copy is matched in its own file (the pilot's rule, to be applied when
  the translation unit is restored).
- `include/Gff4/File.h`: 0x2C bytes. `FileHeader head` (seven words; File() 0x004DEE40 zeroes them and sets 'GFF ',
  'V4.0', 'PC  ') and `ECBase::ECDynArray<Template> templates` (+0x1C, count constructor 0x004DECD0).
  - Its destructor is implicit: RootedFile::~RootedFile 0x004DF490 inlines it (calls the template array's destructor
    0x004DDC20 directly). 0x004DDC70, named File::~File, is the out-of-line copy; its own file keeps defining it.
  - The template array's assignment is out of line (0x004DDC80, declared as an explicit specialization).
  - Members with their own files' signatures; GetTypeSizeFwd and GetTemplateViewRef take the form most callers use
    (TypeWord, TemplateView*), their own files keep their old forms for now.
- `include/Gff4/RootedFile.h`: on File.h and Block.h; its fake one-parameter std::vector and its File/Block copies
  are gone.
- `include/ECBase/ECDynArray.h`: `operator=` declared and defined out of class without `inline`: one COMDAT per
  element type. The exe has about 30 such wrappers (push other; call vector::operator=; return this), e.g.
  ECDynArray<PrereqItem> 0x0049C7E0, <ECString> 0x004AC490, <Gff4::Template> 0x004DE3A0
  (scratch/cf_opeq.py lists them). RootedFile::CommitRootBlock calls 0x004DE3A0 for `templates = other.templates`.

## A second class named Gff4::File

The library names two families `Gff4::File::`: the real File at 0x004D96A0..0x004DF230, and
0x00A2B720..0x00A2C3C0 (MakeSortedStruct, AppendData, MakeAlignedStruct, AllocStruct, AllocStructArray,
AddDwordArray, AddCountedBlock, BuildImage, Reset 0x00A2C240, File 0x00A2C3C0). The second family is the flat
writer's: 0x00A2C3C0 builds members at +0x2C (ECDynArray<unsigned char>), +0x40 (hash_map), +0x70, +0x80
(WStringMap) beyond File's 0x2C, and Gff4::FlatFile::~FlatFile 0x0056CE50 destroys exactly those; AllocStruct
0x00A2BD90 uses +0x40. FlatFile derives from File (it calls File::GetTemplateView/GetStructAlignment with its own
`this`) but its constructor does not run File() (no 'PC  ' store; its own header stores come after its members). So
these ten are FlatFile's members, not File's: sent for renaming. include/Gff4/FlatRef.h's `struct File` copy (with
AllocStructArray and GetTemplateView) is that flat family; it moves once the names land.

## Units

- 56 includers lost the `#define vector X` / `#define std X` renames that only dodged RootedFile.h's fake vector.
- EC/WorldTimer.h (19 includers) and CreaturePropertyAttribute.h lost their Gff4 FieldType/Template/RootedFile/vector
  copies (WorldTimer.h forward-declares RootedFile; WorldTimer.cpp includes RootedFile.h and builds its template with
  the file-local field helper, as the matched save-struct files do).
- CCTriggerTrap::RegisterSaveStruct 0x0079BAD0 and CCCreatureStats::SaveSchema 0x0071DE50: their private template
  holders are the real Gff4::Template (name-only before, MATCH now).
- SaveGame::~SaveGame 0x00642E50 and SaveGame::CreateMetaFile 0x00648050: private std::wstring -> ECBase::ECString.
- SaveGame::PrepareTemplates: its `#define File() File(); int FindTemplateByLabel(...)` injection gone (the header
  declares the member).
- tools/adopt.py on File.h/Block.h: 29 files dropped their private File or Block copy and still match.
  Private copies in src: File 121 -> 119 files, Block 102 -> 75.

## Measured

Every unit reaching ECDynArray.h, File.h, Block.h, RootedFile.h, WorldTimer.h, CAIEvent.h or
CreaturePropertyAttribute.h, every candidate file and every changed file: 608 units, against master b1082bf7f's
own results (its tree exported and checked the same way). Excluding the 9 files the combined CR+CS fork owns
(measured unedited: all as on master): 949 -> 949 MATCH, 3 better, 3 worse. The 3 worse are RootedFile.cpp's
DefineRootTemplate, AddTemplate and CommitRootBlock, 0 bytes differing, waiting on two library names:
0x004DE340 (ECDynArray<Gff4::Template>'s copy constructor) and 0x004DE3A0 (its operator=).

## Left, by cause

- Adoption failures (134 files): mostly members the headers do not declare yet, in the copies' guessed forms:
  File::GetTemplateViewRef/GetTemplateView (TemplateView vs private View types), GetRootRef (private Ref ->
  BlockRef?), the flat family's AppendData/BuildImage/AllocStruct (FlatFile's, above), Block's ReadUInt64,
  WriteUint32, WriteByte... and argument-type mismatches (C2664) where a copy passes its own types.
- Own member files still on private copies: those whose signature differs from the callers' majority
  (GetTemplateViewRef, GetTypeSizeFwd, GetTemplateView, DefineRootTemplate's TemplateArg*).
- The Block children map's type (FindChild, Clear use a private map wrapper over std::map<unsigned, Block*>).

Scripts: scratch/cf_*.py (survey, reach/check/diff, adoption, failure classes).
