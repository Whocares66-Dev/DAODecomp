# Cluster GF: the private Gff4::File copies (2026-11-24)

Off master ff589991b. 98 src files defined their own `Gff4::File` (none a private `RootedFile`; include/Gff4/RootedFile.h
already exists). 55 now use the real `Gff4/File.h` and `Gff4/Block.h`; 43 keep master's version, by cause below.

## Measurement

236 units: every unit reaching `Gff4/File.h` or `Gff4/Block.h` in either tree, every changed file, and the 98. Master
ff589991b exported with `git archive` and checked the same way (scripts in the ignored `scratch/gf/`).

| | MATCH | No-compile |
|---|---:|---:|
| Master | 305 of 313 | 0 |
| Branch | 305 of 313 | 0 |

None lost, none worse, none gained. 93 private class definitions removed from src, none added.

## Header changes (each measured in the reach above)

- `File.h`: the type-word members take `TypeWord` (GetTypeAlignment, GetTypeSize, their Fwd forms, GetTypeLayoutFwd,
  NewBlockFwd, NewBlock). Callers pass either a `TypeWord` or a raw word (its constructor converts); the library's rows
  say `unsigned int`, and the bytes are the same. `NewBlock(File*, TypeWord, unsigned count, void* data)`, the order
  NewBlockFwd 0x004DB0E0 and RootedFile::CommitRootBlock call it with; `NewBlockFwd` returns `Block*`.
  `NewUInt32Value` 0x007028A0 added.
- `Block.h`: `FindChild(unsigned, Block**)` (both copies 0x004D9DB0 / 0x004D9E10 updated; their callers hold a
  `Block*`). The *Checked readers' second argument is the field's `TypeWord` (callers pass `Field::typeWord`); their
  own files on Block.h now say so (it is unused in the body). Writers added from their own files: WriteUint32
  0x00474E10 (`const unsigned int*`), WriteVector4AlignedAt 0x005FE3E0, WriteByte 0x0062A040, ReadTlkStringAt 0x0062F700,
  WriteUInt64 0x00642DF0, WriteVector4At 0x00695470, WriteUInt16 0x006EACE0. Three unnamed helpers, named from their
  bodies (INFERRED, unnamed upstream): SetChild 0x004DC530 (clears/deletes the child at the offset, inserts the new one,
  writes the offset word), RemoveChild 0x004DC680, ResizeData 0x004DC750 (reallocates with memset/memmove).
- Private stand-ins for the type word (`FieldSize`, `BlockType`, `TypeRef`) replaced by `TypeWord`.

## Kept as on master (43), by cause

- **RootedFile members under File's name** (wait on addr-lib): GetRootRef 0x004DAAA0 and IsRootBlockValid 0x004DB5B0
  read this+0x30 (RootedFile::rootBlock; File is 0x2C), and the five Online callers of GetRootRef
  (0x0047BDF0, 0x0047C260, 0x00480FB0, 0x004869D0, 0x0048A770) hold a `File*` that is a `RootedFile*`.
- **File::Reset 0x004DEF00**: on the real header (`head.unk14 = 0; head.unk18 = 0; templates.Clear(false);`) every
  byte matches, but the callee 0x004DED50 is named std::vector<Gff4::Template>::_Tidy upstream; it is
  ECDynArray<Gff4::Template>::Clear(bool) (below). Switch it when the name lands.
- **Fake vector internals in File's own members** (need ECDynArray members or the vector's real form): SetRootTemplate
  0x004DE780, ReadTemplates 0x004DEF20, AddBuiltTemplate 0x004DF060, ExpandStructTemplates 0x004DE0D0, BuildTemplate
  0x004DDE40, DefineRootTemplate 0x004DEA20, FindTemplateByLabel 0x004DA6B0, AddInList::WriteToSave 0x005F03D0,
  MeshBuilderXML2::TakeResult 0x00581200.
- **GetTemplateView's two forms**: 0x004D9D50 defines it on Template.h's `View` (const), 0x004D9F10 on `void*`; the
  header has `TemplateView*`. View and TemplateView are one 16-byte type, declared twice; settle that first.
- **FlatFile's private-layout files** (FF left them): MakeAlignedStruct 0x00A2BB00, BuildImage 0x00A2BF50, Reset
  0x00A2C240, the constructor 0x00A2C3C0.
- **Block's children map typed privately**: IsUnset 0x004DACD0, IsBlockSizeValid 0x004DB100 (Block.h types it void*).
- **Out-of-line copy of the implicit ~File**: 0x004DDC70 (a link set-aside, as File.h says).
- **A private inline helper on Block**: ResizeList 0x004DD730 (`Block::Prepare`).
- **SetString and its fake wstring**: SetString 0x00478A40, SetStringById 0x004799E0, SetListElementString 0x0069BE50.
- **String readers returning by value**: GetStringById 0x00479960, GetListElementString 0x0069BDE0, GetTlkString
  0x00630880 (Block.h keeps the result-pointer form the readers' own files have).
- **The quaternion reader's argument has a destructor**: GetQuaternion 0x00697C10, GetListElementQuaternion 0x00A5B330
  (with TypeWord, 45 bytes differ: the caller's unwind state for the argument goes).
- **Other**: SetFileTypeAndVersion 0x004D9820 (calls a folded two-store helper, 0x00899700 CLCDBase::SetOrigin, as a File
  member), SetWideString 0x006432A0 (`void*` text vs SetStringPtr's `wchar_t**`), GetReferenceField 0x00643310 (its
  Handle differs from BlockRef.h's), GetStructListElement 0x004DB2E0 (BlockRef.h's constructor stores in another order:
  132 vs 118 bytes), SetListElementVector3 0x00799C30 (`const float*` vs `__m128*`), SetListElementFloat 0x00A5A890
  (writes through Field::StoreFloat on the child block), LoadProfileOfferList 0x0047F3B0, CCArea::ReadAreaEffectList
  0x0067E0D0 (BlockRef.h's GetStructListElement returns void*).

## Names for addr-lib

1. Checked: 0x004DED50, named std::vector<Gff4::Template>::_Tidy, takes a byte argument and branches on it (erase,
   then swap; or resize), `ret 4`, and calls the vector's real _Tidy 0x004DC300: the shape of
   ECDynArray<unsigned int>::Clear 0x00634F20. Proposed ECBase::ECDynArray<Gff4::Template>::Clear (bool release).
2. For check: 0x004DAAA0 Gff4::File::GetRootRef and 0x004DB5B0 Gff4::File::IsRootBlockValid read this+0x30, past
   File's 0x2C bytes (RootedFile::rootBlock): RootedFile::GetRootRef (returns a BlockRef {rootBlock, 0, root label})
   and RootedFile::IsRootBlockValid.
3. Unnamed, names inferred from the bodies: 0x004DC530 Gff4::Block::SetChild, 0x004DC680 Gff4::Block::RemoveChild,
   0x004DC750 Gff4::Block::ResizeData.

## GF2: addr-lib's renames followed (2026-11-24)

addr-lib renamed 0x004DAAA0 Gff4::RootedFile::GetRootRef and 0x004DB5B0 Gff4::RootedFile::IsRootBlockValid (both read
+0x30, RootedFile::rootBlock) and 0x004DED50 ECBase::ECDynArray<Gff4::Template>::Clear(bool).

- `include/Gff4/RootedFile.h` declares both members (`BlockRef GetRootRef()`, ret 4 with the hidden result;
  `bool IsRootBlockValid()`); `class BlockRef` is forward-declared there.
- Their own files define them on the real RootedFile (GetRootRef builds `BlockRef(rootBlock, 0, view.GetLabel())`
  from a TemplateView); File::Reset is `head.unk14 = 0; head.unk18 = 0; templates.Clear(false);` on the real File.h.
- 17 callers moved off their `#define ReadTemplates(...)` / `#define File()` declaration injections and private
  `Gff4::File` classes onto RootedFile.h: the ten SaveGame accessors (GetCampaignStruct, GetPartyListStruct,
  GetPlayerCharStruct, GetGameStateStruct, GetVersionStruct, GetMetaRootStruct, GetRootStruct, GetStorySoFarStruct,
  GetPlayerCharCharStruct, CreateFile, plus IsFileValid's IsRootBlockValid) and the seven Online callers.
  Where the file used the out-pointer form (`GetRootRef(&ref)`), the local is now initialised from the call
  (`BlockRef ref = file->GetRootRef();`): assigning it to an earlier-declared local adds a copy (CreateFile: 385 vs
  368 bytes), initialising it constructs in place.
- Most of these also moved onto the real BlockRef.h (their private BlockRef/Ref copies are gone).
  Kept private: GetPlayerCharCharStruct's and CreateFile's BlockRef (their GetReferenceField/ResolveReference results
  are used as BlockRefs, while BlockRef.h returns `Handle` for those: unifying Handle with BlockRef is a BlockRef.h
  step, reach 136), LoadProfileFile's (GetRawDword's form), LoadProfileOfferList's (the unit's ECDynArray/AddInItem
  renames keep it off the real headers; its private `File` copy is renamed `RootedFile`, the same stand-in).
- OnAuthFailed's fake `std::vector` template is gone (the real vector, with push_back declared out of line).

Measured: RootedFile.h's transitive reach (94 units) plus the changed files, 96 units, against an export of master
08315afee checked the same way: 121 -> 139 of 139 MATCH, 18 better, none worse, all compile. Class definitions in src:
18 removed, 1 renamed (LoadProfileOfferList's File -> RootedFile).

Still kept from GF's list (causes unchanged): the fake-vector File members, GetTemplateView's two forms, FlatFile's
private-layout files, Block's children map (IsUnset 0x004DACD0, IsBlockSizeValid 0x004DB100, with WriteBlock and the
FindChild pair: Block.h's `void* children` would become `Map<unsigned int, Block*>*`, a Block.h step with Map.h's
iteration forms), ~File's out-of-line copy, ResizeList, SetString, the string and quaternion readers, and the others.
