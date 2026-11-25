#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "AnimModelLods.h"
#include "SoundEmitter.h"
#include "AnimBase.h"
#include <xmmintrin.h>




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




// FUNCTION: 0x00A5CDF0
bool AnimBase::SetPosition(Math::Vector4f* position)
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

