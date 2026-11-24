# Cluster AU: the sound projects' maps, and GuiCommands (2026-11-24)

Off master 989989b5f. Measurement at the end.

## The sound project is the content bank

SoundProjectMap's values are `EclipsePrivate::CContentBank` objects. SoundProjectMap::LoadProject 0x005B9620 stores
what the renderer's slot 9 (CreateContentBank, CContentRenderer_FMOD 0x005BE4B0) returns, and calls its slots 1 (Load)
and 3 (Precache). There is no separate SoundProject class. `include/EclipsePrivate/CContentBank.h` now has the real
fields (0x50 bytes, vftable 0x00AFF1AC):

| Offset | Member | Evidence |
|---|---|---|
| +0x04 | `ECString name` | CContentBank_FMOD::Load 0x005C2050 appends ".fev" with ECString::operator+ and narrows with ECString::ToNarrow 0x004C3AE0 (now MATCH; the member-pointer workarounds are gone) |
| +0x20 | `int users` | 1 after the constructor 0x005BDFD0; LoadProject counts up, the destructor down |
| +0x24 | `Map<int, ECDynArray<int>*> soundSets` | AddSoundSetEntries 0x005B8970 inserts a new array (0x0040D610) with operator[] 0x005B8690; PickRandomSoundSetEntry 0x005B8890 reads it through ECDynArray<int>::At 0x005B74E0, whose default is ECDynArray<int>::s_default 0x00C2A8D4 |
| +0x38 | `Map<int, int> lastPlayed` | PickRandomSoundSetEntry's operator[] 0x00842F10 stores the pick; AddSoundSetEntries leaves it out of a refilled set |
| +0x4C | `FMOD::EventProject* handle` | CContentBank_FMOD |

The old `ContentBankMap<T>` was the engine Map (tree, key +0xC, default +0x10). Slot 5's parameters are ECString
(CContentBank_FMOD::GetGroupProperty 0x005C2290 narrows them with ToNarrow).

`SoundManager.h`: `projects` +0x94 is a `SoundProjectMap*`; `Get()` returns `SoundManager*`; GetProjectGroupProperty,
PickRandomSoundSetEntry and AddSoundSetEntries are declared with ECString names. `SoundProjectMap.h` is
`WStringMap<EclipsePrivate::CContentBank*>`; SoundProjectMap.cpp now uses the real bank, manager and renderer
(its private SoundProject/SoundFactory/SoundManager are gone; the iterator word view is master's).

## Erase: two functions, and the library has the wrong one

- 0x005B8130 (library: `WStringMap<?>::Erase`, INFERRED) erases through tree erase 0x00680220, which frees the node with
  no key destructor: the key is 4 bytes. PickRandomSoundSetEntry calls it on `CContentBank::soundSets` (a Map<int,?>)
  after `Map<int,?>::TryFind` 0x005B7A10. It is `Map<int,?>::Erase(Iterator&)`; declared in Map.h.
- 0x005B8160 (unnamed) has the same body over `std::map<std::wstring,?>::erase` 0x005B7C50: that one is the WStringMap's.
  ~SoundEventInstance 0x005BA350 calls it on SoundManager+0xB8 (maxPlaybackGroups) after WStringMap<?>::Find.

PickRandomSoundSetEntry on the real types is byte-identical and fails only on 0x005B8130's name until it is corrected.

## Not moved, with causes

- **GetProjectGroupProperty 0x005B80B0 and ~SoundEventInstance 0x005BA350**: the exe reads the found iterator's two
  words into callee-saved registers (`mov edi,[esp+8]; test edi,edi; ... mov esi,[esp+0xC]; cmp esi,[edi+4]`); on the
  real WStringMap the checked dereference reads them from the stack (score 79–88 in five forms: a copied iterator,
  const_iterator, `(*it)`, a reference, assignment). The same pattern as SoundProjectMap::LoadProject (master keeps
  volatile word views) and TextureManager::FindCachedTexture (N3). Left as master's files.
- **AddSoundSetEntries 0x005B8970**: on the real types (`scratch/au/add_realtypes.cpp`, ignored) 2 bytes off: the exe keeps
  the loop's entry in the set parameter's slot (+0x34), VC8 picks the project's (+0x30). Writing the entry into `set`
  itself makes the two lookups' iterators stop sharing a slot (frame +12). Seven forms tried; left as master's file
  (name-only).
- **The rest of the Audio name-only failures** (~40, std::wstring where the exe has ECString, the SoundEventInstance
  class's strings and vectors): the SoundEventInstance and CContent clusters; not started.

## SetCategory 0x005C3A80: MATCH

`g_audioCategoryTable` (0x00C3251C) is a `WStringMap<CategoryData*>` (default at +0x28 = 0x00C32544). New
`include/EclipsePrivate/CategoryData.h` (0x30 bytes, from AddCategory 0x005C4980's operator new and the field uses).
The found result is assigned, not initialised (the exe reads it out of the return slot into registers). The three other
files with private CategoryData copies (AddCategory, GetCategoryDebugText, CMusicThemeContent_FMOD) can follow.

## GuiCommands: all 7 MATCH (master: 4 name-only)

`include/GuiCommands.h` is real: two `Map<unsigned int, void*>` (+0, +0x14), Crc32 0x004CA960, the register functions
take `const ECString&`. GuiCommands.cpp's fake std::string/wstring/_Tree and Core::Map are gone. The registrations are
`RegisterFSCommand(L"name", handler)`: the literal converted at the call reproduces the exe (address recomputed, no
/GS buffer); a named string local adds a /GS cookie, an explicit temporary reuses the constructor's eax
(docs/compiler_tips.md). The hash reads the wide name's length after the narrow copy (an inline helper).

GuiCommands.h is also included by three ScaleformManager units (fork SM's): DispatchFSCommand and
DispatchExternalInterface still MATCH; ~ScaleformManager 0x00517ED0 fails on three library names, the same in master's
own tree today (library drift, not this change).

## For addr-lib (checked here)

1. 0x005B8130 is `Map<int,?>::Erase`, not WStringMap's (4-byte key: erase 0x00680220 has no key destructor; called on a
   Map<int,?> after Map<int,?>::TryFind 0x005B7A10).
2. 0x005B8160 (unnamed) is `WStringMap<?>::Erase`: the same body over std::map<std::wstring,?>::erase 0x005B7C50.
3. 0x005B74E0 `ECDynArray<?>::At` is `ECDynArray<int>::At` (its default is ECDynArray<int>::s_default 0x00C2A8D4).
