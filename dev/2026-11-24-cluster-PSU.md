# Cluster PSU: Physics::PhysicsScene's source file, first pass (2026-11-24)

## The unit's extent

tools/tu_map.py (build/tu/map.json) splits the scene's range into several proposed objects; read together with the
calls they are one object, 0x00820FC0..0x0082FF70 (the next object is Physics::MemoryStream at 0x0082FF70):

- 0x00820FC0..0x00821060: PhysicsEntityReport<T> getters (template COMDATs) and the scene's small accessor slots;
- 0x00821080..0x00821550: CreateActor, RaycastAnySegment/Ray, IPhysicsScene's destructor 0x00821410 and deleting
  destructor 0x00821420 (COMDATs emitted with this unit: it uses IPhysicsScene's vftable), AddImpulseToAllActors,
  GroupsMaskEquals;
- 0x00821A40 PhysicsActorPairFiltering::onActorPairs and a few unkeyed functions sit inside (another class's inline
  virtual, or a second small object; not settled);
- 0x00821AD0..0x0082FA20: the rest (223 functions in the map's largest object): the scene's members interleaved with
  STL/ECDynArray template COMDATs (ECDynArray<T>::ECDynArray(unsigned) 0x00827A70/0x00827AF0..., VariableSetPool<T>
  members, PhysicsEntityReport<T> members, DefaultSet's destructor 0x00827A30), UserDataEncoder's members,
  PhysicsObject's constructor 0x0082B8D0 (header-inline COMDAT candidates; PhysicsObject.cpp keeps them for now).
- 0x00819900 PhysicsScene::Lock sits far away (in PhysicsParticleActor's range): an inline member emitted with its
  first user there.

139 annotated functions in 137 per-function files; 133 MATCH on master, 6 name-only (master's full check).

## The header (Physics/PhysicsScene.h)

The container fields are declared with the real types, from the constructor's calls (0x0082DA80) and the destructor's
(0x0082D410); the offsets are checked at compile time (0x19C, +0xD4, +0x144, +0x188):

| +off | field | evidence |
|---|---|---|
| 0x30 | WStringMap<unsigned int> materialNames | 0x0082DADC call 0x004F6EB0 (WStringMap<unsigned int>::WStringMap) |
| 0x5C | ECHashMap<unsigned int, MaterialPrototype*> prototypesByIndex | 0x0082DAF5 call 0x0040ADE0; destructor frees list/buckets inline |
| 0x8C, 0x9C | ECDynArray<NxMaterial*> materials, <MaterialPrototype*> materialPrototypes | 0x0082DB0C/0x0082DB1D call 0x0040D610 (count constructor) |
| 0xB0 | PhysicsContactReport contactReport (new header) | 0x0082DB3F call 0x0083A110 |
| 0xC4 | PhysicsTriggerReport triggerReport (new header) | 0x0082DB51 call 0x00838DC0 |
| 0xD4 | DefaultSet<PhysicsActor*> dynamicActors | 0x0082DB70 call 0x00515030; destructor 0x0082D6E6 call 0x00827A30 |
| 0xE4..0x134 | six ECDynArray<T*>: loadedActors, loadedMeshes, variableSets, the three release queues | 0x0040D610 each |
| 0x144 | std::vector<bool> filterValues | inline constructor; destructor's operator delete 0x0082D67F |
| 0x158, 0x168 | ECDynArray<NxGroupsMask> filterMasks0/1 | 0x0082DBFF/0x0082DC10 call 0x00827A70 |
| 0x178 | ECDynArray<FilterOps> filterOps | 0x0082DC21 call 0x00827AF0 |
| 0x18C..0x198 | the two scratch buffers and their counts | destructor: delete[] (FilterOps via __ehvec_dtor: its destructor is user-declared and empty) |

New headers: Physics/Contact.h (the 0x20-byte contact record, from GetContacts and onContactNotify),
Physics/PhysicsContactReport.h (0x14: vftable, ECDynArray<Contact>; its constructor calls
ECDynArray<Physics::Contact>::ECDynArray(unsigned) 0x0046DB60), Physics/PhysicsTriggerReport.h (8 bytes),
Physics/PhysicsAllocator.h (Get() is inline: the scene constructor expands its static's guard and atexit; 0x008192E0
is the out-of-line copy). The PhysX includes in the report and allocator headers set windows.h's min/max aside with
push_macro/pop_macro (NxMath.h refuses them; Multithreading/Mutex.h brings windows.h).

IPhysicsScene's destructor is inline and empty in the header now (PhysicsScene's destructor stores IPhysicsScene's
vftable itself at its end); 0x00821410 and 0x00821420 are COMDATs set aside for the link, as IMemoryFootprint's
0x00815870 (IPhysicsScene.cpp keeps their annotations with no body).

PhysicsControllerBox.h and PhysicsControllerCapsule.h hold only a PhysicsScene pointer, so they forward-declare it now
(MovementPath.h's fake std::vector made the CCCreature units that include the capsule header unable to take <vector>);
the four units that call scene members include Physics/PhysicsScene.h themselves. PhysicsCloth.cpp's private
ECBase::ECDynArray stub is gone (it used the real s_default).

## The restored file (src/Physics/PhysicsScene.cpp)

19 functions in address order, on the real header: the accessor slots (vfunction28/29, SetMuteActorPoseErrors, Pause,
Resume, Get/SetPromoteStaticToKinematic, Enable/DisableSimulation, IsSimulationEnabled, IsStaticPhysicsLoaded),
FetchResults, RecordLoadedActor/TriangleMesh, ProcessQueuedObject/ClothReleases, the destructor, Step, the
constructor; plus the filter static s_actorPairFiltering. Their 19 per-function files are deleted.

- The constructor 0x0082DA80 and the destructor 0x0082D410 MATCH (name-only on master).
- FetchResults 0x00822E20 scores 241 (MATCH on master through a private DefaultSet/iterator view with volatile
  members): every instruction is the same except the dynamic-actor walk's checked dereference. The exe loads the
  iterator's container into ebp before the `_invalid_parameter_noinfo` check and reads the node after it; on the real
  std::set iterator VC8 either reloads both after the call (dereferencing the walk's own iterator, 383) or hoists the
  node load above it (a local copy of the iterator, 241). A DefaultSet accessor taking the iterator by value or a copy
  (tried in DefaultSet.h, reverted), the non-const iterator, and a noalias `_invalid_parameter_noinfo` did not give
  the exe's order. Open; the exe's form is likely an engine accessor on DefaultSet whose source is not known yet.
- The iterator pair's default constructor is called out of line (0x005389F0): declared as an explicit specialization,
  the pattern master uses for out-of-line STL members.
- The physics manager's lock (slots 2/3) is still declared in the file (moved from FetchResults' file): it has no
  header yet (ISceneInstance.h holds another view of it).

## Measured

48 units (every unit reaching the changed headers, plus every changed and deleted file), against an export of master
006ee1eb8 checked the same way (scratch/psu/measure.py, which resolves ../ includes):

| | MATCH |
|---|---|
| master | 183 of 188 |
| branch | 182 of 186 |

- better: the constructor 0x0082DA80 and the destructor 0x0082D410 (name-only -> MATCH);
- worse: FetchResults 0x00822E20 (MATCH -> 241, above); 0x00821410 / 0x00821420 are now COMDAT set-asides (no body);
- every unit compiles; no stand-ins added (the per-function files' private PhysicsScene/DefaultSet/pair/vector views
  are gone with them; PhysicsCloth.cpp's ECDynArray stub removed).

## Not done

The other ~118 functions of the unit still sit in their own files on private views (they do not include the real
header). Each moves into PhysicsScene.cpp as it is rewritten on the real fields; the containers are now declared, so
the remaining work is per function. CreateController 0x00821B40 includes the real header but still carries its own
controller-descriptor views.

## PSU2 (second pass)

**FetchResults 0x00822E20 matches.** The walk's iterator pair escaped through two calls whose bodies were hidden:
DefaultSet's Begin/Next (declared only) and the pair's default constructor (an explicit specialization declared
only). With their bodies visible (pattern RI) the pair's words are read when needed and kept in ebp/edi, as in the
exe:
- DefaultSet.h defines Begin 0x006AD480 and Next 0x006AD4D0 out of class (not inline, so still out-of-line calls);
  they return the current value, as the exe's do (eax = the default's address when the set is empty or done).
- PhysicsScene.cpp gives the explicit specialization of `pair<set<PhysicsActor*>::const_iterator,bool>::pair()` a
  body, `__declspec(noinline)` so it stays the out-of-line call 0x005389F0.
- The element is read as `PhysicsActor* const& actor = it.second ? *it.first : *defaultValue;`: the exe tests the
  flag once (mov al / test al, shared with the loop condition) and keeps the element's address (the dead
  `lea eax,[edi+0xC]`). A plain `*it.first` gives cmp byte / no lea (255); the by-value ternary 221.
- The two per-function files 0x006AD480 / 0x006AD4D0 still define Begin/Next on private views (they match); they
  become annotations on DefaultSet.h's bodies when DefaultSet's own unit is placed.

**Moved into PhysicsScene.cpp (5 more, all MATCH):** QueueClothRelease 0x00829D90, QueueControllerRelease 0x00829E10
(the controller release queue holds IPhysicsController*, which the capsule queues itself as), CreatePhysicsObject
0x0082C400, ReleaseStaticActors 0x008245E0 and ReleaseStaticSecondaryObjects 0x00824650 (ReleaseNxActor 0x00823D20
and ReleaseSdkResource 0x00823DA0 declared in the header). The restored file holds 24 functions, all MATCH.

**Measured** (53 units: every unit reaching a changed header, transitively, plus every changed or deleted file) against
an export of master 4ca0c9fea: 188 of 193 -> 188 of 191. Better: the constructor 0x0082DA80 and destructor 0x0082D410.
The only "worse" are 0x00821410 / 0x00821420, IPhysicsScene's destructors now COMDAT set-asides without a body (by
design, as IMemoryFootprint's). Every unit compiles; no stand-ins added.

**Still in their own files (101):** each sits on private views whose callees the library names in forms the real
headers do not yet declare (e.g. SetTriggerReport calls the folded Stub::SetDword_0x4 setter, AddDynamicActor
std::set<unsigned int>::Insert 0x00870780, the VariableSetPool<T> and PhysicsEntityReport<T> template members,
UserDataEncoder). They move per function as those headers are written; the survey is scratch/psu2/survey.py.
