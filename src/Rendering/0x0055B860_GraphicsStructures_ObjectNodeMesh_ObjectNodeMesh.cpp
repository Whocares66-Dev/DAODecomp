namespace std {
template<class T> class vector {
public:
    vector(unsigned int n = 0);
    ~vector();
    int pad[4];
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    int pad[2];
};
}

class Stub {
public:
    Stub();
    void ClearDword_0x0();
};

namespace Physics {
class ISimulatableNode { public:
 virtual ~ISimulatableNode(); virtual void GetWorldMatrix(float*); virtual int GetPhysicsActor(); virtual void GetOwnerSimulatable(); virtual void ClearPhysicsActor(); virtual void MarkPhysicsMoved(); virtual void Update();
}; }
namespace Graphics {
class IAnimatableNode { public:
 virtual ~IAnimatableNode(); virtual void GetModelSpaceMatrix(); virtual void GetWorldTranslation(float*); virtual void GetWorldRotation(float*); virtual void UpdateAndGetWorldTranslation(float*); virtual void UpdateAndGetWorldRotation(float*); virtual void EnsureTransformsUpdated(); virtual void GetVertexStreamMask(); virtual void GetLocalTranslation(); virtual void GetBindMatrices(float*, float*); virtual void* GetName(); virtual void vf2C(); virtual void vf30();
};
class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(int*, int*); };
class IRenderableNode { public:
 IRenderableNode() : i18c(-1) { i1a0=0; i1a4=0x20000; i1a8=-1; }
 virtual int GetPrimitiveCount(); virtual void GetVertexCount();
 Stub stub184; int i188; int i18c; std::vector<unsigned int> vec190; int i1a0; int i1a4; int i1a8;
}; }
namespace FacialAnimation { class IFaceAnimatableNode { public:
 virtual ~IFaceAnimatableNode(); virtual void SetFaceFXTransform(const float*, const float*, int); virtual void GetOrCreateVector4ArrayParameter(); virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*);
}; }

namespace GraphicsStructures {
class IObjectNodeMesh {
public:
    virtual ~IObjectNodeMesh();
    virtual void * LockVertexBuffer(void**, unsigned int*);
};

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual void GetKind(); virtual void* GetExportValue(int, unsigned char*); virtual void SetRoom(); virtual void vf40(); virtual void UpdateWorldTransform(); virtual void UpdateBindPose(); virtual void ApplyMorph(); virtual void BakeWorldPlacement(); virtual void CreatePhysicsActors(void*); virtual void AttachPhysicsActors(void*); virtual void DetachPhysicsActors(void*); virtual void IsWorldPlacementBaked(); virtual void AttachToObject(); virtual void ClearAttachDependency(); virtual void DeleteAttachDependency(); virtual void CollectResourceFootprint(void*); virtual void GetWorldTranslationXYZ(float*); virtual void CopyLocalTransformFrom(const void*); virtual void GetSimulatableNode(); virtual void SetOwner(void*);
    virtual ~ObjectNode(); virtual void GetModelSpaceMatrix(); virtual void GetWorldTranslation(float*); virtual void GetWorldRotation(float*); virtual void UpdateAndGetWorldTranslation(float*); virtual void UpdateAndGetWorldRotation(float*); virtual void EnsureTransformsUpdated(); virtual void GetBindMatrices(float*,float*); virtual void GetWorldMatrix(float*); virtual void GetOwnerSimulatable(); virtual void MarkPhysicsMoved(); virtual void SetFaceFXTransform(const float*,const float*,int); virtual void GetOrCreateVector4ArrayParameter(); virtual int SetVector4ArrayParameter(void*,const wchar_t*,void*);
    char padObj[0x180 - 0x10];
};

class ObjectNodeBlueprint {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C(int);
    virtual void vfA0();
    virtual unsigned char vfA4();
    virtual bool vfA8();
    virtual unsigned char vfAC();
};

class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode, public IObjectNodeMesh {
public:
    ObjectNodeMesh(void* owner, void* blueprint);
    virtual ~ObjectNodeMesh();
    virtual void* LockVertexBuffer(void**, unsigned int*);
    virtual void UpdateWorldTransform(); virtual void ApplyMorph(); virtual void BakeWorldPlacement(); virtual void CollectResourceFootprint(void*); virtual void GetMemoryFootprint(int*, int*); virtual int GetPrimitiveCount(); virtual void GetVertexCount();
    int i1b0;
    short s1b4;
    short s1b6;
    void* ptr1b8;
    int i1bc;
    Multithreading::SynchSafePointer<void> ssp1c0;
    unsigned char field1c8;
    bool cutAwayOverride;
    unsigned char field1ca;
};
}

// FUNCTION: 0x0055B860
GraphicsStructures::ObjectNodeMesh::ObjectNodeMesh(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint), i1b0(0), s1b4(0), s1b6(0), ptr1b8(0), i1bc(0), ssp1c0(0)
{
    field1c8 = ((ObjectNodeBlueprint*)blueprint)->vfA4();
    cutAwayOverride = ((ObjectNodeBlueprint*)blueprint)->vfA8();
    field1ca = ((ObjectNodeBlueprint*)blueprint)->vfAC();
    if (cutAwayOverride == true) {
        (*(void (__thiscall **)(void*, int))(*(char**)((char*)owner + 8) + 0x9c))((char*)owner + 8, 8);
    }
    if (field1ca == 1) {
        (*(void (__thiscall **)(void*, int))(*(char**)((char*)owner + 8) + 0x9c))((char*)owner + 8, 0x10);
    }
}

