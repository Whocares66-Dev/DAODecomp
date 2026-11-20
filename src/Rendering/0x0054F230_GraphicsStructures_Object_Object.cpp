// Candidate for 0x0054F230 GraphicsStructures::Object::~Object. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
    int pad[7];
public:
    ~wstring();
};
template<class T> class vector {
    int pad[4];
public:
    void _Tidy();
    ~vector() { _Tidy(); }
};
template<> class vector<void*> {
    int pad[4];
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    void DeleteAll(bool deleteElements);
};
}

void operator delete(void* p);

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

namespace Multithreading {
class SynchSafePointer : public General::SafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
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

namespace Graphics {
class IAnimatable {
public:
    virtual ~IAnimatable() {}
    virtual void vfunction1(); virtual void GetAnimationTask(); virtual void UpdateAnimationNow(); virtual void FindNodeByName();
    virtual void FindAnimationTree(); virtual void AddAnimationTree(); virtual void RemoveAnimationTree(); virtual void PlayAnimationNode();
    virtual void StopAnimationNode(); virtual void SetAnimationNodeSpeed(); virtual void SetAnimationScale(); virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector(); virtual void SeekAnimationNode(); virtual void GetAnimationNodeTime(); virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes(); virtual void SetAnimationNodeWeight(); virtual void SetAnimationNodeWeightEased(); virtual void SetAnimationNodeWeightCurve();
    virtual void GetAnimationNodeWeight(); virtual void SetAnimationNodeNotifyTime(); virtual void GetAnimationNodeClipName(); virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase(); virtual void* GetCurrentScene(); virtual void GetClipLength(); virtual void IsAnimationNodeAdditive();
    virtual void IsAnimationNodeOverride(); virtual bool IsAnimationNodeLooping(const void*, const void*); virtual void vf7C(); virtual void HasAnimationNode();
    virtual void AddDependent(); virtual void RemoveDependent(); virtual void SetApplyAnimationTrees(); virtual void SetAnimationSpeed(double speed);
    virtual void IsVisible(); virtual void TakeNewOrSwappedFlag(); virtual void ResetHeadBaseNodeToRest(); virtual void CountPlayingAnimationEntries();
};
class IRenderable {
public:
    virtual void UpdateTransforms(); virtual void vf04(); virtual void GetAnimatable(); virtual void GetPlace();
    virtual void GetOrientation(); virtual void GetBounds(); virtual void GetWorldBoundingBoxCorners(); virtual void GetWorldBoundingSphere();
    virtual ~IRenderable() {}
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};
class IBaseObject : public IMemoryFootprint {
public:
    virtual ~IBaseObject() {}
};
class ISceneInstance {
public:
    void RemoveObject(void* object, int flag);
};
}

namespace Physics {
class ISimulatable {
public:
    virtual ~ISimulatable() {}
};
class PhysicsObject {
public:
    virtual ~PhysicsObject();
};
}

namespace FacialAnimation {
class IFaceAnimatable {
public:
    virtual ~IFaceAnimatable() {}
};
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

namespace Animation {
class AnimationTask {
public:
    virtual ~AnimationTask();
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode();
};
class TriggerSubObject {
public:
    virtual ~TriggerSubObject();
};
class CrustHookMap {
public:
    void Tidy();
};
class RemoteMaterial {
    char pad[0x10];
    std::wstring name;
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
    virtual void vfunction1(); virtual void GetAnimationTask(); virtual void UpdateAnimationNow(); virtual void FindNodeByName();
    virtual void FindAnimationTree(); virtual void AddAnimationTree(); virtual void RemoveAnimationTree(); virtual void PlayAnimationNode();
    virtual void StopAnimationNode(); virtual void SetAnimationNodeSpeed(); virtual void SetAnimationScale(); virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector(); virtual void SeekAnimationNode(); virtual void GetAnimationNodeTime(); virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes(); virtual void SetAnimationNodeWeight(); virtual void SetAnimationNodeWeightEased(); virtual void SetAnimationNodeWeightCurve();
    virtual void GetAnimationNodeWeight(); virtual void SetAnimationNodeNotifyTime(); virtual void GetAnimationNodeClipName(); virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase(); virtual void* GetCurrentScene(); virtual void GetClipLength(); virtual void IsAnimationNodeAdditive();
    virtual void IsAnimationNodeOverride(); virtual bool IsAnimationNodeLooping(const void*, const void*); virtual void vf7C(); virtual void HasAnimationNode();
    virtual void AddDependent(); virtual void RemoveDependent(); virtual void SetApplyAnimationTrees(); virtual void SetAnimationSpeed(double speed);
    virtual void IsVisible(); virtual void TakeNewOrSwappedFlag(); virtual void ResetHeadBaseNodeToRest(); virtual void CountPlayingAnimationEntries();
    virtual Graphics::ISceneInstance* GetScene();
    virtual void SetScene(void* scene);
    void ReleaseDependencies();
    void ReleaseDependents();
    void ClearAnimationArrays();
    std::wstring modelName;                                   // 0x14
    char pad_0030[0x10];
    Multithreading::SynchSafePointer blueprintRef;            // 0x40
    std::vector<Multithreading::SynchSafePointer> parts;      // 0x48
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
    std::wstring textureVariant;                              // 0x160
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
    Multithreading::SynchSafePointer morphRef;                // 0x27c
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
    if (remoteMaterial) {
        delete remoteMaterial;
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
    blueprintRef.Assign(0);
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
