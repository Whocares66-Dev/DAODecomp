namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& s);
    ~wstring();
};
}

void* __cdecl operator_new(unsigned int size);

namespace Math {
struct VectorUA4f {
    float x, y, z, w;
    VectorUA4f(float x, float y, float z, float w);
};
}

namespace Multithreading {
struct SynchSafePointer {
    int pad[2];
    SynchSafePointer(void* object);
    ~SynchSafePointer();
};
}

struct Elem8 {};
namespace Animation { struct BlendNode {}; struct ClipContribution {}; }
namespace GraphicsStructures { struct ExportValue {}; }
namespace ECBase {
template<class T> struct ECDynArray { int pad[4]; ECDynArray(unsigned n); ~ECDynArray(); };
}
struct VecU { int pad[4]; VecU(unsigned n); ~VecU(); };
struct PartsVec { int pad[4]; PartsVec(unsigned n); ~PartsVec(); };
typedef ECBase::ECDynArray<Elem8> Elem8Arr;
typedef ECBase::ECDynArray<GraphicsStructures::ExportValue> ExportValueArr;
typedef ECBase::ECDynArray<Animation::BlendNode> BlendNodeArr;
typedef ECBase::ECDynArray<Animation::ClipContribution> ClipArr;

namespace GraphicsStructures { class Object; }

namespace Animation {
class AnimationTask {
public:
    int pad[7];
    AnimationTask(GraphicsStructures::Object* object);
    static void* operator new(unsigned int s) { return operator_new(s); }
    static void operator delete(void*) {}
};
}

namespace GraphicsStructures {
class Manager {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void Notify(void* obj);
    static Manager* __cdecl Get();
};
}

namespace Graphics {
class IAnimatable { public: virtual ~IAnimatable(); };
class IRenderable { public:
    virtual void UpdateTransforms() = 0; virtual void vf04() = 0; virtual void GetAnimatable() = 0; virtual void GetPlace() = 0;
    virtual void GetOrientation() = 0; virtual void GetBounds() = 0; virtual void GetWorldBoundingBoxCorners() = 0;
    virtual void GetWorldBoundingSphere() = 0;
    virtual ~IRenderable(); };
class IBaseObject { public: virtual ~IBaseObject(); };
}
namespace Physics { class ISimulatable { public: virtual ~ISimulatable(); }; }
namespace FacialAnimation { class IFaceAnimatable { public: virtual ~IFaceAnimatable(); }; }

struct Hdr {
    unsigned int a, b, c;
    bool d;
    Hdr(unsigned x, unsigned y, unsigned z) { a = x; b = y; c = z; d = false; }
};
struct RootScale {
    void* rootNode;
    float scale;
    RootScale() { scale = 1.0f; rootNode = 0; }
};
struct Block1a {
    bool physicsNodesBuilt, snapToPointsBuilt, usePointsBuilt;
    int headBaseNodeIndex;
    void* trackedNode;
    bool placeChanged, transformsPending, forceUpdate, flagEF, hasEmitterBindRules;
    int padF4[3];
    __forceinline Block1a() {
        physicsNodesBuilt = false;
        snapToPointsBuilt = false;
        usePointsBuilt = false;
        trackedNode = 0;
        transformsPending = true;
        forceUpdate = false;
        hasEmitterBindRules = false;
        headBaseNodeIndex = -1;
    }
};
struct Quat4 {
    float x, y, z, w;
    __forceinline Quat4() { x = 0.0f; y = 0.0f; z = 0.0f; w = 1.0f; }
};
struct Block1 {
    Quat4 place, lastPlace;
    Quat4 orientation, lastOrientation;
    float boundsMin[4], boundsMax[4];
    __forceinline Block1() {
        boundsMin[0] = 0.0f; boundsMin[1] = 0.0f; boundsMin[2] = 0.0f;
        boundsMax[0] = 0.0f; boundsMax[1] = 0.0f; boundsMax[2] = 0.0f;
    }
};
struct Block2 {
    void* physicsObject;
    void* facialAnimationPlayer;
    Block2() { physicsObject = 0; facialAnimationPlayer = 0; }
};
struct DepWrap {
    int unk1F4;
    VecU dependencies;
    __forceinline DepWrap() : unk1F4(0), dependencies(0) {}
};
struct Block3 {
    void *triggerSubObject, *simulatableUserData, *boundsBox, *scene, *room, *scene2;
    unsigned int flags;
    Block3() {
        triggerSubObject = 0; simulatableUserData = 0; boundsBox = 0; scene = 0; room = 0; scene2 = 0;
        flags = 0x4001;
    }
};
struct Block4 {
    void* crustMap;
    bool isCrustEffect, flag279;
    Block4() { crustMap = 0; isCrustEffect = false; flag279 = false; }
};
struct Block5 {
    int pad284[3];
    float animationScale[3];
    int padw;
    bool applyAnimationTrees;
    void* animationTask;
    int pad2a8[2];
    float bsc[4];
    float bsr;
    __forceinline Block5() {
        animationScale[0] = 1.0f; animationScale[1] = 1.0f; animationScale[2] = 1.0f;
        applyAnimationTrees = true;
        bsc[0] = 0.0f; bsc[1] = 0.0f; bsc[2] = 0.0f; bsc[3] = 0.0f;
        bsr = 0.0f;
    }
};
struct Block6 {
    double animationSpeed;
    int soundMaterial;
    void *remoteMaterial, *appliedRemoteMaterial;
    bool hasAppliedRemoteMaterial;
    void* umbraProxy;
    int roomId1, roomId2;
    void* lightState;
    __forceinline Block6() {
        animationSpeed = 1.0;
        soundMaterial = -1;
        remoteMaterial = 0;
        appliedRemoteMaterial = 0;
        hasAppliedRemoteMaterial = false;
        umbraProxy = 0;
        roomId1 = -1;
        roomId2 = -1;
        lightState = 0;
    }
};

namespace GraphicsStructures {
class Object;
}
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    Object(const std::wstring& name, unsigned int a, unsigned int b, unsigned int c, bool flag);
    virtual ~Object();
    virtual void UpdateTransforms(); virtual void vf04(); virtual void GetAnimatable(); virtual void GetPlace();
    virtual void GetOrientation(); virtual void GetBounds(); virtual void GetWorldBoundingBoxCorners();
    virtual void GetWorldBoundingSphere();
    std::wstring modelName;
    Hdr hdr;
    Multithreading::SynchSafePointer blueprintRef;
    PartsVec parts;
    RootScale rs;
    VecU renderableNodes, lightNodes, boneNodes, attachedObjects, emitters, physicsNodes, snapToPointNodes, usePointNodes;
    Block1a b1a;
    Block1 b1;
    std::wstring textureVariant;
    VecU animationTrees;
    Elem8Arr arr18c;
    VecU v19c, v1ac;
    Block2 b2;
    VecU v1c4;
    ExportValueArr exportValues;
    struct ExportCopy {};
    ECBase::ECDynArray<ExportCopy> exportCopies;
    DepWrap dw;
    BlendNodeArr blendNodes;
    ClipArr overrideClips, additiveClips;
    VecU boundingShapeObjects;
    Block3 b3;
    VecU dependents;
    Block4 b4;
    Multithreading::SynchSafePointer morphRef;
    Block5 b5;
    Math::VectorUA4f tintColor, variationTint;
    Block6 b6;
};
}

// FUNCTION: 0x0054F990
GraphicsStructures::Object::Object(const std::wstring& name, unsigned int a, unsigned int b, unsigned int c, bool flag)
    : modelName(name), hdr(a, b, c), blueprintRef(0), parts(0), renderableNodes(0), lightNodes(0), boneNodes(0), attachedObjects(0),
      emitters(0), physicsNodes(0), snapToPointNodes(0), usePointNodes(0), animationTrees(0), arr18c(0), v19c(0), v1ac(0),
      v1c4(0), exportValues(0), exportCopies(0), blendNodes(0), overrideClips(0), additiveClips(0),
      boundingShapeObjects(0), dependents(0), morphRef(0),
      tintColor(0.0f, 0.0f, 0.0f, 0.0f), variationTint(1.0f, 1.0f, 1.0f, 1.0f)
{
    Animation::AnimationTask* t = new Animation::AnimationTask((GraphicsStructures::Object*)this);
    b5.animationTask = t;
    b3.flags |= 0x80000;
    b1a.placeChanged = true;
    b1a.flagEF = true;
    if (flag) {
        unsigned int fl = b3.flags;
        b3.flags = fl | 4;
    } else {
        GraphicsStructures::Manager::Get()->Notify((Graphics::IBaseObject*)this);
    }
}
