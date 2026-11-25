#include "AnimModelLods.h"
#include "SoundEmitter.h"

// FUNCTION: 0x00A5CD50
bool AnimBase::SetPosition(Math::Vector4f* position)
{
    bool result = false;
    Graphics::IBaseObject* m = modelLods->currentModel;
    if (m != 0) {
        m->SetPlaceXYZ(&position->x);
        result = true;
    }
    SoundEmitter* e = voiceEmitter;
    if (e != 0 && !voiceAtListener) {
        __m128 p = position->v;
        Math::Vector4f v(0.0f, 0.0f, 1.8f);
        v.v = _mm_add_ps(p, v.v);
        e->SetPosition(v);
    }
    return result;
}
