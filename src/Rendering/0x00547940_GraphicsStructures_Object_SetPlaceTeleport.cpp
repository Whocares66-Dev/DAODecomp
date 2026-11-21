#include <xmmintrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    void UpdateMotionFrames(bool flag);
};
}

namespace Physics {
class PhysicsObject {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void SetPosition(const void* position) = 0;
};
}

namespace std {
template<class T> struct vector {
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned int count() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline T& checked(unsigned i) {
        if (!(i < count())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < count()) {
            return checked(i);
        }
        return s_default;
    }
};
}

namespace GraphicsStructures {
class Object {
public:
    void SetPlaceTeleport(const Math::Vector4f* place);
    void EnsureTransformsUpdated();
    int pad0[0x9c/4];
    std::vector<ObjectNodeEmitter*> emitters;
    int padA4[(0xe4-0xa4)/4];
    bool placeChanged;
    bool transformsPending;
    char padE6[0xf8-0xe6];
    Math::Vector4f currentPlace;
    Math::Vector4f lastPlace;
    int pad118[(0x1b4-0x118)/4];
    Physics::PhysicsObject* physicsObject;
};
}

template<class T> __forceinline T& FieldAt(void* self, int off)
{
    return *(T*)((char*)self + off);
}

__declspec(align(16)) struct AlignedVec4f {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x00547940
void GraphicsStructures::Object::SetPlaceTeleport(const Math::Vector4f* place)
{
    void* self = this;
    Math::Vector4f* pVVar1 = &currentPlace;
    if (pVVar1 != place) {
        *pVVar1 = *place;
    }
    placeChanged = true;
    transformsPending = true;
    if (physicsObject != 0) {
        Math::Vector4f& last = lastPlace;
        float fVar3 = last.w != 0.0f ? 1.0f / last.w : 1.0f;
        AlignedVec4f B;
        B.x = last.x * fVar3;
        B.y = last.y * fVar3;
        B.z = last.z * fVar3;
        float inv = place->w != 0.0f ? 1.0f / place->w : 1.0f;
        AlignedVec4f A;
        A.x = place->x * inv;
        A.y = place->y * inv;
        A.z = place->z * inv;
        *(__m128*)&B = _mm_sub_ps(*(__m128*)&A, *(__m128*)&B);
        Physics::PhysicsObject* phys = physicsObject;
        phys->SetPosition(&B);
    }
    typedef std::vector<GraphicsStructures::ObjectNodeEmitter*> EmitterVec;
    if (emitters.count() != 0) {
        transformsPending = true;
        ((GraphicsStructures::Object*)((char*)self - 8))->EnsureTransformsUpdated();
        unsigned int uVar4 = 0;
        while (uVar4 < emitters.count()) {
            GraphicsStructures::ObjectNodeEmitter*& e = emitters[uVar4];
            e->UpdateMotionFrames(true);
            uVar4 = uVar4 + 1;
        }
    }
    if (&lastPlace != pVVar1) {
        Math::Vector4f& last = lastPlace;
        int* dst = (int*)&last;
        int* src = (int*)pVVar1;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
}
