#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    __forceinline Vector4f() {}
    __forceinline Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
}

class Vector3 {
public:
    float x, y, z;
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

class AnimModel {
public:
    virtual ~AnimModel();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void SetPositionVec(Math::Vector4f* v);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class SoundEmitter {
public:
    char pad0[0x1d];
    unsigned char dirty;
    char pad1[0x30 - 0x1e];
    Math::Vector4f position;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x1a8 - 0x1c];
    bool voiceAtListener;
    char pad2[0x1b0 - 0x1a9];
    SoundEmitter* voiceEmitter;

    bool SetPosition(Vector3* position);
};

// FUNCTION: 0x00A5CDF0
bool AnimBase::SetPosition(Vector3* position)
{
    Math::Vector4f p;
    bool result = false;
    AnimModelLods* lods = modelLods;
    if (lods->currentModel != 0) {
        AnimModel* model = (AnimModel* volatile&)lods->currentModel;
        p.x = position->x;
        p.y = position->y;
        p.z = position->z;
        p.w = 1.0f;
        model->SetPositionVec(&p);
        result = true;
    }
    SoundEmitter* emitter = voiceEmitter;
    if (emitter != 0 && !voiceAtListener) {
        __m128 cur = *(__m128*)position;
        p.x = 0.0;
        p.y = 0.0;
        p.z = 1.8f;
        cur = _mm_add_ps(cur, *(__m128*)&p);
        *(__m128*)&p = cur;
        if (Vector3::NotEquals((Vector3*)&emitter->position, (Vector3*)&p)) {
            Math::Vector4f* dst = &emitter->position;
            *(__m128*)dst = *(__m128*)&p;
            emitter->dirty = 1;
        }
    }
    return result;
}

