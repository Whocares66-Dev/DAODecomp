# 2026-11-24: cluster CS (SceneContainers.h, ISceneInstance.h, SpeedTreeWorld.h): work in progress, not mergeable

Branch `worktree-agent-a0b071ca8c35ffdc1`, off master 5aa97428b. The headers are switched; 21 units don't compile on
them yet. **Do not merge this branch as it stands**: it's committed so that the work and the findings aren't lost.

## Reach

92 src units reach the six cluster headers (scratch/cs/survey.py): 223 functions, 197 MATCH on master 5aa97428b
(fresh check, scratch/cs/base.jsonl; the 952b2da8f check had 199, two lost since to upstream renames). All 26
non-matching functions there are name-only (0 bytes differ): `std::wstring` members where the exe has ECString's,
private `vector<>` names where it has `ECBase::ECDynArray<T>`, `GetVectorRange` for `ECDynArray<?>::GetRange`.

The five units that also reach Resources.h / VC8StringFwd.h (cluster CR): `CutscenePlayer_Update` 0x007E3D30,
`ChunkManager::Unload` 0x005C8670, `LoadWind` 0x005C8830, `LoadTrees` 0x005C89B0, `CCArea::CCArea` 0x00688CB0. All
five break when SceneContainers.h becomes the real containers, so CS and CR can't move independently: whichever goes
second has to carry them (or they move together).

## What the headers are now (this branch)

- `Graphics/SceneContainers.h`: no longer a fake `namespace std` (wstring, allocator, vector, checked iterators, list,
  sort). It includes the real `<vector>`, `<list>`, `<algorithm>` and `ECBase/ECString.h`, `ECDynArray.h`, `ECList.h`.
- `Graphics/ISceneInstance.h`: its private `ECBase::ECDynArray`, `ECBase::ECList` and `Multithreading::SynchSafePointer`
  copies are gone (real headers). The scene's arrays are `ECBase::ECDynArray<...>` as the library's structs.csv types
  them (`fogParameters`/`skyParameters`/`cloudParameters` are `ECDynArray<Math::Float4>`, per the ISceneInstance
  constructor's name failure); `objects` is `Core::ListQueue<GraphicsStructures::Object*>`; the string parameters
  (`AnimationManager::GetTree`, `IAnimatable::vf20/vf48`) take `const ECBase::ECString&`.
  Still private copies (class phase): `Vec4`, a global `Quaternion`, `Core::Vector`, `Animation::AnimationManager`,
  `IAnimatable`, `Graphics::IAnimatable/IBaseObject/IRenderable`, `GraphicsStructures::Object`, `Physics::PhysicsScene/
  PhysicsWorld/PhysicsManager`, `Renderer::EclipseUmbraScene/ICameraInternal`, `Graphics::ICamera`, `IRoomLayout`.
- `GraphicsStructures/SpeedTreeWorld.h`: `windProxies` is `ECBase::ECDynArray<WindProxy*>` (structs.csv:
  0x005364D0 lea ecx,[esi+0xC]; DeleteAll at 0x0053653E).
- New `include/Core/ListQueue.h`: `Core::ListQueue<T> : ECBase::ECList<T>`, 0x10 bytes, constructor 0x004C5C60 stores the
  fallback at +0xC (0x004C5C6F), PopFront 0x005671E0, PopBack 0x004729A0 (the library's own names and structs.csv rows
  for CCArea +0x12C, CProjectileManager +0x1C, ClientAIMaster +0x0/+0x48).
- `ECBase/ECList.h`: `GetFirst` 0x004DF670 (folded, the library's `Stub::ListFrontOrDefault`), `GetNext_0xC`
  0x0071C190, `Contains` 0x00538ED0 (all three named so upstream).
- `ECBase/ECDynArray.h`: inline `Begin()` (`!empty() ? &front() : 0`, the private copy's helper the scene code uses)
  and `DeleteAllVirtual(unsigned char)` (upstream e.g. `ECDynArray<CreatureProperty*>::DeleteAllVirtual` 0x00796940).
  Both are additions; neither header's whole reach has been measured with them.

## Units, on this branch (scratch/cs/r6.jsonl against scratch/cs/base.jsonl)

92 units, 125 MATCH among the 71 that compile; 21 don't compile.

Fixed on the real types:
- MATCH, were name-only: `ChunkManager::LoadLayoutChunk` 0x005C82C0, `ChunkManager::LoadSkydome` 0x005C88E0 (the name
  reaches `GraphicsStructuresManager::Create` as a `const ECString&` temporary; a named local adds a /GS cookie),
  `CCArea::LoadStaticPhysicsFile` 0x0067B210, `PortraitRenderer::Release` 0x007F3950 (`vf21(const ECString&)` with the
  literal).
- MATCH as before: `IGraphicsInternal::DestroyRegisteredObjects` 0x00528B00 (its begin/end helpers on the vector's
  public `size()`/`begin()`/`end()`), and the mechanical rewrites below in units that already compiled.

Worse (compile, but differ):
- `IGraphicsInternal::EndFrame` 0x00528BB0, score 113: identical except a 4-byte larger frame and one load order in the
  render-operation loop. Not the array: putting back a `RenderOperationRange` wrapper with the same out-of-line call
  gives the same 113. Unexplained; suspect the ECString/ShaderParameter by-value temporary or the scene header.
- `EC::Cutscene::Actor::Actor` 0x007E04E0, score 285.

Don't compile yet (each needs its own rewrite onto the real containers; the first error in scratch/cs/r5.jsonl):
- raw vector fields (`first`/`last`/`_Myfirst`: protected in VC8's vector): `GameModeCutscene::Update` 0x00692C60,
  `ECResMan::ReloadModelInstances` 0x00602B70, `CCArea::RaycastAllSegmentWalk` 0x006851D0, `ISceneInstance.cpp`.
  These reproduce exact loads through the fields (`_ReadWriteBarrier`, `size` as `first ? last-first : 0`), so the public
  API must be checked function by function.
- private vector specializations/constructors defined in the unit: `CCCreature::UpdateControllerExtents` 0x006B11D0,
  `ControllerOverlaps` 0x006B1600, `LightManagerDefault.cpp` (an explicit specialization of the old fake vector),
  `CExteriorChunk::Unload` 0x005CE4C0 (explicit `ECDynArray<unsigned int>` specialization after instantiation).
- private ECString/wstring copies or internals: `ChunkManager::Unload`, `LoadWind` (own `std::wstring` and `ECString`
  classes), `GameModeCutscene::Enter` 0x00692980 (reads `cap`/`len`/`pad0` of its string copy), `PortraitRenderer::Setup`
  0x007F3E20, `GraphicsStructures::Object::Object` 0x0054F230 (also its own `Core::Vector`), `CutscenePlayer::Update`.
- own std / CRT internals: `ChunkManager::LoadTrees` 0x005C89B0 (`TreeLegacyStd`), `CCArea::CCArea` 0x00688CB0 (830-line
  file with its own std), `EC::Cutscene::Actor::Bind` 0x007E36B0 (`ComponentAt(std::vector&)` template, `Core::Vector`
  templates over private types), `ObjectNodeCloth::UpdateWorldTransform` 0x005637B0 (`SceneDynArray` rename).
- others: `CCCreature::SetLocation` 0x006B6BC0 (address of an rvalue from the real `operator[]`),
  `GUIPaperdoll::UpdateCharGenScreenshot` 0x007C0190 (the real SynchSafePointer has no default constructor and a
  declared `operator=`), `SpeedTreeWorld.cpp` (`At()` on a `WindProxy*` array; `DeleteAll` through a cast).

## Mechanical steps that worked (scratch/cs/)

- `unwrap.py`: drops `#define std X` / `#define ECBase X` / `#define Core X` / `#define Multithreading X` pairs that
  wrapped only cluster headers (they existed to dodge the fake std) and points `X::` back at the real name. 15 units.
- `rewrite.py`: `X->At(i)` to `(*X)[i]` and `X.At(i)` to `X[i]` (the private `At` returned `T&` like the real
  `operator[]`, whose codegen is the same: in-range checked element, else `s_default`; the real `At` returns `void*`);
  with `--fields`, `.first/.last/.capacity` to `_Myfirst/_Mylast/_Myend` (which then fail as protected: those units need
  the public API).
- `tostr.py`: `std::wstring` to `ECBase::ECString`, dropping `#define wstring` pairs and private `class wstring` blocks.
- `check.py`: parallel daocheck of a unit list with a before/after comparison; `survey.py`, `names.py`, `perfile.py`,
  `errs.py`, `usage.py`, `members.py`: the survey and triage.

## For the next attempt

The switch is all-or-nothing: the fake `std` in SceneContainers.h is the foundation 92 units compile on, and 21 of them
reach into its internals. A successor (or CS+CR together) should take the 21 units one by one on this branch,
starting with the raw-field ones (the most common pattern), and settle EndFrame's frame before gating.

## Update (second pass, head after dc6fc93b1)

Fixed since the first checkpoint, all MATCH: `ISceneInstance.cpp` 44/44 (master 41), `SpeedTreeWorld.cpp` 8/8,
`LightManagerDefault.cpp` 18/19 (master 16; GetSun is master's name-only), `GameModeCutscene::Update`,
`ECResMan::ReloadModelInstances`, `CCCreature::UpdateControllerExtents`, `ControllerOverlaps`, `SetLocation`.
What it took:
- `ECDynArray.h` makes the vector's `_Myfirst/_Mylast/_Myend` public (`using` declarations): engine code reads them
  directly (Update 0x00692C60 copies `_Myfirst` before adding the index, which no vector member does).
- `Core::ListQueue`'s destructor is out of line and `throw()` (the scene destructor calls 0x005744E0 with no EH state).
- Out-of-line explicit specializations where the exe calls the member: `vector<Math::Float4>::resize(n)` 0x0046C420,
  `list<Object*>::push_back` 0x0054B3E0 and `clear`, `vector<void*>::push_back` and `_Tidy() throw()`,
  `vector<WindProxy*>::push_back`.
- `SubmitOverlayRenderables` sorts on the iterators' raw pointers (`begin()._Myptr`): VC8's sort doesn't unwrap the
  checked iterators, the exe passes pointers.
- `SpeedTreeWorld::CreateWindProxy` builds the proxy by an explicit constructor call (`&p->WindProxy::WindProxy(...)`):
  the real `<new>`'s placement delete would add an EH frame the exe doesn't have.

Whole reach of every changed header (487 units; ECDynArray.h, ECList.h, Core/ListQueue.h and the cluster headers),
scratch/cs/all1.jsonl: 864 MATCH against 840 in the baseline (check-952b2da8f for units outside the 92, scratch/cs/
base.jsonl for the 92), 50 better. The "worse" rows outside the units below are a stale baseline: their only problems
are upstream renames made since 952b2da8f (count constructors and WStringMap names; Template.cpp's 0x004860C0 is
W1's set-aside), the same on master.

Still to do (not compiling): `Actor::Bind` 0x007E36B0, `GameModeCutscene::Enter` 0x00692980, `GUIPaperdoll::
UpdateCharGenScreenshot` 0x007C0190, `PortraitRenderer::Setup` 0x007F3E20, `Object::Object` 0x0054F230,
`ObjectNodeCloth::UpdateWorldTransform` 0x005637B0, `CExteriorChunk::Unload` 0x005CE4C0, `CCArea::
RaycastAllSegmentWalk` 0x006851D0, `ChunkTile.cpp`; worse: `EndFrame` 0x00528BB0 (4 -> 113, frame +4) and `Actor::Actor`
0x007E04E0; and the five CR-shared units, to be done on top of CR's merge.

## Update (third pass)

- `ECDynArray.h` no longer makes the vector's words public: inline `RawFirst()`/`RawLast()` read them (a derived class
  can), which is how engine code reads them. Same code: over the 487-unit reach 876 MATCH (864 with the `using`
  declarations), none worse.
- `GraphicsStructures/SceneCamera.h`: its private `std::wstring` is gone (ECString); its six units (SceneCamera.cpp,
  OrthogonalCamera.cpp, CreateSceneCamera, CreateScene, GUIPaperdoll::Setup, PortraitRenderer::Setup) are on ECString:
  31 of 32 functions MATCH; PortraitRenderer::Setup doesn't compile yet. Still private there: a `Math::Vector3` (the
  real one is global), `ICamera` and an `ISceneInstance` behind `DAO_USE_FULL_SCENE_INSTANCE`.
- PortraitRenderer::Setup needs two ECString.h members, read in the exe, not added (ECString.h's declaration count is
  sensitive; BuildPrimitiveBlueprint): `ECString operator+(unsigned long) const` 0x004C3580 (ECString(n, 0) through
  0x004C2840, then operator+(const ECString&) 0x004C3360; ret 8; unnamed upstream, ID 4564) and the free
  `ECString operator+(const wchar_t*, const ECString&)` 0x004C35F0 (upstream ECBase::operator+). With both, Setup
  compiles but differs (score 739): its frame needs work of its own.

Whole reach of every changed header (491 units, scratch/cs/all3.jsonl): 907 MATCH (baseline 840), 51 better. Worse:
the 13 units that don't compile (8 of mine below, the CR five), EndFrame (4 -> 113) and Actor::Actor (285); the other
rows are the stale-baseline renames noted above.

## Fourth pass (CS2, 2026-11-24): every non-shared unit compiles; EndFrame and Actor::~Actor MATCH

Branch worktree-agent-a0847fe7d83c63120, from CS's 35ed74688 merged onto master (now with cluster CG).

The 8 units that did not compile, all MATCH now (master's result in brackets):
- CCArea::RaycastAllSegmentWalk 0x006851D0 [name-only 4]: the hit array is ECDynArray<CollisionOutputParameter>
  (count constructor 0x005D1DA0); the inline first-hit read keeps its global default; vector::operator[] declared
  out of line (0x005CFC70). The count is read as `first ? last - first : 0`, which VC8's own size()
  (`_Myfirst == 0 ? 0 : ...`) does not reproduce (registers swap): a new inline ECDynArray::Count() (INFERRED name;
  the out-of-line copies with that body are GetCount, e.g. 0x00474F20).
- EC::CExteriorChunk::Unload 0x005CE4C0 [name-only 20]: chunks is ECDynArray<ChunkTile*>; its private vector class
  specialization, the ECDynArray<unsigned int> class specialization and the raw-storage RimName are gone (the name is
  `names[k] + L".rim"`, ECString's member operator+).
- GameModeCutscene::Enter 0x00692980: master's helper form; the std rename around ISceneInstance.h dropped.
- GraphicsStructures::Object::~Object 0x0054F230 [MATCH]: vector<void*>::_Tidy declared out of line (0x0046C760);
  RemoteMaterial's implicit destructor destroys decalName (the explicit ~wstring call is gone); the ECBase/Core
  renames moved from ObjectNode.h (which no longer needs them) to Physics/PhysicsObject.h (its private ECString and
  Core::Vector copies: its own cluster).
- ObjectNodeCloth::UpdateWorldTransform 0x005637B0 [MATCH]: the same rename move; 4 renames removed, 2 added.
- GUIPaperdoll::UpdateCharGenScreenshot 0x007C0190 [name-only 8]: the real SynchSafePointer (its private
  ResourceHandle-based copy is gone) and WideStringStream (its private ScreenshotStream is gone).
- EC::Cutscene::Actor::Bind 0x007E36B0 [name-only 4]: the model components are ECDynArray<ILight*> (its fake
  std::vector<ILight*> specialization is gone); actions[i] through ECDynArray's operator[]. AnimWeightRequests.h and
  ClipRecord.h still have their own one-parameter vector: master's renames around them stay.
- PortraitRenderer::Setup 0x007F3E20 [name-only 24]: ECString::operator+(unsigned long) const 0x004C3580 and the free
  ECBase::operator+(const wchar_t*, const ECString&) 0x004C35F0 in ECString.h; the camera name passed as a const
  ECString& temporary (the CameraName helper GUIPaperdoll::Setup already uses).

EndFrame 0x00528BB0 (4 -> 113 on the CS branch): ECDynArray::GetRange (0x005D2480) was declared but not defined. With
its body in the caller's unit, VC8 lays out EndFrame's loop and frame as the exe does (the same-unit effect): the
body is now defined in ECDynArray.h, as the original's template header would have had it. MATCH.
Actor::~Actor 0x007E04E0 (285): its two pointer lists' cleanup is out of line (vector<void*>::_Tidy). MATCH.

ECString.h: operator+(unsigned long) const (0x004C3580: ECString(n, 0) through 0x004C2840, then operator+(const
ECString&) 0x004C3360; ret 8) and the free ECBase::operator+(const wchar_t*, const ECString&) moved from Command.cpp.
Its whole reach (2,817 units): 4,579 -> 4,585 MATCH, none worse; BuildPrimitiveBlueprint 0x00557590 still MATCH.

Whole reach of every changed header (3,050 units: Core/ListQueue.h, ECDynArray.h, ECList.h, ECString.h,
ISceneInstance.h, SceneContainers.h, SceneCamera.h, SpeedTreeWorld.h) against master 48ba7a79e's own results (its
tree exported and checked the same way): see the final numbers below. The worse rows are the five units shared with
cluster CR (CutscenePlayer::Update, ChunkManager::Unload, LoadWind, LoadTrees, CCArea::CCArea: they break once
SceneContainers.h is real, and are done in the combined CR+CS pass) and CCModule::CCModule (24 -> 28, name-only,
0 bytes differ), which master's own tree also gives today: the library renamed 0x00601BA0 to
ECDynArray<Gff4::StructReader> during the run, so it is not this branch's.

Final numbers (scratch/cs2/final2-now.jsonl against final-master.jsonl): 3,050 units, 5,184 functions; MATCH
4,962 (master) -> 4,977 (this branch), 19 functions better. Worse: the five CR-shared units (no longer compile) and
two name-only drifts that master's own tree gives too since the library renamed their callees during the run
(CCModule::CCModule 24 -> 28: 0x00601BA0; ECFileAccess::Aliases::Add 0x004CA620: 0x004C1240 is now
ECString::operator>). No stand-ins added; renaming #defines branch-wide go down (ObjectNodeCloth: 4 removed, 2 added;
Object::~Object: 2 moved; EndFrame, Enter, Bind, UpdateCharGenScreenshot drop theirs around ISceneInstance.h).
