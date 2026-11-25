#include "SoundManager.h"
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
struct Vec3 {
    float x, y, z;
};


// FUNCTION: 0x005B5E70
Math::Vector4f* SoundManager::GetListenerPosition(Math::Vector4f* out)
{
    EclipsePrivate::CContentRenderer* r = renderer;
    if (r) {
        out->x = r->listenerPosition.x;
        out->y = r->listenerPosition.y;
        out->z = r->listenerPosition.z;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return (Math::Vector4f*)(out);
}
