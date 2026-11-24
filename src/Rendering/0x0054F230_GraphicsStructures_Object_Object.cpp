#include "ECBase/ECString.h"
#include <vector>
#include <new>
// Candidate for 0x0054F230 GraphicsStructures::Object::~Object. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
#include <intrin.h>
#include "Math/Vector4f.h"
#define Object NodeOwner
#define PhysicsObject NodePhysicsObject
#include "GraphicsStructures/ObjectNode.h"
#undef PhysicsObject
#undef Object

// Physics/PhysicsObject.h still carries private ECBase::ECString/ECDynArray copies (its own cluster): kept apart
#define ECBase PhysicsObjectBase
#define Core PhysicsObjectCore
#include "Physics/PhysicsObject.h"
#undef Core
#undef ECBase
#include "Graphics/IMemoryFootprint.h"
#include "GraphicsStructures/TriggerSubObject.h"
#include "ObjectInterfaces.h"
namespace SceneContainers { using ::std::pair; }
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
#define Object AnimationObject
#include "Animation/AnimationTask.h"
#undef Object
#define std MaterialContainers
#include "GraphicsStructures/RemoteMaterial.h"
#undef std
template<> void std::vector<Multithreading::SynchSafePointer<int> >::_Tidy();
// the member arrays' cleanup is out of line in the exe (one call per array)
template<> void std::vector<void*>::_Tidy() throw();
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
    virtual bool UpdateTransforms(ECBase::ECDynArray<Graphics::IRenderableNode*>** renderableNodesOut); virtual void vf04(); virtual Graphics::IAnimatable* GetAnimatable(); virtual void GetPlace();
    virtual void GetOrientation(); virtual void GetBounds(float* minOut, float* maxOut, bool toWorld); virtual void GetWorldBoundingBoxCorners(); virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius);
    virtual void vfunction1(void* array);
    virtual int GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual ObjectNode* FindNodeByName(const ECBase::ECString* name);
    virtual Animation::ModelAnimationTree* FindAnimationTree(ECBase::ECString* treeName);
    virtual bool AddAnimationTree(void* animationTree);
    virtual bool RemoveAnimationTree(const void* name);
    virtual bool PlayAnimationNode(void* treeName, void* nodeName, float speed, float startTime);
    virtual bool StopAnimationNode(const void* treeName, const ECBase::ECString& nodeName);
    virtual bool SetAnimationNodeSpeed(const void* treeName, const void* nodeName, float speed);
    virtual void SetAnimationScale(float scale);
    virtual void SetAnimationScaleVector(const Math::Vector4f* scale);
    virtual int* GetAnimationScaleVector();
    virtual bool SeekAnimationNode(const void* treeName, const void* nodeName, float time, int flag);
    virtual float GetAnimationNodeTime(const void* treeName, const void* nodeName);
    virtual void PlayAnimationNodes();
    virtual bool StopAnimationNodes(const void* treeName, const ECBase::ECDynArray<ECBase::ECString>* nodeNames);
    virtual bool SetAnimationNodeWeight(const void* treeName, const ECBase::ECString& nodeName, float weight, float second);
    virtual bool SetAnimationNodeWeightEased(const void* treeName, const void* nodeName, float weight, float second);
    virtual bool SetAnimationNodeWeightCurve(const void* treeName, const void* nodeName, unsigned int a, unsigned int b);
    virtual float GetAnimationNodeWeight(const void* treeName, const ECBase::ECString& nodeName);
    virtual bool SetAnimationNodeNotifyTime(const void* treeName, const void* nodeName, float time);
    virtual void* GetAnimationNodeClipName(void* treeName, void* nodeName);
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase(double t, unsigned int phase);
    virtual void slot26();
    virtual float GetClipLength(ECBase::ECString* name, const void* param);
    virtual bool IsAnimationNodeAdditive(const void* clipName, const void* treeName);
    virtual bool IsAnimationNodeOverride(const void* clipName, const void* treeName);
    virtual bool IsAnimationNodeLooping(const void* clipName, const void* treeName);
    virtual void slot31();
    virtual bool HasAnimationNode(const ECBase::ECString& treeName, const ECBase::ECString& nodeName);
    virtual void AddDependent(unsigned int dependency);
    virtual void RemoveDependent(Dependency* dependency);
    virtual void SetApplyAnimationTrees(bool value);
    virtual void SetAnimationSpeed(double speed);
    virtual bool IsVisible();
    virtual bool TakeNewOrSwappedFlag();
    virtual void ResetHeadBaseNodeToRest();
    virtual int CountPlayingAnimationEntries();
    virtual Graphics::ISceneInstance* GetScene();
    virtual void SetScene(Graphics::ISceneInstance* scene);
    virtual void GetFaceFXActor();
    virtual void vfunction2();
    virtual void SetFacialAnimationPlayer();
    virtual void MarkDirtyIfShown();
    virtual void SetSimulatableUserData(void* value);
    virtual void* GetSimulatableUserData();
    virtual bool AttachToPhysicsScene(void* scene);
    virtual bool DetachFromPhysicsScene(void* scene);
    virtual Physics::ISimulatableNode* FindSimulatableNodeByName(const ECBase::ECString* name);
    virtual void vf1C(unsigned int value);
    virtual unsigned int vf20();
    virtual void AddGroupsMaskBits(unsigned int bits);
    virtual unsigned GetColumnCount();
    virtual void SetGroupsMask(unsigned int mask);
    virtual unsigned int GetPhysicsDescriptionNames(void* outNames);
    virtual void GetMemoryFootprint(int*, int*);
    void ReleaseDependencies();
    void ReleaseDependents();
    void ClearAnimationArrays();
    ECBase::ECString modelName;                                   // 0x14
    char pad_0030[0x10];
    Multithreading::SynchSafePointer<int> blueprintRef;            // 0x40
    std::vector<Multithreading::SynchSafePointer<int> > parts;      // 0x48
    ObjectNode* rootNode;                                     // 0x58
    char pad_005C[4];
    std::vector<void*> renderableNodes;                       // 0x60
    std::vector<void*> lightNodes;                            // 0x70
    std::vector<void*> boneNodes;                             // 0x80
    std::vector<void*> attachedObjects;                       // 0x90
    std::vector<void*> emitters;                              // 0xa0
    std::vector<void*> physicsNodes;                          // 0xb0
    std::vector<void*> snapToPointNodes;                      // 0xc0
    std::vector<void*> usePointNodes;                         // 0xd0
    char pad_00E0[0x80];
    ECBase::ECString textureVariant;                              // 0x160
    ECBase::ECDynArray<void*> animationTrees;                 // 0x17c
    std::vector<void*> unk18C;                                // 0x18c
    std::vector<void*> unk19C;                                // 0x19c
    std::vector<void*> unk1AC;                                // 0x1ac
    Physics::PhysicsObject* physicsObject;                    // 0x1bc
    FacialAnimation::FacialAnimationPlayer* facialAnimationPlayer; // 0x1c0
    std::vector<void*> v1c4;                                  // 0x1c4
    std::vector<void*> exportValues;                          // 0x1d4
    std::vector<void*> exportCopies;                          // 0x1e4
    char pad_01F4[4];
    std::vector<void*> dependencies;                          // 0x1f8
    std::vector<void*> blendNodes;                            // 0x208
    std::vector<void*> overrideClips;                         // 0x218
    std::vector<void*> additiveClips;                         // 0x228
    std::vector<void*> boundingShapeObjects;                  // 0x238
    TriggerSubObject* triggerSubObject;                       // 0x248
    char pad_024C[4];
    Object* boundsBox;                                        // 0x250
    UnnamedVirtualAt254* unk254;                              // 0x254 (a class with a virtual destructor)
    char pad_0258[4];
    Graphics::ISceneInstance* scene;                          // 0x25c
    unsigned int flags;                                       // 0x260
    std::vector<void*> dependents;                            // 0x264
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
        delete material;  // RemoteMaterial's implicit destructor destroys decalName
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
