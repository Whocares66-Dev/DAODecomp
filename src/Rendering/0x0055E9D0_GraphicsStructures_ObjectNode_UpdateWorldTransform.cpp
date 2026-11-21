#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    __forceinline Matrix4x4f& operator=(const Matrix4x4f& s) {
        *(__m128*)&m00 = *(__m128*)&s.m00;
        *(__m128*)&m10 = *(__m128*)&s.m10;
        *(__m128*)&m20 = *(__m128*)&s.m20;
        *(__m128*)&m30 = *(__m128*)&s.m30;
        return *this;
    }
    static Matrix4x4f* Multiply(Matrix4x4f* out, const Matrix4x4f* a, const Matrix4x4f* b);
    static Matrix4x4f* FromScale(Matrix4x4f* out, const void* scale);
    static Matrix4x4f* FromQuaternionTranslation(Matrix4x4f* out, const void* q, const void* translation);
};
}

#include "Quaternion.h"

class Core {
public:
    int pad[4];
    template<class T> void GetVectorRange(T** outBegin, T** outEnd);
};

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode() {}
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void UpdateWorldTransform(void* a1, void* a2, void* a3);
    int pad0[3];                        // +0x04
    Math::Matrix4x4f unk20;             // +0x20
    Math::Matrix4x4f worldMatrix;       // +0x60
    Math::Matrix4x4f modelSpaceMatrix;  // +0xA0
    Vec4 localRotation;                 // +0xE0
    Vec4 faceRotation;                  // +0xF0
    Vec4 restTranslation;               // +0x100
    Vec4 localScale;                    // +0x110
    Vec4 unk120;                        // +0x120
    Vec4 unk130;                        // +0x130
    Vec4 localTranslationSum;           // +0x140
    int pad1;                           // +0x150
    void* owner;                   // +0x154
    int pad2;                           // +0x158
    void* physicsActor;         // +0x15C
    char dirty;                         // +0x160
};
}

__forceinline void CopyMatrix(Math::Matrix4x4f* d, const Math::Matrix4x4f* s)
{
    _mm_store_ps(&d->m00, _mm_load_ps(&s->m00));
    _mm_store_ps(&d->m10, _mm_load_ps(&s->m10));
    _mm_store_ps(&d->m20, _mm_load_ps(&s->m20));
    _mm_store_ps(&d->m30, _mm_load_ps(&s->m30));
}

// FUNCTION: 0x0055E9D0
void GraphicsStructures::ObjectNode::UpdateWorldTransform(void* a1, void* a2, void* a3)
{
    Math::Matrix4x4f* pm;
    float inv = 1.0f;
    int status;
    Math::Matrix4x4f local, scaleM, tmpA, rotM;

    if (physicsActor != 0) {
        typedef int (__thiscall *GetStatus)(void*);
        status = ((GetStatus)(*(void***)physicsActor)[13])(physicsActor);
        if (status == 0) {
            if (dirty != 0) {
            dirty = 0;
            typedef Math::Matrix4x4f* (__thiscall *GetMatrix)(void*, Math::Matrix4x4f*);
            pm = ((GetMatrix)(*(void***)physicsActor)[2])(physicsActor, &scaleM);
            worldMatrix = *pm;
            pm = Math::Matrix4x4f::Multiply(&scaleM, (Math::Matrix4x4f*)a3, &worldMatrix);
            CopyMatrix(&modelSpaceMatrix, pm);
            }
            goto copyA2;
        }
    } else {
        status = -1;
    }

    typedef float (__thiscall *GetScale)(void*);
    inv = 1.0f / ((GetScale)(*(void***)owner)[56])(owner);
    _mm_store_ps(&localTranslationSum.x,
                 _mm_add_ps(_mm_add_ps(_mm_load_ps(&unk120.x), _mm_load_ps(&restTranslation.x)),
                            _mm_load_ps(&unk130.x)));
    Math::Matrix4x4f::FromQuaternionTranslation(&rotM, &Quaternion::Multiply(*(Quaternion*)&faceRotation, *(Quaternion*)&localRotation), &localTranslationSum);
    Math::Matrix4x4f::FromScale(&scaleM, &localScale);
    pm = Math::Matrix4x4f::Multiply(&tmpA, (Math::Matrix4x4f*)a1, &rotM);
    CopyMatrix(&local, pm);
    pm = Math::Matrix4x4f::Multiply(&tmpA, &local, &scaleM);
    worldMatrix = *pm;
    pm = Math::Matrix4x4f::Multiply(&tmpA, (Math::Matrix4x4f*)a3, &worldMatrix);

storeModel:
    CopyMatrix(&modelSpaceMatrix, pm);

copyA2:
    CopyMatrix(&unk20, (Math::Matrix4x4f*)a2);
    if (status == 1) {
        float* m = &local.m00;
        m[0] *= inv;
        m[1] *= inv;
        m[2] *= inv;
        m[4] *= inv;
        m[5] *= inv;
        m[6] *= inv;
        m[8] *= inv;
        m[9] *= inv;
        m[10] *= inv;
        typedef void (__thiscall *SetMatrix)(void*, float*);
        ((SetMatrix)(*(void***)physicsActor)[3])(physicsActor, m);
    }
    {
        ObjectNode** begin;
        ObjectNode** end;
        ((Core*)&pad0[0] + 0)->GetVectorRange(&begin, &end);
        if (begin != end) {
            void** it = (void**)begin;
            do {
                ((ObjectNode*)*it)->UpdateWorldTransform(&worldMatrix, a2, a3);
                it = it + 1;
            } while (it != (void**)end);
        }
    }
}
