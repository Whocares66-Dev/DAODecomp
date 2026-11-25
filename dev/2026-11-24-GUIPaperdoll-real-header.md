# GUIPaperdoll: the real class is ready, 24 private-copy files and the Command headers block the swap

`dev/GUIPaperdoll.real-header.h` is include/GUI/GUIPaperdoll.h as the real class: `class GUIPaperdoll : public
SmartData::SmartObject`, DAO_DECLARE_CLASS_INFO_MEMBER (parent MessageReceiver::s_classInfo), the 5 vftable slots,
classview's exact method signatures, members typed where the exe proves the type (attrCC, tokenObserver, field78,
attr100 ECDynArray<CharData*>, attr144, attr154, vectors) and padded elsewhere, nested TattooEntry and CharData
inside. It compiles alone, and its size (0x320, Clone 0x007BE420) and 26 member offsets are asserted. The slider
floats at +0x1F8..+0x27C keep the alias unions the matched sources use.

Reach of include/GUI/GUIPaperdoll.h: 96 files, 96 MATCH before. With the real header 72 MATCH, 24 lost. Every loss is a
private copy the file declares itself (the VM's rip removes them); none is a layout error:

- `SmartData::Attribute` as a non-template stand-in (SmartData/Attribute.h is a template): CharGenStartMessage,
  CharGenResetCreatureMessage, GetPortraitLookUpDown, GetPortraitTurnLeftRight, SetPortraitMoveLeftRight,
  SetPortraitExpression (and they read `data.Get().attr...`/`attr.Get()`, members the real class types as attrCC)
- `class Stub` / `namespace Stub` declared in the file against include/Stub.h (via IAttribute.h): GetPortraitBackground,
  SetPortraitLookUpDown, SetPortraitTurnLeftRight, SetPortraitCameraDistance, SetPortraitMoveUpDown, SetPortraitBackground
- own `operator new(size_t, void*)`: Data/MemberSetterFunctor.cpp (any header that includes <new>/<vector> breaks it)
- own `TokenStringObserver`: RefreshTokens; own `ECDynArray`: SetSkinTone; own `std::vector` (1 argument): AddAppearanceSlider
- member names only the stand-in view had: `unk58` (RefreshSourceCreature, GetHeroRaceGenderIndex: real name field58),
  `unk140` (SetMode: field140), `attr1c` (RegisterTokens: the SmartObject base subobject), `tattooBegin` (GetTattooCount:
  ECDynArray tattoos), a `Quaternion*` view of +0x120 (RotatePaperdollRight), `HandleMessage_LoadSeededCharactersMessage`
  (not a classview signature)

Second blocker, the duplicate-class gate: include/GUI/GUIPaperdoll/Command*.h each define a shell `class GUIPaperdoll`
with a nested Command (stand-in `SmartData::Attribute` inside), so they cannot be included with the real class;
include/GUI/ComposeMorphTask.h defines a stand-in `class HeadPreset` plus its own `std::wstring`, `ECString`,
`ECDynArray`, so the new real GUI/HeadPreset.h fails the gate's dup check against it (matched there:
ComposeMorphTask::ComposeMorphTask and ~ComposeMorphTask, which use the stand-in's pad). Both go with the rip of those
files; the real HeadPreset.h and the Morph*ParamList headers are what they should switch to.

Committed instead, with no MATCH lost (96 + 49 files rechecked): the nested definitions in
include/GUI/GUIPaperdollEntries.h (needs the class body's `class TattooEntry; class CharData;`), and slot 4 in the flat view.
Swap order when the VM has ripped the 24 files: move the two nested classes into the real header, take the real header,
delete GUIPaperdollEntries.h, rewrite the Command headers as out-of-class `class GUIPaperdoll::Command`.

Layout facts found while doing it (exe-checked): CharData is 0x158 bytes (allocation 0x007BB293); GUIAchievementInfo
0x1A8 (0x006247CC) and tagFilterData 0x84 (0x006253BF) are allocated at those sizes; the library calls the +0x1E4
object `GUI::HeadPreset` (there is no PaperdollData in the library), a class of 0x60 bytes with the arrays names,
names2, weights, values, materials, textures at 0x00..0x50; the library also names a vector element
`GUI::GUIPaperdoll::SliderEntry` while its comment on s_defaultSliderEntry says the owner is GUICharGen: the header
nests it in GUICharGen (80 bytes, 0x00C36BB8 default) and the owner question stays with addr-lib-agent.
