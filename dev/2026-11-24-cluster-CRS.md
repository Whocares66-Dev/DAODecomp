# Cluster CRS: CR2 + CS2 combined (2026-11-24)

Branch worktree-agent-adffa2f61ae5e500f: merges CR2 (003369a7e) and CS2 (1c566d728) onto master c1540d49c.

## Done
- The five files shared by both clusters compile and MATCH (CutscenePlayer::Update, ChunkManager::Unload/LoadWind/
  LoadTrees, CCArea::CCArea). IAreaLayout.h's strings are ECString (IAreaLayout.cpp all MATCH).
- FrameBufferEffects.h on the real types: <vector>, <map>, ECString.h, ECDynArray.h instead of its fake std::vector/
  _Tree/wstring and ECString/ECDynArray copies; FrameBufferEffect::name a real ECString (pad from +0x24);
  effects ECDynArray<FrameBufferEffect*>; Size() is effects.size(). Includers lost their std/ECBase/wstring renames and
  wstring macro injections. FrameBufferEffects.cpp, MaterialObjectManager.cpp, MergeLoadedFBEffects,
  ApplyFBEffectRequestToLoaded, ScreenFade_CreateEffects, FB_SETEFFECTENABLED/RESOURCE, ApplyAreaDataGrade now MATCH.
- ICameraInternal.h and SubmissionQueueProgram.h off their fake wstring/basic_string (strings are ECString).
- MaterialObjectManager.cpp keeps `#define wstring ECWString` around ECString.h: that is master's own form (the
  CR branch had removed it); it isolates MaterialObjectManager.h's private std::wstring, which still needs its own fix.

## Measurement (whole reach of every changed header plus changed files, 3,378 units, against master's own tree)
- MATCH 5,429 on master -> 5,493 here before the last two fixes; 76 better.
- Fixed after the run: Renderer::CreateFullScreenQuad 0x00457B40 and Renderer::Renderer 0x0045A7E0 (MATCH again).

## Still worse than master (not mergeable yet)
- IRoomLayout::~IRoomLayout 0x00A290E0 and 0x00A29400 (scores 337/411): FrameBufferEffects member destruction now
  inlines the real ECDynArray/vector cleanup; needs the out-of-line destructor form the exe calls.
- CSAreaList.cpp and SwitchToArrivalArea 0x006C5C50: CSAreaList.h still carries a fake std::wstring and
  vector<wstring> specialization; needs the CSAreaList.h cluster rewrite (11 includers).
- TexManager QueueLoad 0x0084ACC0: TextureLoadTaskPool.h with its three renaming files.
- LoadMesh 0x00579A70: PHYToBlueprintBuilder.h's own ECString copy.
- SoundSetData 0x006B9B30 (119): the exe passes two empty comparator/allocator temporaries at one address.

Scripts and measurements: scratch/crs/ (ignored).
