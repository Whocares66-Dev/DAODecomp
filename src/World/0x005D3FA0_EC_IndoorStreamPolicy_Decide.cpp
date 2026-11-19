#include <xmmintrin.h>

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class IFoo {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14();
    virtual bool vf15(int v);
};

class Holder {
public:
    char pad0[0x68];
    IFoo* obj68;
};

class Layout {
public:
    char pad0[0x4e0];
    Holder* holder4e0;
    char pad1[0x550 - 0x4e4];
    Vec4 vec550;
};

namespace Math {
class AABB {
public:
    float DistanceSquared(const Vec4* p);
};
}

class Chunk {
public:
    char pad0[0x14];
    int unk14;
    char pad1[0x120 - 0x18];
    Math::AABB box120;
};

class ILayoutPolicy {
public:
    ILayoutPolicy() { baseUnk4 = 4; }
    virtual ~ILayoutPolicy() {}
    virtual void Decide() = 0;
    int baseUnk4;
};

namespace EC {
class IndoorStreamPolicy : public ILayoutPolicy {
public:
    IndoorStreamPolicy(float nearDistance, float farDistance);
    virtual ~IndoorStreamPolicy() {}
    virtual void Decide(Layout* a, int b, Chunk* c, int* out);
    float nearSq;
    float unkC;
    float unk10;
};
}

// FUNCTION: 0x005D3FA0
void EC::IndoorStreamPolicy::Decide(Layout* a, int b, Chunk* c, int* out)
{
    if (a != 0 && a->holder4e0 != 0) {
        IFoo* f = a->holder4e0->obj68;
        if (f != 0) {
            int arg = c->unk14;
            if (f->vf15(arg)) {
                *out = 4;
                return;
            }
        }
    }
    Vec4 p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    if (a != 0)
        *(__m128*)&p = *(__m128*)&a->vec550;
    float d = c->box120.DistanceSquared(&p);
    float lo = unkC;
    float hi = unk10;
    if (d < nearSq) {
        *out = 5;
        return;
    }
    if (lo > d) {
        *out = 4;
        CClientExoApp* app = g_clientExoApp;
        if (app != 0) {
            GameModeController* gmc = app->gameModeController;
            if (gmc != 0 && gmc->GetGameMode() == 9)
                *out = 5;
        }
    } else {
        if (hi < d)
            *out = 3;
        else
            *out = 1;
    }
}
