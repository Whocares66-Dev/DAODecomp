struct Vec3 {
    float x, y, z;
};

class Vector3 {
public:
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void SetListenerPosition(void* p);
    char pad0[0xC];
    Vec3 pos;
};
}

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
        p.x = r->pos.x;
        p.y = r->pos.y;
        p.z = r->pos.z;
        if (Vector3::NotEquals((const Vector3*)this, (const Vector3*)&p)) {
            renderer->SetListenerPosition(this);
            return true;
        }
    }
    return false;
}
