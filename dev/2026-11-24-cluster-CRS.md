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

## CRS2 pass (2026-11-24)

Branch worktree-agent-a0cbe5099efb3917e: the combined branch (126a3f14e) merged onto master b1082bf7f, then:
- IRoomLayout's constructor 0x00A29400 and destructor 0x00A290E0 MATCH: the four arrays are ECDynArray (+0xB0/+0xD0
  ECDynArray<int>, +0xC0/+0x2A8 ECDynArray<unsigned int>), built by the count constructors 0x00519A40/0x0040D610 and
  cleaned up through the folded _Tidy 0x0046C760 (structs.csv types them so).
- SwitchToArrivalArea 0x006C5C50 MATCH (name-only on master): waypoint test is empty(), CCArea's tag an ECString.
- CSAreaList.cpp: master's form (7/14, as on master). CSAreaList.h keeps its fake wstring and vector specializations;
  its 11-includer rewrite is its own cluster.
- QueueLoad 0x0084ACC0 MATCH (12 on master): the queued name is an ECString assigned from the engine String; master's
  ECBase renames around TextureLoadTaskPool.h and SynchSafePointerListBase.h stay (those headers' own ECDynArray/vector
  copies are a class-phase job).
- PHYToBlueprintBuilder.h on the real ECString and ECDynArray (its 3 includers): PHYToBlueprintBuilder.cpp 66 -> 67/70;
  ECString::operator!=(const wchar_t*) const at 0x004C0E80 added; LoadMesh 0x00579A70 12 -> 8, 0 bytes differ (only
  s_mshExtension 0x00C31DC4's name: the library calls it a LoadMesh local static, but LoadMesh has no guard, so it is
  initialised elsewhere; for addr-lib).
- Not done: SoundSetData 0x006B9B30 (match on master, 119 here): the exe passes the two empty comparator/allocator
  temporaries of hash_map's default constructor at one address; hash_map(), hash_map(key_compare()) and
  hash_map(key_compare(), allocator_type()) all give two slots. Master's private std types can't come back (they
  collide with the real <xmemory>). MaterialObjectManager.h (fake wstring, fake _Tree, private SynchSafePointer and
  RefHandle copies, 19 includers): class-phase work, not started; MaterialObjectManager.cpp keeps master's rename.

Measured: every unit reaching a header changed vs master (28 headers) plus every changed src file, 3,238 units,
5,595 functions, on this branch and on master's exported tree: MATCH 5,302 (master) -> 5,380 (branch), 79 functions
better, 1 worse (SoundSetData). FrameBufferFilter.cpp and the MapLocation constructor 0x007F7AE0 don't compile on
master either. Stand-in lines vs master: 129 removed, 4 added (the PhysicsObject.h ECBase/Core renames in
Object::~Object and ObjectNodeCloth, moved there from ObjectNode.h by CS2; net fewer).
