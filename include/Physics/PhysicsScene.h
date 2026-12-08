#pragma once
// Physics::PhysicsScene, from its vftable 0x00B272D4 (39 slots; RTTI:
// PhysicsScene : IPhysicsScene, single inheritance) and its constructor
// 0x0082DA80 (0x19C bytes). Slots 0-37 override IPhysicsScene's (see
// Physics/IPhysicsScene.h for each slot's evidence); slot 38 is Step 0x0082D7F0
// (Simulate, then a tail jump to FetchResults). Fields: the mutex at +4
// (Multithreading::Mutex, 0x20 bytes: the scope locks of CreateController and
// Lock), the PhysX scene +0x24, its controller manager +0x28, the owning world
// +0x2C; the flags are read by the small accessor slots. The containers between
// +0x30 and +0x188, in the constructor's order (cluster PSU, 2026-11-24): the
// material names (WStringMap<unsigned int>, constructor with the default 0),
// the prototypes by material index (ECHashMap), the material and prototype
// lists, the contact and trigger reports, the dynamic-actor set
// (DefaultSet<PhysicsActor*>; its destructor 0x00827A30 is one folded body with
// DefaultSet<GuiMovie*>'s), the loaded-actor/mesh lists and the release queues
// (ECDynArray's count constructor with 0: 0x00827AF0 and the other
// ECDynArray<T>::ECDynArray(unsigned) copies in this unit), the filter stacks
// (a std::vector<bool>, two ECDynArray<NxGroupsMask> (0x00827A70),
// ECDynArray<FilterOps>) and the two scratch buffers the destructor frees with
// delete[] (+0x190, +0x198: the static physics' actor and shape user records).
#include "Physics/IPhysicsScene.h"
#include "Multithreading/Mutex.h"
#include "Physics/PhysicsContactReport.h"
#include "Physics/PhysicsTriggerReport.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "WStringMap.h"
#include "DefaultSet.h"
#include "Physics/VariableSetPool.h"
#include "Physics/ActorUserRecord.h"
#include "Physics/ShapeUserRecord.h"
#include <vector>
namespace Math { class CollisionOutputParameter; }
class NxScene;
class NxCloth;
class NxControllerManager;
class NxActor;
class NxTriangleMesh;
class NxMaterial;
template <class T> class NxUserEntityReport;
class NxMat34;
class NxQuat;
class NxVec3;
namespace Physics
{
class PhysicsActor;
class IPhysicsTriggerReport;
class IPhysicsActor;
class PhysicsCloth;
struct SCtrlDesc;
class IPhysicsController;
class PhysicsWorld;
class PhysicsActorPairFiltering;
class MaterialPrototype;
class IPhysicsVariableSet;
class RigidBodyPrototype;
template <class T> class PhysicsNxActorVariableSet;
template <class T> class PhysicsNxClothVariableSet;
class PhysicsNxActorVariableSet_Unknown16;
// one entry of the filter-ops stack: PushFilterOps 0x0082A150 pushes its three
// NxFilterOp arguments.
struct FilterOps
{
    int op0, op1, op2;
    FilterOps() : op0(0), op1(0), op2(0)
    {
    }
};
class PhysicsScene : public IPhysicsScene
{
  public:
    virtual ~PhysicsScene(); // slot 0, 0x0082D410 (deleting 0x0082DE90)
    virtual PhysicsObject *CreatePhysicsObject(const float *position,
                                               ISimulatable *owner); // slot 1, 0x0082C400
    virtual PhysicsTrigger *CreateTrigger(RigidBodyPrototype *prototype, int b);           // slot 2, 0x00821AD0
    virtual IPhysicsController *CreateController(SCtrlDesc *desc); // slot 3, 0x00821B40
    virtual bool RaycastClosestSegment(RaycastResult *out, const float *origin, const float *end, unsigned filter,
                                       bool flag); // slot 4, 0x0082DEB0
    virtual bool RaycastClosestSegmentMasked(Math::CollisionOutputParameter *out, const float *start, const float *end, unsigned mask,
                                             unsigned filter,
                                             bool masked); // slot 5, 0x0082E1C0
    virtual void RaycastAllSegment(std::vector<Math::CollisionOutputParameter> *hits, const float *origin, const float *end, unsigned mask, int p5,
                                   bool p6); // slot 6, 0x0082E420
    virtual bool RaycastClosestRay(RaycastResult *out, const float *origin, const float *dir, unsigned hitMask,
                                   unsigned flag); // slot 7, 0x0082E620
    virtual void RaycastAllRay(std::vector<Math::CollisionOutputParameter> *hits, const float *origin, const float *dir, unsigned mask,
                               int p5); // slot 8, 0x0082E830
    virtual bool RaycastAnySegment(const float *origin, const float *end, unsigned int hitMask,
                                   bool flag); // slot 9, 0x00821120
    virtual bool RaycastAnyRay(const float *origin, const float *dir, unsigned int hitMask,
                               bool flag); // slot 10, 0x008212F0
    virtual bool RaycastActor(RaycastResult *out, PhysicsActor *object, const float *origin, const float *dir,
                              unsigned mask); // slot 11, 0x00822210
    virtual bool OverlapSphere(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const float *center, float radius, unsigned mask,
                               std::vector<unsigned int> *filter); // slot 12, 0x0082E980
    virtual bool OverlapCapsule(const float *p0, const float *p1, float radius, unsigned mask, ECBase::ECDynArray<Math::CollisionOutputParameter> *hits,
                                std::vector<unsigned int> *filter); // slot 13, 0x0082EC20
    virtual bool OverlapBox(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const float *p0, const float *p1, float height, float width, unsigned mask,
                            std::vector<unsigned int> *filter); // slot 14, 0x0082F0D0, not yet matched
    virtual bool SweepCapsule(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const float *start, const float *end, float radius, unsigned mask,
                              std::vector<unsigned int> *filter); // slot 15, 0x0082F600
    virtual bool SweepBox(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const float *start, const float *end, float height, float width, unsigned mask,
                          std::vector<unsigned int> *filter);                           // slot 16, 0x0082FA20, not yet matched
    virtual unsigned CreateMaterial(MaterialPrototype *prototype); // slot 17, 0x0082D0B0
    virtual void ReleaseMaterial(ECBase::ECString *name);                      // slot 18, 0x0082D800
    virtual void ReleaseMaterialAndPrototype(ECBase::ECString *name);          // slot 19, 0x00829B30
    virtual void ReleaseAllMaterials();                            // slot 20, 0x0082D270
    virtual void EnableSimulation();                               // slot 21, 0x0082D7B0
    virtual void DisableSimulation();                              // slot 22, 0x0082D7C0
    virtual bool IsSimulationEnabled();                            // slot 23, 0x0082D7D0
    virtual void Pause();                                          // slot 24, 0x00821030
    virtual void Resume();                                         // slot 25, 0x00821040
    virtual void SetTriggerReport(IPhysicsTriggerReport *report);                      // slot 26, 0x008224F0
    virtual bool vfunction28();                                    // slot 27, 0x00821000
    virtual void vfunction29(bool value);                          // slot 28, 0x00821010
    virtual void SetMuteActorPoseErrors(bool value);               // slot 29, 0x00821020
    virtual bool GetPromoteStaticToKinematic();                    // slot 30, 0x00821050
    virtual void SetPromoteStaticToKinematic(bool value);          // slot 31, 0x00821060
    virtual void GetContacts(IPhysicsActor *filter, ECBase::ECDynArray<Contact> *out);             // slot 32, 0x00826CD0
    virtual void GetFilteredContacts(ECBase::ECDynArray<Contact> *out);                   // slot 33, 0x00826E60
    virtual void LoadEnvStatPhys(Gff4::StructReader *in);          // slot 34, 0x00822B10
    virtual bool SaveStaticPhysics(Pathfinding::Grid *grid, void **out, int *size,
                                   bool remove);           // slot 35, 0x0082A830 (ret 0x10)
    virtual bool LoadStaticPhysics(void *data, bool flag); // slot 36, 0x0082B990
    virtual bool IsStaticPhysicsLoaded();                  // slot 37, 0x0082D7E0
    virtual void Step();                                   // slot 38, 0x0082D7F0

    // The scene's entity-report callbacks, PhysicsEntityReport<T> for T =
    // unsigned int, NxShape*, NxSweepQueryHit (vftables 0x00B2710C, 0x00B2711C,
    // 0x00B27144, three slots each; RTTI base NxUserEntityReport<T>, which has no
    // destructor: the destructors store the class's own vftable only).
    template <class T> class PhysicsEntityReport : public NxUserEntityReport<T>
    {
      public:
        // <NxShape*> 0x00827690, <NxSweepQueryHit> 0x008278C0, <unsigned int>
        // 0x00827A10 (ret 4): the array with its count constructor (0), the
        // argument at +0x14
        explicit PhysicsEntityReport(const std::vector<unsigned int> *ignoredIds);
        // slot 0, <NxShape*> 0x008276B0, <NxSweepQueryHit> 0x008278E0, <unsigned
        // int> 0x0082C1D0: appends each entity whose GetObjectId is not in +0x14
        // (when set) to +0x04
        virtual bool onEvent(unsigned int count, T *entities); // NxU32
        virtual ~PhysicsEntityReport();                        // slot 1, <NxShape*> 0x00823EA0,
                                                               // <NxSweepQueryHit> 0x00825CE0, <unsigned
                                                               // int> 0x00823330
        virtual unsigned int GetObjectId(T entity);            // slot 2, <NxShape*> 0x00820FC0, <NxSweepQueryHit>
                                                               // 0x00820FE0
        ECBase::ECDynArray<T> entities;                        // +0x04
        const std::vector<unsigned int> *ignoredIds;           // +0x14: onEvent's null test and walk of it
    };
    PhysicsScene(NxScene *scene, PhysicsWorld *world, bool enabled); // 0x0082DA80
    bool Lock(bool wait);    // 0x00819900: the mutex, then a tail call returning
                             // PhysicsManager::Lock's result
    void Simulate();         // 0x0082CCC0
    void FetchResults();     // 0x00822E20
    void PostFetchResults(); // 0x005BDCF0 (folded no-op)
    void AddImpulseToAllActors(float *a,
                               float *b); // 0x00821440 (called by PhysicsWorld::AddImpulseToAllActors)
    // 0x00821080: a new PhysicsActor(0, the NxScene's userData), then its
    // Create(prototype, 0, 0, 1)
    PhysicsActor *CreateActor(RigidBodyPrototype *prototype);
    // 0x00822540, ret 0xC: an impulse on every dynamic, non-kinematic shape
    // overlapping the sphere
    void AddRadialImpulse(const float *position, float magnitude, float radius);
    void SetClothParameter(NxCloth *nxCloth, float value,
                           int parameter);                       // 0x0082C860
    void QueueObjectRelease(IPhysicsActor *object);                       // 0x00829C30
    void QueueClothRelease(PhysicsCloth *cloth);                 // 0x00829D90
    void QueueControllerRelease(IPhysicsController *controller); // 0x00829E10
    void PushFilter(bool value, const NxGroupsMask &a,
                    const NxGroupsMask &b);  // 0x0082D900, ret 0xC
    void PushFilterOps(int a, int b, int c); // 0x0082A150
    void PopFilter();                        // 0x0082C930
    void PopFilterOps();                     // 0x008248A0
    // 0x00821520 (library name; ret 8, this unread: PushFilter 0x0082D900 and
    // PopFilter 0x0082C930 call it with ecx = this): the four words of both masks
    // compared
    bool GroupsMaskEquals(const NxGroupsMask &a, const NxGroupsMask &b);
    void MoveActorGlobalPose(NxActor *actor,
                             const NxMat34 &pose); // 0x0082C480, ret 8
    void SetActorGlobalPose(NxActor *actor,
                            const NxMat34 &pose); // 0x0082C580, ret 8
    // 0x0082C680 / 0x0082C770 (library names, ret 8): a set from
    // s_nxQuatVariableSetPool / s_nxVec3VariableSetPool filled under the mutex,
    // applied now, or queued in variableSets while results are pending
    void SetActorGlobalOrientation(NxActor *actor, const NxQuat &orientation);
    void SetActorGlobalPosition(NxActor *actor, const NxVec3 &position);
    // 0x0082C2F0 (library name): under the mutex and PhysicsManager's lock, the
    // queued releases, then each set in variableSets applied (slot 1) and
    // released (ReleaseVariableSet), then variableSets cleared
    void FlushDeferred();
    void ReleaseNxActor(NxActor *actor);                 // 0x00823D20
    void ReleaseSdkResource(NxTriangleMesh *mesh);       // 0x00823DA0
    void ReleaseStaticActors();                          // 0x008245E0
    void ReleaseStaticSecondaryObjects();                // 0x00824650
    void RemoveVariableSetsOfActor(NxActor *actor);      // 0x008246C0
    void RemoveVariableSetsOfCloth(NxCloth *cloth);      // 0x008247B0
    void RecordLoadedActor(NxActor *actor);              // 0x008283A0
    void AddDynamicActor(PhysicsActor *actor);           // 0x00826CB0: inserts into dynamicActors
    void RemoveDynamicActor(PhysicsActor *actor);        // 0x00825CA0: find, then erase, in dynamicActors
    void RecordLoadedTriangleMesh(NxTriangleMesh *mesh); // 0x008283D0
    void ProcessQueuedObjectReleases();                  // 0x00829E90
    void ProcessQueuedClothReleases();                   // 0x00829F70
    void ProcessQueuedControllerReleases();              // 0x0082A070
    // 0x00823DE0 (ret 4; RemoveVariableSetsOfCloth 0x008247B0 calls it with ecx =
    // this, which it does not read): the set goes back to the pool its type slot
    // (0x20/0x1C/0x18/0x24/0x28) answers for: the static pools below, or the
    // library's ReleaseVariableSet::s_nxUnknown16VariableSetPool
    void ReleaseVariableSet(IPhysicsVariableSet *variableSet);

    // the filter every scene installs (its dynamic initialiser registers the
    // destructor), and the timing the constructor passes to NxScene::setTiming
    static PhysicsActorPairFiltering s_actorPairFiltering;
    static float s_maxTimestep;
    static int s_maxIterations;
    static bool s_accumulateTimeSteps;
    // the pending-change pools (0x00C398E8, 0x00C39A08, 0x00C39978, 0x00C39930;
    // each built with capacity 0x1E by its startup initialiser)
    static VariableSetPool<PhysicsNxActorVariableSet<NxMat34> > s_nxMat34VariableSetPool;
    static VariableSetPool<PhysicsNxActorVariableSet<NxQuat> > s_nxQuatVariableSetPool;
    static VariableSetPool<PhysicsNxActorVariableSet<NxVec3> > s_nxVec3VariableSetPool;
    // 0x00C399C0, between the pools above: the library files it as a local
    // static of ReleaseVariableSet, but that function has no init guard
    static VariableSetPool<PhysicsNxActorVariableSet_Unknown16> s_nxUnknown16VariableSetPool;
    static VariableSetPool<PhysicsNxClothVariableSet<float> > s_nxClothFloatVariableSetPool;

    Multithreading::Mutex mutex; // +0x4
    union {
        void *sceneObject;
        NxScene *nxScene;
    }; // +0x24
    NxControllerManager *controllerManager;                                 // +0x28
    PhysicsWorld *world;                                                    // +0x2C
    WStringMap<unsigned int> materialNames;                                 // +0x30: name -> material index
                                                                            // (CreateMaterial 0x0082D0B0)
    ECBase::ECHashMap<unsigned int, MaterialPrototype *> prototypesByIndex; // +0x5C
    ECBase::ECDynArray<NxMaterial *> materials;                             // +0x8C
    ECBase::ECDynArray<MaterialPrototype *> materialPrototypes;             // +0x9C: owned, deleted by the destructor
    bool simulationEnabled;                                                 // +0xAC, slots 21-23
    bool paused;                                                            // +0xAD, slots 24-25
    PhysicsContactReport contactReport;                                     // +0xB0
    PhysicsTriggerReport triggerReport;                                     // +0xC4
    float accumulatedStepTime;                                                            // +0xCC: 0 after the constructor
    bool resultsPending;                                    // +0xD0: tested by FetchResults 0x00822E20 before
                                                            // fetching, cleared after under the lock
    DefaultSet<PhysicsActor *> dynamicActors;               // +0xD4: AddDynamicActor 0x00826CB0, RemoveDynamicActor
                                                            // 0x00825CA0
    ECBase::ECDynArray<NxActor *> loadedActors;             // +0xE4: RecordLoadedActor 0x008283A0
    ECBase::ECDynArray<NxTriangleMesh *> loadedMeshes;      // +0xF4: RecordLoadedTriangleMesh 0x008283D0
    ECBase::ECDynArray<IPhysicsVariableSet *> variableSets; // +0x104
    ECBase::ECDynArray<IPhysicsActor *> objectReleaseQueue;  // +0x114: QueueObjectRelease 0x00829C30
    ECBase::ECDynArray<PhysicsCloth *> clothReleaseQueue;   // +0x124: QueueClothRelease 0x00829D90
    ECBase::ECDynArray<IPhysicsController *> controllerReleaseQueue; // +0x134: QueueControllerRelease 0x00829E10
    std::vector<bool> filterValues;                // +0x144: PushFilter 0x0082D900 / PopFilter 0x0082C930
    ECBase::ECDynArray<NxGroupsMask> filterMasks0; // +0x158
    ECBase::ECDynArray<NxGroupsMask> filterMasks1; // +0x168
    ECBase::ECDynArray<FilterOps> filterOps;       // +0x178: PushFilterOps 0x0082A150 / PopFilterOps 0x008248A0
    bool muteActorPoseErrors;                      // +0x188, slot 29
    bool unk189;                                   // +0x189, slots 27-28
    bool promoteStaticToKinematic;                 // +0x18A, slots 30-31
    bool staticPhysicsLoaded;                      // +0x18B, slot 37
    unsigned int maskBufferCount;                  // +0x18C
    // +0x190/+0x198: LoadStaticPhysics 0x0082B990 allocates them with new[]
    // (__ehvec_ctor over ActorUserRecord's constructor 0x0081C470, stride 0x10,
    // and ShapeUserRecord's 0x0081C750, stride 0xC) and fills them from the saved
    // data; UserDataEncoder::NXU_notifyActor 0x0082A6F0 points each loaded
    // actor's / shape's userData into them; the destructor frees them with
    // delete[] (__ehvec_dtor over the empty destructor 0x005BDCF0)
    ActorUserRecord *actorUserRecords; // +0x190
    unsigned int opsBufferCount;       // +0x194
    ShapeUserRecord *shapeUserRecords; // +0x198
};
} // namespace Physics
// layout checks (the constructor's field writes)
typedef char PhysicsScene_size_check[sizeof(Physics::PhysicsScene) == 0x19C ? 1 : -1];
typedef char PhysicsScene_dynamicActors_check[offsetof(Physics::PhysicsScene, dynamicActors) == 0xD4 ? 1 : -1];
typedef char PhysicsScene_filterValues_check[offsetof(Physics::PhysicsScene, filterValues) == 0x144 ? 1 : -1];
typedef char PhysicsScene_flags_check[offsetof(Physics::PhysicsScene, muteActorPoseErrors) == 0x188 ? 1 : -1];
