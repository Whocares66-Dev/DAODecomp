extern "C" void __cdecl _invalid_parameter_noinfo(void);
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
    int unk0;
    T* first;
    T* last;
    T* capacity;
    int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& at(unsigned i) {
        if (!(i < (unsigned)size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < (unsigned)size()) return at(i);
        return s_default;
    }
    static T s_default;
};
}

namespace GraphicsStructures {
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

    ECBase::ECDynArray<ObjectNode*> children;
    char pad1[0x154 - 0x20];
    void* owner;
};
}
// FUNCTION: 0x0055E6C0
void GraphicsStructures::ObjectNode::SetOwner(void* o)
{
    owner = o;
    unsigned count = children.size();
    unsigned i = 0;
    if (i < count) { do { children[i]->SetOwner(o); ++i; } while (i < count); }
}
