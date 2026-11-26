// Physics::PhysicsScene's source file (cluster PSU, 2026-11-24): the object at 0x00820FC0..0x0082FF70 in the exe, its
// functions in the exe's order. The functions not here yet still sit in their own files (0x00820FC0.. per address),
// each on its private view of the scene; they move in as they are rewritten on Physics/PhysicsScene.h.
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h",                                                                                     \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <NxController.h>
#include <NxControllerManager.h>
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsAllocator.h"
#include "Physics/PhysicsActorPairFiltering.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/MaterialPrototype.h"
#include "Physics/PhysicsObject.h"
#include <Multithreading/ScopedLock.h>

namespace Physics
{
// the physics manager's scene lock (slots 2 and 3); its class is declared with the manager's own unit
class PhysicsManager
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();
};
PhysicsObject* __cdecl GetActorOwner(NxActor* actor);
void __cdecl DestroyActorUserRecord(NxActor* actor);
void __cdecl DestroyShapeUserRecord(NxShape* shape);
}

// the exe calls the iterator pair's default constructor out of line (0x005389F0, one body for the set iterators; 104
// call sites across the exe) while its body is visible to the optimizer, as the original unit's <utility> gave it:
// FetchResults matches only so (declared without a body it is 449 bytes, inlined 451). inline for the COMDAT, noinline
// for the call; why the original did not inline this in-class member is open (dev/2026-11-24-open-shims.md).
template <>
inline __declspec(noinline) std::pair<std::set<Physics::PhysicsActor*>::const_iterator, bool>::pair()
    : first()
    , second()
{
}

// The CRT registers the filter's destructor at startup. Its vptr is already present in the data image before any
// PhysicsScene is constructed.
Physics::PhysicsActorPairFiltering Physics::PhysicsScene::s_actorPairFiltering;

// FUNCTION: 0x00821000
bool Physics::PhysicsScene::vfunction28()
{
    return !unk189;
}

// FUNCTION: 0x00821010
void Physics::PhysicsScene::vfunction29(bool value)
{
    unk189 = value;
}

// FUNCTION: 0x00821020
void Physics::PhysicsScene::SetMuteActorPoseErrors(bool value)
{
    muteActorPoseErrors = value;
}

// FUNCTION: 0x00821030
void Physics::PhysicsScene::Pause()
{
    paused = true;
}

// FUNCTION: 0x00821040
void Physics::PhysicsScene::Resume()
{
    paused = false;
}

// FUNCTION: 0x00821050
bool Physics::PhysicsScene::GetPromoteStaticToKinematic()
{
    return promoteStaticToKinematic;
}

// FUNCTION: 0x00821060
void Physics::PhysicsScene::SetPromoteStaticToKinematic(bool value)
{
    promoteStaticToKinematic = value;
}

// FUNCTION: 0x00822E20
void Physics::PhysicsScene::FetchResults()
{
    if (nxScene != 0 && simulationEnabled && resultsPending) {
        nxScene->fetchResults(NX_RIGID_BODY_FINISHED, true, 0);
        NxReal maxTimestep;
        NxU32 maxIterations;
        NxTimeStepMethod method;
        NxU32 substeps;
        nxScene->getTiming(maxTimestep, maxIterations, method, &substeps);
        if (substeps != 0) {
            controllerManager->updateControllers();
            DefaultSet<PhysicsActor*>::Iterator it;
            for (dynamicActors.Begin(it); it.second; dynamicActors.Next(it)) {
                // the value the walk is at: the set's element while the pair is valid, else the default (the
                // exe tests the flag once for both and keeps the element's address)
                PhysicsActor* const& actor = it.second ? *it.first : *dynamicActors.defaultValue;
                ISimulatableNode* node = static_cast<ISimulatableNode*>(actor->GetUnk1C());
                if (node != 0) {
                    node->MarkPhysicsMoved();
                }
            }
            for (unsigned int i = 0; i < nxScene->getNbCloths(); ++i) {
                NxCloth* cloth = nxScene->getCloths()[i];
                if (cloth) {
                    PhysicsCloth* owner = static_cast<PhysicsCloth*>(cloth->userData);
                    if (owner) {
                        ISimulatableNode* node = reinterpret_cast<ISimulatableNode*>(owner->simulatableNode);
                        if (node)
                            node->Update();
                    }
                }
            }
        }
        PhysicsManager::Get()->Unlock();
        mutex.Unlock();
    }
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    resultsPending = false;
}

// FUNCTION: 0x008245E0
void Physics::PhysicsScene::ReleaseStaticActors()
{
    while (!loadedActors.empty()) {
        ReleaseNxActor(loadedActors[loadedActors.size() - 1]);
    }
}

// FUNCTION: 0x00824650
void Physics::PhysicsScene::ReleaseStaticSecondaryObjects()
{
    while (!loadedMeshes.empty()) {
        ReleaseSdkResource(loadedMeshes[loadedMeshes.size() - 1]);
    }
}

// FUNCTION: 0x008283A0
void Physics::PhysicsScene::RecordLoadedActor(NxActor* actor)
{
    if (actor != 0) {
        if (loadedActors.IndexOf(actor) == -1) {
            loadedActors.push_back(actor);
        }
    }
}

// FUNCTION: 0x008283D0
void Physics::PhysicsScene::RecordLoadedTriangleMesh(NxTriangleMesh* mesh)
{
    if (mesh != 0) {
        if (loadedMeshes.IndexOf(mesh) == -1) {
            loadedMeshes.push_back(mesh);
        }
    }
}

// FUNCTION: 0x00829D90
void Physics::PhysicsScene::QueueClothRelease(PhysicsCloth* cloth)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    clothReleaseQueue.push_back(cloth);
}

// FUNCTION: 0x00829E10
void Physics::PhysicsScene::QueueControllerRelease(IPhysicsController* controller)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    controllerReleaseQueue.push_back(controller);
}

// FUNCTION: 0x00829E90
void Physics::PhysicsScene::ProcessQueuedObjectReleases()
{
    PhysicsActor** cur = objectReleaseQueue.Begin();
    while (cur != objectReleaseQueue.End()) {
        for (unsigned int i = 0; (*cur)->GetNxActor(i); ++i)
            RemoveVariableSetsOfActor((*cur)->GetNxActor(i));
        ++cur;
    }
    objectReleaseQueue.DeleteAll(false);
}

// FUNCTION: 0x00829F70
void Physics::PhysicsScene::ProcessQueuedClothReleases()
{
    PhysicsCloth** cur = clothReleaseQueue.Begin();
    while (cur != clothReleaseQueue.End()) {
        NxCloth* cloth = (*cur)->nxCloth;
        if (cloth) {
            RemoveVariableSetsOfCloth(cloth);
            nxScene->releaseCloth(*cloth);
            (*cur)->nxCloth = 0;
        }
        NxClothMesh* mesh = (*cur)->nxClothMesh;
        if (mesh) {
            nxScene->getPhysicsSDK().releaseClothMesh(*mesh);
            (*cur)->nxClothMesh = 0;
        }
        ++cur;
    }
    clothReleaseQueue.DeleteAll(false);
}

// FUNCTION: 0x0082C400
Physics::PhysicsObject* Physics::PhysicsScene::CreatePhysicsObject(const float* position, void* owner)
{
    return new PhysicsObject(this, owner);
}

// FUNCTION: 0x0082D410
Physics::PhysicsScene::~PhysicsScene()
{
    ReleaseAllMaterials();
    for (MaterialPrototype** cur = materialPrototypes.Begin(); cur != materialPrototypes.End(); ++cur) {
        MaterialPrototype* prototype = *cur;
        if (prototype) {
            delete prototype;
        }
    }
    ProcessQueuedObjectReleases();
    ProcessQueuedClothReleases();
    ProcessQueuedControllerReleases();
    ReleaseStaticActors();
    ReleaseStaticSecondaryObjects();
    while (nxScene->getNbActors() > 0) {
        NxActor* actor = nxScene->getActors()[0];
        unsigned int count = actor->getNbShapes();
        NxShape* const* shapes = actor->getShapes();
        for (unsigned int i = 0; i < count; ++i)
            DestroyShapeUserRecord(shapes[i]);
        PhysicsObject* owner = GetActorOwner(actor);
        if (owner) {
            delete owner;
        } else {
            DestroyActorUserRecord(actor);
            nxScene->releaseActor(*actor);
        }
    }
    NxReleaseControllerManager(controllerManager);
    nxScene->getPhysicsSDK().releaseScene(*nxScene);
    if (actorUserRecords) {
        delete[] actorUserRecords;
        actorUserRecords = 0;
    }
    if (shapeUserRecords) {
        delete[] shapeUserRecords;
        shapeUserRecords = 0;
    }
    maskBufferCount = 0;
    opsBufferCount = 0;
}

// FUNCTION: 0x0082D7B0
void Physics::PhysicsScene::EnableSimulation()
{
    simulationEnabled = true;
}

// FUNCTION: 0x0082D7C0
void Physics::PhysicsScene::DisableSimulation()
{
    simulationEnabled = false;
}

// FUNCTION: 0x0082D7D0
bool Physics::PhysicsScene::IsSimulationEnabled()
{
    return simulationEnabled;
}

// FUNCTION: 0x0082D7E0
bool Physics::PhysicsScene::IsStaticPhysicsLoaded()
{
    return staticPhysicsLoaded;
}

// FUNCTION: 0x0082D7F0
void Physics::PhysicsScene::Step()
{
    Simulate();
    FetchResults();
}

// FUNCTION: 0x0082DA80
Physics::PhysicsScene::PhysicsScene(NxScene* scene, PhysicsWorld* owner, bool enabled)
    : mutex(true, 7)
    , nxScene(scene)
    , world(owner)
    , materialNames(0)
    , materials(0)
    , materialPrototypes(0)
    , simulationEnabled(enabled)
    , paused(false)
    , unkCC(0.0f)
    , resultsPending(false)
    , dynamicActors(0)
    , loadedActors(0)
    , loadedMeshes(0)
    , variableSets(0)
    , objectReleaseQueue(0)
    , clothReleaseQueue(0)
    , controllerReleaseQueue(0)
    , filterMasks0(0)
    , filterMasks1(0)
    , filterOps(0)
    , muteActorPoseErrors(false)
    , unk189(false)
    , promoteStaticToKinematic(false)
    , staticPhysicsLoaded(false)
    , maskBufferCount(0)
    , actorUserRecords(0)
    , opsBufferCount(0)
    , shapeUserRecords(0)
{
    controllerManager = NxCreateControllerManager(PhysicsAllocator::Get());
    nxScene->setUserContactReport(&contactReport);
    nxScene->setUserTriggerReport(&triggerReport);
    nxScene->setUserActorPairFiltering(&s_actorPairFiltering);
    nxScene->userData = this;

    for (int group = 0; group < 32; ++group) {
        for (int other = 0; other < 32; ++other) {
            nxScene->setGroupCollisionFlag(group, other, false);
        }
    }
    nxScene->setGroupCollisionFlag(1, 5, true);
    nxScene->setGroupCollisionFlag(6, 5, true);
    nxScene->setGroupCollisionFlag(3, 4, true);
    nxScene->setGroupCollisionFlag(8, 4, true);
    nxScene->setActorGroupPairFlags(6, 5, NX_NOTIFY_ON_TOUCH);
    nxScene->setActorGroupPairFlags(8, 4, NX_NOTIFY_ALL);

    {
        MaterialPrototype* __restrict prototype = new MaterialPrototype;
        prototype->unk0 = 0.5f;
        prototype->unk4 = 0.5f;
        prototype->unk8 = 0.7f;
        MaterialPrototype* const storedMaterial = prototype;
        prototype->name.Assign(L"DefaultTest");
        __assume(storedMaterial == prototype);
        materialPrototypes.push_back(storedMaterial);
        CreateMaterial(prototype);
    }

    nxScene->setTiming(s_maxTimestep, s_maxIterations, (NxTimeStepMethod)(s_accumulateTimeSteps == 1));
    NxGroupsMask mask;
    mask.bits0 = 0;
    mask.bits1 = 0;
    mask.bits2 = 0;
    mask.bits3 = 0;
    PushFilter(false, mask, mask);
    PushFilterOps(NX_FILTEROP_AND, NX_FILTEROP_AND, NX_FILTEROP_AND);
}
