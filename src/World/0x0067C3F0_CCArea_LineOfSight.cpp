#include <xmmintrin.h>
#include <windows.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Math/VectorUA4f.h"
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)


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

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    if (src) {
        Math::CollisionOutputParameter* s = (Math::CollisionOutputParameter*)src;
        unk4 = s->unk4;
        f8 = s->f8; fC = s->fC; f10 = s->f10;
        f14 = s->f14; f18 = s->f18; f1C = s->f1C;
        i20 = s->i20; i24 = s->i24; i28 = s->i28;
        i2C = s->i2C; f30 = s->f30;
        i34 = s->i34; i38 = s->i38; i3C = s->i3C;
    } else {
        f8 = 0.0f;
        fC = 0.0f;
        i3C = 0;
        f10 = 0.0f;
        i20 = 0;
        f14 = 0.0f;
        i24 = 0;
        f18 = 0.0f;
        i28 = -1;
        i2C = 0;
        f1C = 1.0f;
        const_cast<int&>(unk4) = 0;
        i34 = -1;
        i38 = -1;
        f30 = 0.0f;
    }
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
        PhysicsScene* ps = static_cast<PhysicsScene*>(scene->GetPhysicsScene(0));
        if (ps != 0) {
            Math::CollisionOutputParameter co(0);
            if (ps->vf10(&co, from, to, flags, 0)) {
                bool ok = true;
                if (co.i20 & 4) {
                    if (co.i28 == ignoreId) {
                        ok = false;
                    } else {
                        CCPlaceable* p = g_clientExoApp->GetPlaceableById(co.i28);
                        if (p != 0 && !p->BlocksSight()) ok = false;
                    }
                }
                if (ok) {
                    result = 3;
                    if (out != 0) {
                        Vector4 tmp;
                        Vector3 src;
                        src.x = co.f8;
                        src.y = co.fC;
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



