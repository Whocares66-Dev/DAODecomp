# Cluster AD: the AddIn headers (2026-11-24)

## Result

- `include/AddInItem.h` and `include/AddInRecord.h` are on the real types: `ECBase::ECString` fields, `ECBase::ECDynArray`
  arrays, no private std/ECString/ECDynArray. New real headers for what they carried privately:
  `Online/EntitlementInfo.h`, `PrereqItem.h` (PrereqItem, PRCItem), `TiXml.h` (the game's own global TinyXML subset),
  `EclipseGame.h`. `Eclipse/IPlatform.h` slot 23 is `ECBase::ECString GetExecutableVersion()` (its definition
  0x004142C0 already declared it so); the 10 PlatformWin32 view files override it with that signature.
- On the real headers: `AddInItem.cpp`, `AddInRecord.cpp`, the four ECDynArray instantiation files (At <AddInRecord>
  0x004782A0, GetCount <AddInItem> 0x00479930, RemoveAt <AddInItem> 0x004A25B0, Clear <AddInItem> 0x004A29E0, all MATCH;
  GetCount is VC8's size(), RemoveAt a range erase).
- **Not moved: 23 includers.** Each was rewritten once or examined; the ones with string temporaries cannot match on the
  current ECString.h (below). They include `include/Legacy/AddInItemStandIns.h` / `AddInRecordStandIns.h`, master's old
  header text moved verbatim, and match exactly as on master. Those two Legacy files go when their includers move.

## The blocker: ECString's constructors are inline over the pool string's out-of-line members

The exe recomputes a temporary ECString's address after calling its constructor (e.g. `lea eax,[esp+0x3c]` after
`call 0x004C0D90` in AddInItem::ParsePrereqItem 0x0049E290 +0x1C1; `lea edx,[esp+0x2c]` after `call 0x004C2480` in
OnlineFeatures::SaveProfileAddinList 0x0047BF60 +0xFE). VC8 reuses eax (the constructor's `this`) when the constructor
called is the object's own; it recomputes when an inline constructor wraps a call to the base's out-of-line one.
Test (scratch/ad/hyp_0047BF60.cpp, not committed): `class ECString : public PoolString { ECString(const wchar_t* t) :
PoolString(t) {} ~ECString() {} };` with `template<> PoolString::basic_string(const wchar_t*);` and `~basic_string()`
declared out of line: SaveProfileAddinList's construction sequences then match the exe byte for byte (score 288 ->
27; what remains is the two empty strings sharing one slot, which master gets from an inline helper). So ECString.h's
default, `const wchar_t*` and `const char*` constructors and its destructor should be inline over PoolString's
out-of-line members (0x004C0D90, 0x004C2480, 0x004C4140, 0x004C0DB0). That is ECString.h's owner's change (wide reach;
BuildPrimitiveBlueprint is sensitive to it); master's per-file workarounds (alternatename to the wstring constructor,
storage helpers) exist because of it. Until then the 23 includers stay on the Legacy headers.

## Before/after

| | Before | After |
|---|---|---|
| AddInItem.h private classes | std::wstring, std::pair, std::vector, ECString, EntitlementInfo, PrereqItem, PRCItem, TiXmlNode, TiXmlElement | none (real headers) |
| AddInRecord.h private classes | two std/ECString/ECDynArray modes, String, GameObj, EclipseGame, CClientOptions | none |
| AddInItem.cpp own private classes | String, GameObj, EclipseGame, ECDynArray, PRCItem, PrereqItem | OfferManager (no real header) |
| AddInRecord.cpp | header's String/GameObj/EclipseGame/CClientOptions | String (ToLowerAscii, see names), CClientOptions view |
| Includers on the real headers | 0 | 4 ECDynArray files, the 2 class files, the 2 AddInsManager constructors, the message files |
| Includers on Legacy stand-ins | (all, via the headers) | 23 (blocked by ECString.h) |

## MATCH (61 files: every file reaching a changed or new header, against master 6a557433c's full check)

master 87 of 102, branch 88 of 103 (0x00413B00 DestroySplashScreen now compiles and matches).
- AddInItem.cpp: master 4 MATCH, now 5 (CheckGameVersion, operator=, ParseOfferFields gained). Byte-identical, waiting on
  names: ~AddInItem 0x004844D0, AddInItem() 0x00485EF0, AddInItem(const&) 0x0049D330. Worse by score (name-only on
  master, now differing): ParsePRCItem 0x0049E130 (84) and ParsePrereqItem 0x0049E290 (94): the ECString constructor
  shape above; ParseXml 0x004A1080 (340): two string temporaries' slots swapped, most likely the same cause.
- AddInRecord.cpp: master 5, now 5 (operator=, CheckGameVersion, GetLocalizedText gained); byte-identical waiting on
  names: ~AddInRecord 0x00484600, AddInRecord() 0x00486170, AddInRecord(const&) 0x005D8FD0. With the names, 8 of 8.

## structs.csv evidence rows

- Online::EntitlementInfo: +0x00 ECString (0x004741B8 call 0x004C0D90 with ecx = this), +0x24 ECString (0x004741BD lea
  ecx,[esi+0x24]; 0x004741C8 call 0x004C0D90); sizeof 0x40 (the PrereqItem array: 0x00485590 sub esp,0x40 for the
  fill value in ECDynArray<PrereqItem>::ECDynArray(unsigned) 0x00485550).
- AddInItem: +0x1B0 ECDynArray<PrereqItem> (0x0048608C call 0x00485550), +0x1C0 ECDynArray<PRCItem> (0x0048609D call
  0x004855C0); the strings ECString (0x00485F1E.. call 0x004C4140; ~ 0x00484526.. call 0x004C0DB0).
- AddInRecord: +0x294 ECDynArray<PrereqItem> (0x0048632E call 0x00485550); the strings ECString (0x00486199.. call
  0x004C0D90).
- EclipseGame +0xC8: the platform (Eclipse::IPlatform*); slot 23 (+0x5C) returns an ECString by value.

## Names (checked in the exe here)

1. 0x00485550 std::vector<PrereqItem>::vector(unsigned int) and 0x004855C0 std::vector<PRCItem>::vector(unsigned int)
   are ECBase::ECDynArray<PrereqItem>/<PRCItem>::ECDynArray(unsigned int): an empty vector, then resize when count > 0
   (0x00485590..0x004855A1), ECDynArray's count constructor.
2. 0x0049CCE0 / 0x0049CD40 (std::vector<...>::vector(const std::vector&)) are ECDynArray<PrereqItem>/<PRCItem>'s copy
   constructors: an empty vector, then the vector's operator= 0x0049C540 (0x0049CD08..0x0049CD1C).
3. 0x00483C00 std::vector<PrereqItem>::_Tidy is also ECDynArray<PrereqItem>::~ECDynArray (fold, as 0x0046C760).
4. 0x004C3970 / 0x004C3A50 String::ToLowerAscii are __thiscall on an ECString (size at +0x14): ECBase::ECString members
   (ECString.h's owner to declare; AddInRecord.cpp keeps a String view for it until then).
