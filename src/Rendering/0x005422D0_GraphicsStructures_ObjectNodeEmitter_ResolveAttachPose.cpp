#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    static void* UnitW();
};
}

namespace std {
template<class T> class vector {
public:
    __declspec(noinline) vector(unsigned int n) { begin = 0; end = 0; cap = 0; }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void* pad;
    void* begin;
    void* end;
    void* cap;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    ECDynArray() : std::vector<void*>(0) {}
    void* operator=(void* other);
    static T s_default;
    __forceinline unsigned size() { if (begin == 0) return 0; return ((int)end - (int)begin) >> 2; }
    __forceinline T& operator[](unsigned i) { return begin && i < size() ? ((T*)begin)[i] : s_default; }
};
}

namespace GraphicsStructures {

class Object;
class ObjectNode;

class Dependency {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18();
    char pad0[4];
    ObjectNode* node;
};

class ObjectNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void GetWorldRotation(float* q);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void GetWorldTranslationXYZ(float* v);
    char pad0[0x150];
    Object* owner;
};

class Object {
public:
    int pad0[0x1f8 / 4];
    ECBase::ECDynArray<Dependency*> dependencies;
};

}
class Vector3 {
public:
    float x, y, z;
    Vector3() { x = 0.0; y = 0.0; z = 0.0; }
    static Vector3* Zero() {
        static Vector3 s_vector;
        return &s_vector;
    }
};

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    char pad0[0x154];
    Object* owner;
    char pad1[0x470 - 0x158];
    __m128 inheritPosition;
    char pad2[0x4a0 - 0x480];
    __m128 inheritRotation;

    void ResolveAttachPose(Object* parentObject);
};

}

// FUNCTION: 0x005422D0
void GraphicsStructures::ObjectNodeEmitter::ResolveAttachPose(Object* parentObject)
{
    ECBase::ECDynArray<Dependency*> deps;
    ECBase::ECDynArray<Dependency*>* dp = &deps;
    if (parentObject) dp->operator=(&parentObject->dependencies); else dp->operator=(&owner->dependencies);
    unsigned int count = deps.size();
    unsigned int i = 0;
    if (count > 0) do {
        Dependency* dep = deps[i];
        if (dep != 0 && dep->vf18()) {
            ObjectNode* node = dep->node;
            if (node != 0) {
                if (parentObject == 0) {
                    this->ResolveAttachPose(node->owner);
                } else {
                    node->GetWorldTranslationXYZ((float*)&this->inheritPosition);
                    node->GetWorldRotation((float*)&this->inheritRotation);
                }
                return;
            }
        }
        ++i;
    } while (i < count);
    *(__m128*)&this->inheritPosition = *(__m128*)Vector3::Zero();
    float* u = (float*)Math::Vector4f::UnitW();
    ((float*)&this->inheritRotation)[0] = u[0];
    ((float*)&this->inheritRotation)[1] = u[1];
    ((float*)&this->inheritRotation)[2] = u[2];
    ((float*)&this->inheritRotation)[3] = u[3];
}
