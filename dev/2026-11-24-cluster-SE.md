# Cluster SE: the remaining Audio clusters (2026-11-24)

Off master 006ee1eb8, after AU (dev/2026-11-24-cluster-AU.md).

## Measurement

178 units: every unit reaching a changed header (include names resolved relative to the includer, `../` paths
normalised, then by base name; transitive through headers) plus every changed source. Each checked in this tree and in
an export of 006ee1eb8 checked the same way (scratch/se/, ignored).

| | MATCH | no-compile |
|---|---|---|
| master | 314 of 351 | 0 |
| branch | 336 of 351 | 0 |

22 better, none worse, nothing lost. Class definitions in src: 34 removed, none added; no `namespace std` or renaming
`#define` added.

The 15 still failing in the reach are master's: ~SoundEventInstance 0x005BA350 and
CMusicThemeContent_FMOD::UpdateVolumeAndPitch 0x005C3E60 (the register-held find result: fork RI), and 13 outside Audio
that fail the same way in master's own tree (Input, Graphics, Physics, Font names).

## What moved

- **The content classes' strings are ECString.** CContent.h (`eventPath` +0x1C) and CContent_FMOD.h
  (`reverbPresetName` +0x70, `unk8C` +0x8C, `soundDefName` +0xAC), and the string slots (LoadEvent, GetProperty,
  SetReverbPresetName, GetCategoryName, Set/GetSoundDefIndex, IsAmbientVO) take ECString: every assignment is
  ECString::operator= 0x004C2AB0. CContent_FMOD.cpp's private ECString, FmodStringConversion, WStringMap and FindResult
  are gone: 47/47 (master: 38 + 9 name-only). GetEventFromSystem and GetProperty narrow with ECString::ToNarrow;
  ApplyVolumeAndPitch looks the category up in the real `WStringMap<CategoryData*>` and reads it through
  GetFoundValue 0x005B78D0 (now declared in WStringMap.h: `T& GetFoundValue(const FindResult&)`, ret 4, node +0x28 or
  the default). A string literal or `char*` assigned to an ECString member is converted at the assignment
  (`*(ECString*)out = name;`), not through a named local: a named ECString local adds a /GS cookie the exe does not
  have (GetGroupName 0x005BF890, LoadEvent 0x005C3390).
- **The music theme.** CMusicThemeContent.h/_FMOD.h on the real ECString (the constructor 0x005C4680 builds all eight
  strings with 0x004C0D90; the array at +0x14C is an ECDynArray<void*>, 0x00519A40). The header's private ECString
  (deriving from std::wstring) and the source's out-of-line std::wstring instantiations are gone. `substr` was
  ECString::CheckedSubstring 0x004C3250 (SetTheme). 23 of 24 match (master 18 + 6 name-only); UpdateVolumeAndPitch
  keeps master's form (the register-held find result).
- **New MusicThemeWrapper.h**: the 12 forwarders (0x005B6CF0..0x005B6E10) share one class instead of 12 private copies;
  all match.
- **New MusicController.h** (0x98 bytes, constructor 0x005B6BE0; fields from structs.csv, names ECString):
  SetTheme 0x005BB510 and UpdateDucks 0x005BCCD0 rewritten on it, both MATCH (master name-only).
- **SoundEventInstance.h**: members typed from the constructor 0x005BA240 (rows below); GetProperty, GetEventPath,
  SetReverbPresetName, GetCategoryName and Stop declared; the first four rewritten on it (GetEventPath and
  SetReverbPresetName were name-only).
- **SoundManager.h**: tableProjects, maxPlaybackGroups, emitters, categoryDuckingEvents and music typed from
  structs.csv; `CategoryDuckingEvent {instance, count}` (LoadCategoryDuckingEvents builds it, Stop counts down +4);
  StopByPath/PlayOneShot take ECString paths. StopByPath 0x005BA100 matches on the real liveInstances array with
  `size()` (master: name-only; the old `#pragma inline_depth(0)` made size() a call).
- **SoundEventInstance::Stop 0x005B9330 and Start 0x005BAC80** keep their forms (the find result copied field by field:
  the RI pattern) with the library's `Find` name; Start is on the real ECString and needs `#pragma strict_gs_check(on)`:
  with the real ECString (its buffer inherited from basic_string) VC8 does not treat the category name as a /GS buffer,
  and the frame order comes out reversed; strict checking restores the exe's order. Both MATCH (master name-only).
- ~SoundEventInstance 0x005BA350 and Stop include VC8StringOperations.h themselves (CContent.h no longer does).

## Not moved, with causes

- **UnregisterInstance 0x005B7AC0, SetCategoryPaused, UpdatePlaybackLimits, PlayWeaponHitSound,
  LoadCategoryDuckingEvents** (name-only on master: their private std::vector's `s_default` and wstring names): each
  file's private vector/wstring carries volatile reads and barriers that reproduce the exe's spills. On the real
  ECDynArray, UnregisterInstance scores 76 (the second range check is folded away); reverted. These need the
  SoundManager cluster's own pass (59 Audio files still define a private SoundManager).
- **ParseEventParameters 0x005B9750 and the constructor 0x005BA240**: a fake std::wstring/vector with their own
  constructors; a full rewrite on SoundEventInstance.h, not attempted.
- **AddCategory 0x005C4980**: on the real CategoryData/WStringMap it scores 407 (frame and register choice); reverted.
  Its insert call 0x00A5FEE0 is WStringMap<?>::Insert (below).
- **GetCategoryDebugText, GetReverbPresetNames, CCTriggerAudioReverb::OnExit, CCSoundObject::LoadFromSaveStruct,
  SoundOcclusionCache's constructor**: not started.

## structs.csv rows (each with the instruction that reaches the field)

SoundEventInstance (0xC8), constructor 0x005BA240:
- +0x38 ECBase::ECString projectName: 0x005BA270 lea ecx,[esi+0x38]; 0x005BA279 call 0x004C0D90
- +0x54 ECBase::ECString reverbPreset: 0x005BA280 lea ecx,[esi+0x54]; 0x005BA287 call 0x004C0D90
- +0x78 ECBase::ECDynArray<SoundDuck*> ducks: 0x005BA28D lea ecx,[esi+0x78]; 0x005BA298 call 0x005D27A0
- +0x88 ECBase::ECDynArray<ECBase::ECString> pauseCategories: 0x005BA29E lea ecx,[esi+0x88]; 0x005BA2A9 call 0x0040D670
- +0x98 ECBase::ECString musicTrack: 0x005BA2AE lea edi,[esi+0x98]; 0x005BA2BB call 0x004C0D90

EclipsePrivate::CContent / CContent_FMOD:
- CContent +0x1C ECBase::ECString eventPath: 0x005BDE25 add ecx,0x1c; 0x005BDE28 call 0x004C2AB0 (CContent::LoadEvent)
- CContent_FMOD +0x70 ECBase::ECString reverbPresetName: 0x005BEFE0 add ecx,0x70; jmp 0x004C2AB0 (SetReverbPresetName)
- CContent_FMOD +0x8C ECBase::ECString categoryName: 0x005BF0F0 add ecx,0x8c, then 0x005BF0FB call 0x004C2AB0 with it as
  the source (GetCategoryName)
- CContent_FMOD +0xAC ECBase::ECString soundDefName: 0x005BEFAF add ecx,0xac; 0x005BEFB5 call 0x004C2AB0 (SetSoundDefIndex)

EclipsePrivate::CMusicThemeContent_FMOD, constructor 0x005C4680: ECBase::ECString at +0x04, +0x4C, +0x68, +0x84,
+0xA0, +0xBC, +0xD8, +0xF4 (0x005C46AB lea ecx,[esi+4] / 0x005C46B8 call 0x004C0D90, and the same pair for each:
0x005C46BD/0x005C46C5, 0x005C46CA/0x005C46D2, 0x005C46D7/0x005C46E2, 0x005C46E7/0x005C46F2, 0x005C46F7/0x005C4702,
0x005C4707/0x005C4712, 0x005C4717/0x005C4722); +0x14C ECBase::ECDynArray<?>: 0x005C4728 lea ecx,[esi+0x14c];
0x005C4733 call 0x00519A40.

MusicController: the library's rows give std::wstring for +0x00, +0x1C, +0x38, +0x5C; the exe assigns +0x1C and +0x38
with ECString::operator= 0x004C2AB0 (0x005BB5D2 and 0x005BB5E9 in SetTheme).

## For addr-lib (checked in the exe)

1. 0x00A5FEE0, named std::map<std::wstring,?>::insert, has WStringMap<unsigned char>::Insert 0x0088F5A0's body opcode
   for opcode (ret 8, the bool from the result's +8): WStringMap<?>::Insert. CContentRenderer_FMOD::AddCategory
   0x005C4980 calls it on a category's children map (0x005C4AE2).
2. The string members above are ECString, not std::wstring (the rows for SoundEventInstance, CContent_FMOD,
   CMusicThemeContent_FMOD and MusicController).
