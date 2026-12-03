# Store::Store and the declaration count, measured (2026-12-02, Claude Opus 5.5)

Branch claude/other-exe-storeprobe (integration line, Store::Store 0x007ED830 registered NONMATCHING). Tool:
`tools/declcount_probe.py` (inserts k dummy declarations at a point, or removes lines, and checks the function with
daocheck). Background: dev/2026-12-02-gasglobalcontext.md, dev/decl-count-flaky.txt, docs/compiler_tips.md (a named
symbol hashes as index*32 mod 2048, so the index mod 64 counts).

## 1. The measured offsets

All six functions have period 64 (every k and k+64 agree; checked on 64 to 128 pairs each). "Window" = the net change
in declarations before the sensitive point that keeps (or makes) the function matching; a free function declaration
`void f();` counts 1.

| Function | Now | Matching residues mod 64 (inserted at the top) | Window around today's count |
|---|---|---|---|
| Store::Store 0x007ED830 | 702 bytes off | 4-6, 45-47, 51-58 | needs +4..+6, -6..-13 or -17..-19 |
| TextureManager::Load 0x00845D80 | MATCH | 0-2, 4, 8-9, 13-16, 20-33, 35-61, 63 | -1..+2, +4, -3..-29; flips at +3, -2, -30 |
| BuildPrimitiveBlueprint 0x00557590 | MATCH | 0-3, 11-32, 52-63 | -12..+3; flips at +4, -13 |
| GASGlobalContext 0x0093BF20 | NONMATCHING (46) | 1-6, 8, 10-13, 18-19, 22-31, 33-37, 39-59, 61-63 | needs +1 or -1 (at the top) |
| GFxButtonCharacter 0x009700C0 | MATCH | 0-4, 14-15, 17-63 | -47..+4; flips at +5 |
| GFxStaticTextCharacter 0x00943490 | MATCH | 0-28, 31-32, 47-63 | -17..+28; flips at +29, -18 |

Where the sensitive symbols are (insertions after that point never change the outcome, k = 0..127):

- Store::Store: in Store.h, at the end of the class body. Inserting anywhere from the top of the unit down to the
  line before Store's closing `};` gives the same pattern (include:0..4 of Store.cpp, each of the 40 headers
  Store.h pulls in, hoisted with `--expand 5`, and Store.h lines 15, 26, 29, 57, 76, 87, 90-94). After `};` (Store.h
  line 95, the rest of Store.h's closure, includes 6..40 and all of Store.cpp after its includes) nothing matches
  at any k. So: Store::Store's outcome = (number of declarations from the top of Store.cpp through Store's class
  body) mod 64. Store.cpp's own text, its 10 body-less `template <>` lines, its local helpers and every header it
  includes after Store.h do not matter.
- TextureManager::Load: the same pattern at the top and after the includes, a different one right before the
  function: the symbols are in TextureManagerLoad.cpp itself; every header of its closure shifts it.
- BuildPrimitiveBlueprint: the same pattern at the top, after the includes and right before the function: the
  count up to the function, wherever the change is.
- GASGlobalContext: after the includes no k matches; before the constructor: residues 2, 5-13, 18, 26-33, 48-53, 63.
- GFxButtonCharacter / GFxStaticTextCharacter: after the includes every k matches (symbols in their own headers,
  as dev/2026-12-02-gasglobalcontext.md found for the button).

What a removal weighs (measured on Store::Store, `--remove ... --range 0 17/40`):

| Declaration removed | Weight |
|---|---|
| `void f();` at namespace scope (the probe's dummy) | 1 |
| a member function declaration (Stub.h, ResMan.h, Quaternion.h, static in Vector3Decl.h) | 2 |
| two member function declarations (Stub.h 57-58) | 4 |
| a data member (Store.h `pad_049C`) | 1 |
| body-less `template <>` of our own template's member (ListQueue.h `DeleteAll`) | 2 |
| body-less `template <>` of `std::map::operator[]` (MessageFactoryRegistry.h) | 2 |
| body-less `template <>` of a `basic_string<wchar_t, ..., StringAllocator>` member (ECString.h `find_first_of`) | 13 |

Shared headers: Store's pre-class region (69 project headers) shares 46 with TextureManagerLoad, 10 with
BuildPrimitiveBlueprint (ECString.h, StringAllocator.h, Mutex.h, dao_vc8_intrin.h, ECList.h, ECDynArray.h,
ListQueue.h, Vector4f.h, Vector3.h, Vector3Decl.h; all but Vector4f.h also in TextureManagerLoad's). The three Scaleform functions share only NoWinClassMacros.h with
it. A uniform change in a header of all three must stay in -12..-6 (Store needs -6..-13, Load allows -3..-29, the
blueprint -12..+3); in a Store+Load header in -6..-13, -17..-19 or +4; a Store-only header can use any Store window.

## 2. Inventory of Store.cpp's closure (152 project headers + the unit)

Counted with a scratch scanner (build/tmp/dc/inventory.py, not committed) over the /showIncludes closure.

- One function, several declarations (two "views" of one exe function: an out-pointer form beside a by-value form, a
  `void *` form beside a typed one, static __stdcall beside a member): 74 functions, 88 excess declarations
  (ours minus the exe's functions of that name). By region:
  - after Store's class (no effect on it): 29 (BlockRef.h 8, StructReader.h 13, MeleeRing.h 5, CCCreature.h 2,
    MovementController.h 1, DADM.h 1).
  - Store only (weight 2 each): 17: Quaternion.h 8 (FromTo 2, GetXAxis 2, GetYAxis, GetZAxis, FromYawPitchRoll,
    RotateVector), ScriptVariableTable.h 3 (AddValueField, GetSaveLabelForType, WriteValueField: each has both forms
    defined in src/Scripting/ScriptVariableTable.cpp), ScriptVariableKey::GetName 1, CResGFF::ReadFieldCResRef 1,
    CResRef::CopyLowered 1, CGameEffect::Prepare 1, ItemPossessor::RemoveItemFromItsLocation 1,
    CCObject::RunEventScript 1.
  - Store + TextureManagerLoad: 27: ResMan.h 9, Resources.h 5, Stub.h 13 (overloads of one folded body).
  - Store + both: 12: ECString.h 3 (EqualsNoCase, Format, Insert), Vector3Decl.h 9.
  - Store + blueprint: 3 (Vector4f.h AddHomogeneous, ScaledXYZ, SubHomogeneous), plus VectorUA4f's DivideByW and
    SetFromVector3W (0x004D4E10, 0x004D4E90) declared on Vector4f too.
- Two names for one function, found by address: CCObject.h `GetObjectInteractive` = `IsPickable` (0x0069A020),
  CCObject.h's non-virtual `ReleaseAnimation` = CCItem's virtual (0x00752B80). The other 24 same-address groups are
  linker folds (Stub, `_purecall`, NoOp_8, ...) or overrides, which are legitimate.
- **Store's message handlers**: Store.h declares `HandleMessage_BuyItemMessage` / `_OpenStoreMessage` /
  `_SellItemMessage` / `_CloseStoreMessage` (the address library's names) and also four `HandleMessage` overloads
  that are never defined, only named by the handler templates. The exe's RTTI names the templates
  `MemberFunctionMessageHandler<Store,BuyItemMessage,&Store::HandleMessage>` (vftables 0x00B24154..0x00B24178): the
  original had the four `HandleMessage` overloads only. The `_X` declarations are 4 extra member declarations
  (weight 8) inside Store's class.
- Body-less `template <>` declarations: 31 in the closure: 10 in Store.cpp (no effect), 14 in headers after Store
  (ChunkPool.h 6, VC8StringOperations.h 5, DADM.h 3; no effect), 7 before Store's class: ECString.h 4
  (basic_string find_first_of/find_first_not_of/find_last_of/find_last_not_of, weight 13 each), ListQueue.h 2
  (weight 2 each), MessageFactoryRegistry.h 1 (weight 2). Removing the 7 (another agent's work) moves Store by
  -(52 + 4 + 2) = -58 = +6 mod 64 if the four ECString ones weigh 13 each: inside Store's +4..+6 window on its own,
  while TextureManager::Load and BuildPrimitiveBlueprint (ECString.h and ListQueue.h only) move by -56 = +8: the
  load still matches (residue 8), the blueprint flips (it matches 0-3 and 11-32).
- Stand-in helpers: Stub.h (the address library's fold class, 93 member declarations, not an original class) sits
  before Store's class (via Resources.h / IAttribute.h); `Attribute<ECHashMap...>::HasKey` (static __forceinline,
  SmartData/Attribute.h) and Store.cpp's `TemplateName`, `InventoryFlagGuard`, `IteratorValid/Current/Next`
  (after the includes: no effect).
- Exe functions the closure's classes have and our headers do not declare (address library, function names, no
  adjustor thunks or implicit copy constructors): 19: AddInXmlEntry::IsComplete, ::ToAddInRecord (Store+T region);
  CCObject::CallAttributeVfunction15, ::GetItemContainer, Message::Read_Bool/Read_Int/... (9), TlkString::ReadFromStruct
  (Store-only region); CCCreature::ApplyGhostVfxToItem, CCCreature_Clone, CCPlaceable's three HandleMessage_*,
  SetFullScreenGUIMessage_FromName (after Store's class).
- Placeholder names (vf1C0, unk14, vfNN in the Fesl listeners) do not change the count; Store's `pad_049C` is a
  data member (weight 1) standing for whatever the original had in 0x49C..0x4A0.

## 3. Plan

Measured: dropping the four `HandleMessage_X` declarations and naming the definitions `HandleMessage` (Store.cpp
only; nothing else references the `_X` names) gives **Store::Store MATCH, and 29 of 29 functions of Store.cpp
MATCH** (daocheck on a copy, Store.h edited in place and restored). With it the window becomes -5..+2 (also
-9..-11, +12..+14). Store.h is in no other sensitive function's closure.

Order, because other agents are still changing headers (template<> removal, Fesl/GFx headers, destructor shapes):

1. Let the header work land. Then re-measure: `python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --range
   0 64 --jobs 4` (about 2 minutes) gives Store's window again; do the same for 0x00845D80 and 0x00557590.
2. Apply the HandleMessage fix (weight -8, Store-only). If the re-measured window contains -8, Store::Store matches:
   remove its NONMATCHING marker and dev/nonmatching.tsv row in the same commit.
3. If not, add or drop real fixes from the Store-only region until the net lands in the window (each -2): the
   Quaternion.h views (8), ScriptVariableTable.h (3, each needs its second definition merged), ScriptVariableKey,
   CResGFF, CResRef, CGameEffect, ItemPossessor, CCObject (RunEventScript, GetObjectInteractive, ReleaseAnimation),
   MessageFactoryRegistry.h's `template <>` (-2). Or, toward +: missing exe-witnessed members of those classes
   (TlkString::ReadFromStruct, CCObject::CallAttributeVfunction15, +2 each). Fixes in shared headers (ResMan.h,
   Resources.h, Stub.h, ECString.h, Vector3Decl.h, Vector4f.h, ListQueue.h) move TextureManager::Load and/or
   BuildPrimitiveBlueprint as well: keep each batch inside the windows of section 1 (re-measure them too).
4. Gates as usual: daocheck on every includer of a changed header, the six functions here, measuring link.

Any later edit of the 69 headers before Store's class moves Store::Store again (it is a function of the count mod
64, 15 of 64 residues match). It stays matched for good only when that part of the closure has the original's
declarations; every duplicate removed and every missing member added gets closer to that.

## Reproduce

    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --at top --at includes --at before --range 0 192
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --at all-includes --range 0 64
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --expand 5 --at include:44 --at include:45 --range 0 64
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --at include/Store.h:94 --at include/Store.h:95 --range 0 64
    python tools/declcount_probe.py src/Game/Store.cpp 0x007ED830 --remove include/Stub.h:57 --range 0 17
