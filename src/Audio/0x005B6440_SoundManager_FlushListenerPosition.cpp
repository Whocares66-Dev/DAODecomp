#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)
struct Vec3 {
    float x, y, z;
};

class Vector3 {
public:
    static bool NotEquals(const Vector3* a, const Vector3* b);
};


class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;

    bool FlushListenerPosition();
};

// FUNCTION: 0x005B6440
bool SoundManager::FlushListenerPosition()
{
    EclipsePrivate::CContentRenderer* r = renderer;
    if (r != 0) {
        __declspec(align(16)) Vec3 p;
        p.x = r->listenerPosition.x;
        p.y = r->listenerPosition.y;
        p.z = r->listenerPosition.z;
        if (Vector3::NotEquals((const Vector3*)this, (const Vector3*)&p)) {
            renderer->SetListenerPosition((const float*)this);
            return true;
        }
    }
    return false;
}
