#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
struct Vec3 {
    float x, y, z;
};

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    Vec3* GetListenerPosition(Vec3* out);
};

// FUNCTION: 0x005B5E70
Vec3* SoundManager::GetListenerPosition(Vec3* out)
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
    return out;
}
