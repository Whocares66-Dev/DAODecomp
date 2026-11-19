// Candidate for 0x0055E310 GraphicsStructures::ObjectNode::CreatePhysicsActors.

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float *pos4) = 0;
    virtual void GetWorldRotation(float *quat4) = 0;
    virtual void UpdateAndGetWorldTranslation(float *pos4) = 0;
    virtual void UpdateAndGetWorldRotation(float *quat4) = 0;
    virtual void EnsureTransformsUpdated() = 0;
    virtual void GetVertexStreamMask() = 0;
    virtual void GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float *bind16, float *inverseBind16) = 0;
    virtual void *GetName() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(void* outMatrix) = 0;
    virtual void GetPhysicsActor() = 0;
    virtual void GetOwnerSimulatable() = 0;
    virtual void ClearPhysicsActor() = 0;
    virtual void MarkPhysicsMoved() = 0;
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused) = 0;
    virtual void GetOrCreateVector4ArrayParameter() = 0;
    virtual int SetVector4ArrayParameter(void *thisAt8, const wchar_t *name, void *values) = 0;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int *a, int *b) = 0;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

// stand-in: the physics scene; slot 3 creates the actor
class PhysicsScene {
public:
    virtual ~PhysicsScene() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void *CreateActor(void *description, void *name, bool flag);
};

// stand-in for the object that sits at owner+8; slot 41 (0xa4) gives flags
class OwnerSub {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28();
    virtual unsigned char GetFlags();
};

class ObjectNodeBlueprint {
public:
    char pad0[0x11c];
    void *physicsDescription;
};

namespace GraphicsStructures {
class ObjectNode;

struct ChildList {
    int unk0;
    int first;
    int last;
    int Size() { return first == 0 ? 0 : (last - first) >> 2; }
};

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *pos4);
    virtual void GetWorldRotation(float *quat4);
    virtual void UpdateAndGetWorldTranslation(float *pos4);
    virtual void UpdateAndGetWorldRotation(float *quat4);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float *bind16, float *inverseBind16);
    virtual void *GetName();
    virtual void GetWorldMatrix(void *outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused);
    virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void *thisAt8, const wchar_t *name, void *values);
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void GetKind();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void *physicsScene);
    virtual void AttachPhysicsActors(void *physicsScene);
    virtual void DetachPhysicsActors(void *arg);
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void *visitor);
    virtual void GetWorldTranslationXYZ(float *xyz);
    virtual void CopyLocalTransformFrom(const void *other);
    virtual void GetSimulatableNode();
    virtual void SetOwner(void *owner);

    ChildList children;          // +0x10
    char pad1[0x154 - 0x1C];
    void *owner;                 // +0x154
    char pad2[0x174 - 0x158];
    ObjectNodeBlueprint *blueprint;  // +0x174

    void SetPhysicsActor(void *actor);
};
}

// FUNCTION: 0x0055E310
void GraphicsStructures::ObjectNode::CreatePhysicsActors(void *physicsScene)
{
    int count = children.Size();
    for (int i = 0; i < count; ++i) {
        ObjectNode **slot = ((unsigned)i < (unsigned)children.Size()) ? ((ObjectNode **)children.first + i) : &ECBase::ECDynArray<ObjectNode *>::s_default;
        (*slot)->CreatePhysicsActors(physicsScene);
    }
    if (blueprint->physicsDescription != 0) {
        unsigned char flags = ((OwnerSub *)((char *)owner + 8))->GetFlags();
        PhysicsScene *scene = (PhysicsScene *)physicsScene;
        bool flag = (flags & 0x40) > 0;
        void *actor = scene->CreateActor(blueprint->physicsDescription, GetName(), flag);
        SetPhysicsActor(actor);
    }
}
