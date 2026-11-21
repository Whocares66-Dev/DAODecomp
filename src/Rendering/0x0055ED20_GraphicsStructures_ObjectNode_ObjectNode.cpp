#include <xmmintrin.h>

namespace std {
class wstring;
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    unsigned int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace Math {
class __declspec(align(16)) Matrix4x4f {
public:
    __m128 row[4];
    static const Matrix4x4f& GetIdentity();
};
struct Vector4f {
    float x, y, z, w;
    __forceinline Vector4f(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
}

typedef std::vector<Math::Vector4f> Vector4Array;

class Vector3 {
public:
    float x, y, z;
    __forceinline Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static __forceinline const Vector3& Zero()
    {
        static Vector3 s_vector;
        return s_vector;
    }
};

struct __declspec(align(16)) Vector3f {
    float x, y, z;
    __forceinline Vector3f() : x(0.0f), y(0.0f), z(0.0f) {}
    __forceinline Vector3f(const Vector3& v) : x(v.x), y(v.y), z(v.z) {}
};

namespace Graphics {
class MaterialObjectInstance;
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual int* GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float*) = 0;
    virtual void GetWorldRotation(float*) = 0;
    virtual void UpdateAndGetWorldTranslation(float*) = 0;
    virtual void UpdateAndGetWorldRotation(float*) = 0;
    virtual void EnsureTransformsUpdated() = 0;
    virtual int* GetVertexStreamMask() = 0;
    virtual int* GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float*, float*) = 0;
    virtual std::wstring* GetName() = 0;
    virtual void vf2C();
    virtual void vf30();
};
}

namespace Physics {
class PhysicsObject;
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(float* matrix16) = 0;
    virtual int GetPhysicsActor() = 0;
    virtual void* GetOwnerSimulatable() = 0;
    virtual void ClearPhysicsActor() = 0;
    virtual void MarkPhysicsMoved();
    virtual void Update();
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
    virtual void SetFaceFXTransform(const float*, const float*, int) = 0;
    virtual Vector4Array* GetOrCreateVector4ArrayParameter(const std::wstring& name) = 0;
    virtual void* SetVector4ArrayParameter(void* name, void* values) = 0;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
}

namespace GraphicsStructures {
class Object;
class ObjectNodeBlueprint;
struct BoundSphere;
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(Object* owner, ObjectNodeBlueprint* blueprint);
    virtual ~ObjectNode();
    virtual int* GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *pos4);
    virtual void GetWorldRotation(float *quat4);
    virtual void UpdateAndGetWorldTranslation(float *pos4);
    virtual void UpdateAndGetWorldRotation(float *quat4);
    virtual void EnsureTransformsUpdated();
    virtual int* GetVertexStreamMask();
    virtual int* GetLocalTranslation();
    virtual void GetBindMatrices(float *bind16, float *inverseBind16);
    virtual std::wstring* GetName();
    virtual void GetWorldMatrix(float* matrix16);
    virtual int GetPhysicsActor();
    virtual void* GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused);
    virtual Vector4Array* GetOrCreateVector4ArrayParameter(const std::wstring& name);
    virtual void* SetVector4ArrayParameter(void* name, void* values);
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void GetKind();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void SetRoom(void* room);
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose(void* parentMatrix);
    virtual bool ApplyMorph(void* morph, int arg2, int mode);
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void *physicsScene);
    virtual void AttachPhysicsActors(void *physicsScene);
    virtual void DetachPhysicsActors(void *arg);
    virtual bool IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void *visitor);
    virtual void GetWorldTranslationXYZ(float *xyz);
    virtual void CopyLocalTransformFrom(const void *other);
    virtual Physics::ISimulatableNode* GetSimulatableNode();
    virtual void SetOwner(void *owner);

    std::vector<ObjectNode*> children;  // +0x10
    char pad20[0x60 - 0x20];
    Math::Matrix4x4f worldMatrix;  // +0x60
    Math::Matrix4x4f modelSpaceMatrix;
    Math::Vector4f localRotation;  // +0xe0
    Math::Vector4f faceRotation;  // +0xf0
    Math::Vector4f restTranslation;  // +0x100
    Math::Vector4f localScale;  // +0x110
    Vector3f unk120;  // +0x120
    Vector3f unk130;  // +0x130
    Vector3f localTranslationSum;  // +0x140
    Graphics::MaterialObjectInstance *materialInstance;  // +0x150
    Object *owner;  // +0x154
    int unk158;  // +0x158
    Physics::PhysicsObject *physicsActor;  // +0x15c
    char dirty;  // +0x160
    BoundSphere *boundSphere;  // +0x164
    int roomId;  // +0x168
    void *drawBatch;  // +0x16c
    ObjectNode *parent;  // +0x170
    ObjectNodeBlueprint *blueprint;  // +0x174
    char instantiated;  // +0x178
    unsigned char baked;  // +0x179
};
}

// FUNCTION: 0x0055ED20
GraphicsStructures::ObjectNode::ObjectNode(Object* owner, ObjectNodeBlueprint* blueprint)
    : children(0),
      localRotation(0.0f, 0.0f, 0.0f, 1.0f),
      faceRotation(0.0f, 0.0f, 0.0f, 1.0f),
      restTranslation(0.0f, 0.0f, 0.0f),
      localScale(0.0f, 0.0f, 0.0f),
      unk120(Vector3::Zero()), unk130(Vector3::Zero()),
      materialInstance(0), owner(owner), unk158(1), physicsActor(0), dirty(0),
      boundSphere(0), roomId(-1), drawBatch(0), parent(0), blueprint(blueprint), baked(0)
{
    const Math::Matrix4x4f& id = Math::Matrix4x4f::GetIdentity();
    worldMatrix.row[0] = id.row[0];
    worldMatrix.row[1] = id.row[1];
    worldMatrix.row[2] = id.row[2];
    worldMatrix.row[3] = id.row[3];
}

