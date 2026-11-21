#include <xmmintrin.h>
#include <windows.h>

class Vector3 {
public:
    float x, y, z;
    void* CopyXYZ(void* src);
};

struct __declspec(align(16)) Vector4 {
    Vector3 v;
    float w;
};

class CCPlaceable {
public:
    bool BlocksSight();
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class PhysicsScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual bool vf10(void* out, void* a, void* b, int c, int d);
};

namespace Graphics {
class ISceneInstance {
public:
    PhysicsScene* GetPhysicsScene(int unused);
};
}

namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter() {}
    int unk04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    unsigned int flags;
    int unk24;
    int hitId;
    int unk2c;
    float f30;
    int unk34;
    int unk38;
    int unk3c;
    CollisionOutputParameter() {
        f08 = 0.0f;
        f0c = 0.0f;
        unk3c = 0;
        f10 = 0.0f;
        flags = 0;
        f14 = 0.0f;
        unk24 = 0;
        f18 = 0.0f;
        hitId = -1;
        unk2c = 0;
        f1c = 1.0f;
        unk04 = 0;
        unk34 = -1;
        unk38 = -1;
        f30 = 0.0f;
    }
};
}

class CCArea {
public:
    char pad0[0x62C];
    Graphics::ISceneInstance* scene;

    unsigned char LineOfSight(void* from, void* to, Vector4* out, int ignoreId, int flags);
};

// FUNCTION: 0x0067C3F0
unsigned char CCArea::LineOfSight(void* from, void* to, Vector4* out, int ignoreId, int flags)
{
    int result = 0;
    if (scene != 0) {
        PhysicsScene* ps = scene->GetPhysicsScene(0);
        if (ps != 0) {
            Math::CollisionOutputParameter co;
            if (ps->vf10(&co, from, to, flags, 0)) {
                bool ok = true;
                if (co.flags & 4) {
                    if (co.hitId == ignoreId) {
                        ok = false;
                    } else {
                        CCPlaceable* p = g_clientExoApp->GetPlaceableById(co.hitId);
                        if (p != 0 && !p->BlocksSight()) ok = false;
                    }
                }
                if (ok) {
                    result = 3;
                    if (out != 0) {
                        Vector4 tmp;
                        Vector3 src;
                        src.x = co.f08;
                        src.y = co.f0c;
                        src.z = co.f10;

                        tmp.v.CopyXYZ(&src);
                        *(__m128*)out = *(__m128*)&tmp;
                    }
                }
            }
        }
    }
    return result == 0;
}



