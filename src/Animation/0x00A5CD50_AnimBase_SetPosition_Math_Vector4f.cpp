#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class Vector3 {
public:
    static bool NotEquals(const void* a, const void* b);
};

class Model {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SetPosition(Math::Vector4f* position);  // slot 5 (+0x14)
};

class ModelLods {
public:
    int pad0;
    Model* currentModel;  // +4
};

class VoiceEmitter {
public:
    char pad0[0x1d];
    unsigned char dirty;  // +0x1d
    char pad1[0x30 - 0x1e];
    Math::Vector4f position;  // +0x30
};

class AnimBase {
public:
    bool SetPosition(Math::Vector4f* position);
    char pad0[0x18];
    ModelLods* modelLods;  // +0x18
    char pad1[0x1a8 - 0x1c];
    unsigned char voiceAtListener;  // +0x1a8
    char pad2[7];
    VoiceEmitter* voiceEmitter;  // +0x1b0
};

// FUNCTION: 0x00A5CD50
bool AnimBase::SetPosition(Math::Vector4f* position)
{
    bool result = false;
    Model* m = modelLods->currentModel;
    if (m != 0) {
        m->SetPosition(position);
        result = true;
    }
    VoiceEmitter* e = voiceEmitter;
    if (e != 0 && !voiceAtListener) {
        __m128 p = *(const __m128*)position;
        Math::Vector4f v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.8f;
        *(__m128*)&v = _mm_add_ps(p, *(const __m128*)&v);
        if (Vector3::NotEquals(&e->position, &v)) {
            *(__m128*)&e->position = *(__m128*)&v;
            e->dirty = 1;
        }
    }
    return result;
}
