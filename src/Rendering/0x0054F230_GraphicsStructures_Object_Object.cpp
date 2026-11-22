// Candidate for 0x0054F230 GraphicsStructures::Object::~Object. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
#include <intrin.h>
#define std NodeContainers
#define ECBase NodeBase
#define Core NodeCore
#define Math NodeMath
#define Vector3 NodeVector3
#define Quaternion NodeQuaternion
#define IMemoryFootprint NodeMemoryFootprint
#define Object NodeOwner
#define PhysicsObject NodePhysicsObject
#include "GraphicsStructures/ObjectNode.h"
#undef PhysicsObject
#undef Object
#undef IMemoryFootprint
#undef Quaternion
#undef Vector3
#undef Math
#undef Core
#undef ECBase
#undef std

// ObjectNode.h supplies the inline placement new used by the runtime headers.
#define __PLACEMENT_NEW_INLINE
#define IMemoryFootprint PhysicsMemoryFootprint
#include "Physics/PhysicsObject.h"
#undef IMemoryFootprint
#include "Graphics/IMemoryFootprint.h"
#include "GraphicsStructures/TriggerSubObject.h"
#define slot01 vfunction1
#define slot02 GetAnimationTask
#define slot03 UpdateAnimationNow
#define slot04 FindNodeByName
#define slot05 FindAnimationTree
#define slot06 AddAnimationTree
#define slot07 RemoveAnimationTree
#define slot08 PlayAnimationNode
#define slot09 StopAnimationNode
#define slot10 SetAnimationNodeSpeed
#define slot11 SetAnimationScale
#define slot12 SetAnimationScaleVector
#define slot13 GetAnimationScaleVector
#define slot14 SeekAnimationNode
#define slot15 GetAnimationNodeTime
#define slot16 PlayAnimationNodes
#define slot17 StopAnimationNodes
#define slot18 SetAnimationNodeWeight
#define slot19 SetAnimationNodeWeightEased
#define slot20 SetAnimationNodeWeightCurve
#define slot21 GetAnimationNodeWeight
#define slot22 SetAnimationNodeNotifyTime
#define slot23 GetAnimationNodeClipName
#define slot24 RemoveAllAnimationTrees
#define slot25 UpdatePhase
#define slot26 GetCurrentScene
#define slot27 GetClipLength
#define slot28 IsAnimationNodeAdditive
#define slot29 IsAnimationNodeOverride
#define slot30 IsAnimationNodeLooping
#define slot31 vf7C
#define slot32 HasAnimationNode
#define slot33 AddDependent
#define slot34 RemoveDependent
#define slot35 SetApplyAnimationTrees
#define slot36 SetAnimationSpeed
#define slot37 IsVisible
#define slot38 TakeNewOrSwappedFlag
#define slot39 ResetHeadBaseNodeToRest
#define slot40 CountPlayingAnimationEntries
#include "Graphics/IAnimatable.h"
#undef slot01
#undef slot02
#undef slot03
#undef slot04
#undef slot05
#undef slot06
#undef slot07
#undef slot08
#undef slot09
#undef slot10
#undef slot11
#undef slot12
#undef slot13
#undef slot14
#undef slot15
#undef slot16
#undef slot17
#undef slot18
#undef slot19
#undef slot20
#undef slot21
#undef slot22
#undef slot23
#undef slot24
#undef slot25
#undef slot26
#undef slot27
#undef slot28
#undef slot29
#undef slot30
#undef slot31
#undef slot32
#undef slot33
#undef slot34
#undef slot35
#undef slot36
#undef slot37
#undef slot38
#undef slot39
#undef slot40
#include "Graphics/IRenderable.h"
#include "Physics/ISimulatable.h"
#define vfunction1 GetFaceFXActor
#define vfunction3 SetFacialAnimationPlayer
#define vfunction4 MarkDirtyIfShown
#include "FacialAnimation/IFaceAnimatable.h"
#undef vfunction1
#undef vfunction3
#undef vfunction4
#define std SceneContainers
#define ECBase SceneBase
#define Core SceneCore
#define Vector4f SceneVector4f
#define Quaternion SceneQuaternion
#define Object SceneObject
#define PhysicsScene ScenePhysicsScene
#define IAnimatable SceneAnimatable
#define IRenderable SceneRenderable
#define IBaseObject SceneBaseObject
#include "Graphics/ISceneInstance.h"
#undef IBaseObject
#undef IRenderable
#undef IAnimatable
#undef PhysicsScene
#undef Object
#undef Quaternion
#undef Vector4f
#undef Core
#undef ECBase
#undef std
#define Object AnimationObject
#include "Animation/AnimationTask.h"
#undef Object
#define std MaterialContainers
#define Vector4f MaterialVector4f
#include "GraphicsStructures/RemoteMaterial.h"
#undef Vector4f
#undef std
template<> void std::vector<Multithreading::SynchSafePointer<int> >::_Tidy();
namespace Graphics { class IBaseObject : public IMemoryFootprint { public: virtual ~IBaseObject() {} }; }
namespace GraphicsStructures { class GraphicsStructuresManager; }
namespace Stub {
// 0x00555810: a jmp to GraphicsStructuresManager::Get (0x00572500), made by the code generator (addr-lib: no code of its own).
GraphicsStructures::GraphicsStructuresManager* GraphicsStructuresManager_Get_0x555810();
}

// Stand-in: the type of the object at +0x254 (its class is not in the library; deleted through its virtual destructor).
class UnnamedVirtualAt254 {
public:
    virtual ~UnnamedVirtualAt254();
};

namespace General {
class SafePointer {
    int pad[2];
public:
    void* Assign(void* target);
};
}

namespace Umbra {
class ReferenceCount {
public:
    void* getUserPointer();
    void release();
};
}

struct UmbraProxy {
    Umbra::ReferenceCount* p0;
    Umbra::ReferenceCount* p1;
    Umbra::ReferenceCount* p2;
};

namespace FacialAnimation {

class FacialAnimationPlayer;
class FacialAnimationManager {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void DestroyPlayer(FacialAnimationPlayer* player);
    static FacialAnimationManager* Get();
};
}

namespace GraphicsStructures {


class CrustHookMap {
public:
    void Tidy();
};

class GraphicsStructuresManager {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08();
    virtual void UnregisterObject(void* object);
    void ReleaseLightState(void* lightState);
    static GraphicsStructuresManager* Get();
};

class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    virtual ~Object();
    virtual void UpdateTransforms(); virtual void vf04(); virtual void GetAnimatable(); virtual void GetPlace();
    virtual void GetOrientation(); virtual void GetBounds(); virtual void GetWorldBoundingBoxCorners(); virtual void GetWorldBoundingSphere();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual void FindAnimationTree();
    virtual void AddAnimationTree();
    virtual void RemoveAnimationTree();
    virtual void PlayAnimationNode();
    virtual void StopAnimationNode();
    virtual void SetAnimationNodeSpeed();
    virtual void SetAnimationScale();
    virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector();
    virtual void SeekAnimationNode();
    virtual void GetAnimationNodeTime();
    virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes();
    virtual void SetAnimationNodeWeight();
    virtual void SetAnimationNodeWeightEased();
    virtual void SetAnimationNodeWeightCurve();
    virtual void GetAnimationNodeWeight();
    virtual void SetAnimationNodeNotifyTime();
    virtual void GetAnimationNodeClipName();
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase();
    virtual void GetCurrentScene();
    virtual void GetClipLength();
    virtual void IsAnimationNodeAdditive();
    virtual void IsAnimationNodeOverride();
    virtual void IsAnimationNodeLooping();
    virtual void vf7C();
    virtual void HasAnimationNode();
    virtual void AddDependent();
    virtual void RemoveDependent();
    virtual void SetApplyAnimationTrees();
    virtual void SetAnimationSpeed();
    virtual void IsVisible();
    virtual void TakeNewOrSwappedFlag();
    virtual void ResetHeadBaseNodeToRest();
    virtual void CountPlayingAnimationEntries();
    virtual Graphics::ISceneInstance* GetScene();
    virtual void SetScene(Graphics::ISceneInstance* scene);
    virtual void GetFaceFXActor();
    virtual void vfunction2();
    virtual void SetFacialAnimationPlayer();
    virtual void MarkDirtyIfShown();
    virtual void SetSimulatableUserData();
    virtual void GetSimulatableUserData();
    virtual void AttachToPhysicsScene();
    virtual void DetachFromPhysicsScene();
    virtual void FindSimulatableNodeByName();
    virtual void vf1C();
    virtual void vf20();
    virtual void AddGroupsMaskBits();
    virtual unsigned GetColumnCount();
    virtual void SetGroupsMask();
    virtual void GetPhysicsDescriptionNames();
    virtual void GetMemoryFootprint(int*, int*);
    void ReleaseDependencies();
    void ReleaseDependents();
    void ClearAnimationArrays();
    SceneContainers::wstring modelName;                                   // 0x14
    char pad_0030[0x10];
    Multithreading::SynchSafePointer<int> blueprintRef;            // 0x40
    std::vector<Multithreading::SynchSafePointer<int> > parts;      // 0x48
    ObjectNode* rootNode;                                     // 0x58
    char pad_005C[4];
    SceneContainers::vector<void*> renderableNodes;                       // 0x60
    SceneContainers::vector<void*> lightNodes;                            // 0x70
    SceneContainers::vector<void*> boneNodes;                             // 0x80
    SceneContainers::vector<void*> attachedObjects;                       // 0x90
    SceneContainers::vector<void*> emitters;                              // 0xa0
    SceneContainers::vector<void*> physicsNodes;                          // 0xb0
    SceneContainers::vector<void*> snapToPointNodes;                      // 0xc0
    SceneContainers::vector<void*> usePointNodes;                         // 0xd0
    char pad_00E0[0x80];
    SceneContainers::wstring textureVariant;                              // 0x160
    SceneBase::ECDynArray<void*> animationTrees;                 // 0x17c
    SceneContainers::vector<void*> unk18C;                                // 0x18c
    SceneContainers::vector<void*> unk19C;                                // 0x19c
    SceneContainers::vector<void*> unk1AC;                                // 0x1ac
    Physics::PhysicsObject* physicsObject;                    // 0x1bc
    FacialAnimation::FacialAnimationPlayer* facialAnimationPlayer; // 0x1c0
    SceneContainers::vector<void*> v1c4;                                  // 0x1c4
    SceneContainers::vector<void*> exportValues;                          // 0x1d4
    SceneContainers::vector<void*> exportCopies;                          // 0x1e4
    char pad_01F4[4];
    SceneContainers::vector<void*> dependencies;                          // 0x1f8
    SceneContainers::vector<void*> blendNodes;                            // 0x208
    SceneContainers::vector<void*> overrideClips;                         // 0x218
    SceneContainers::vector<void*> additiveClips;                         // 0x228
    SceneContainers::vector<void*> boundingShapeObjects;                  // 0x238
    TriggerSubObject* triggerSubObject;                       // 0x248
    char pad_024C[4];
    Object* boundsBox;                                        // 0x250
    UnnamedVirtualAt254* unk254;                              // 0x254 (a class with a virtual destructor)
    char pad_0258[4];
    Graphics::ISceneInstance* scene;                          // 0x25c
    unsigned int flags;                                       // 0x260
    SceneContainers::vector<void*> dependents;                            // 0x264
    CrustHookMap* crustMap;                                   // 0x274
    char pad_0278[4];
    Multithreading::SynchSafePointer<int> morphRef;                // 0x27c
    char pad_0284[0x20];
    Animation::AnimationTask* animationTask;                  // 0x2a4
    char pad_02A8[0x4C];
    RemoteMaterial* remoteMaterial;                           // 0x2f4
    char pad_02F8[8];
    UmbraProxy* umbraProxy;                                   // 0x300
    char pad_0304[8];
    void* lightState;                                         // 0x30c
};
}

inline Graphics::IAnimatable::~IAnimatable() {}
inline Graphics::IRenderable::~IRenderable() {}
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
inline FacialAnimation::IFaceAnimatable::~IFaceAnimatable() {}
inline Physics::ISimulatable::~ISimulatable() {}

// FUNCTION: 0x0054F230
GraphicsStructures::Object::~Object()
{
    if (scene) {
        scene->RemoveObject((Graphics::IBaseObject*)this, 0);
        scene = 0;
    }
    UmbraProxy* p = umbraProxy;
    if (p) {
        if (p->p0) {
            operator delete(p->p0->getUserPointer());
            p->p0->release();
        }
        if (p->p2) {
            p->p2->release();
        }
        if (p->p1) {
            operator delete(p->p1->getUserPointer());
            p->p1->release();
        }
        operator delete(p);
    }
    umbraProxy = 0;
    if (animationTask) {
        delete animationTask;
        animationTask = 0;
    }
    if (boundsBox) {
        if (boundsBox->GetScene()) {
            boundsBox->GetScene()->RemoveObject((Graphics::IBaseObject*)boundsBox, 0);
            boundsBox->SetScene(0);
        }
        delete boundsBox;
        boundsBox = 0;
    }
    if (unk254) {
        delete unk254;
        unk254 = 0;
    }
    if (triggerSubObject) {
        delete triggerSubObject;
        triggerSubObject = 0;
    }
    ReleaseDependencies();
    ReleaseDependents();
    RemoteMaterial* material = remoteMaterial;
    if (material) {
        reinterpret_cast<SceneContainers::wstring*>(&material->decalName)->~wstring();
        delete material;
        remoteMaterial = 0;
    }
    CrustHookMap* crust = crustMap;
    if (crust) {
        crust->Tidy();
        operator delete(crust);
        crustMap = 0;
    }
    if (physicsObject) {
        delete physicsObject;
        physicsObject = 0;
    }
    if (rootNode) {
        delete rootNode;
        rootNode = 0;
    }
    reinterpret_cast<General::SafePointer*>(&blueprintRef)->Assign(0);
    ClearAnimationArrays();
    animationTrees.DeleteAll(false);
    if (facialAnimationPlayer) {
        FacialAnimation::FacialAnimationManager* m = FacialAnimation::FacialAnimationManager::Get();
        m->DestroyPlayer(facialAnimationPlayer);
        facialAnimationPlayer = 0;
    }
    if (lightState) {
        GraphicsStructuresManager::Get()->ReleaseLightState(lightState);
        lightState = 0;
    }
    GraphicsStructuresManager* g = Stub::GraphicsStructuresManager_Get_0x555810();
    g->UnregisterObject((Graphics::IBaseObject*)this);
}
