// 0x004CC020: a second copy of Math::Vector4f::UnitW (the address library lists both under that name; the
// checker binds one symbol to one address, so this one is named by its address)
void* FUN_004CC020();

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static void* UnitW();
    void* AddHomogeneous(void* other);
};
struct VectorUA4f {
    static bool __cdecl NotEqualsHomogeneous(void* a, void* b);
    static bool __cdecl NotEquals4(float* a, float* b);
};
}

struct Quaternion {
    float x, y, z, w;
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static void* __cdecl RotateVector4(void* out, void* q, void* v);
    Quaternion& operator=(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void vf04();
    virtual void vf08(void* p);
    virtual void vf0C(void* p);
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18();
};

class ObjectPlaceable {
public:
    virtual ~ObjectPlaceable();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SetPlace(void* p);
    virtual void vf14();
    virtual void vf18();
    virtual void SetOrientation(void* q);
};

class ObjectChild {
public:
    char pad0[8];
    ObjectPlaceable placeable;
};

class ObjectAttachDependency {
public:
    virtual ~ObjectAttachDependency();
    virtual void GetMemoryFootprint(unsigned int* total, unsigned int* other);
    virtual void RemoveFromFollower();
    virtual void SetTarget(void* target);
    virtual bool Update();
    virtual void vf14();
    virtual void vf18();
    virtual void OnAttached();
    virtual void OnDetached();

    void* target;
    ObjectNode* targetNode;
    char pad1[0x1c];
    bool appliedThisFrame;
    ObjectChild* child;
    Math::Vector4f offsetTranslation;
    Quaternion offsetRotation;
};
}

// FUNCTION: 0x00568DB0
bool GraphicsStructures::ObjectAttachDependency::Update()
{
    if (appliedThisFrame) {
        return true;
    }
    appliedThisFrame = true;
    if (targetNode == 0) {
        return false;
    }
    __declspec(align(16)) Math::Vector4f pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    __declspec(align(16)) Quaternion rot = { 0.0f, 0.0f, 0.0f, 1.0f };
    bool r = targetNode->vf18();
    targetNode->vf08(&pos);
    targetNode->vf0C(&rot);
    if (Math::VectorUA4f::NotEqualsHomogeneous(&offsetTranslation, Math::Vector4f::UnitW())) {
        __declspec(align(16)) Quaternion out;
        if (Math::VectorUA4f::NotEquals4(&rot.x, (float*)FUN_004CC020())) {
            pos.AddHomogeneous(Quaternion::RotateVector4(&out, &rot, &offsetTranslation));
        } else {
            pos.AddHomogeneous(&offsetTranslation);
        }
    }
    if (Math::VectorUA4f::NotEquals4(&offsetRotation.x, (float*)FUN_004CC020())) {
        rot = Quaternion::Multiply(rot, offsetRotation);
    }
    child->placeable.SetPlace(&pos);
    child->placeable.SetOrientation(&rot);
    return r;
}
