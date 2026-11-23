#include "../../include/EC/IndoorStreamPolicy.h"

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


// From src/World/0x005D3F20_EC_IndoorStreamPolicy_IndoorStreamPolicy.cpp
// FUNCTION: 0x005D3F20
EC::IndoorStreamPolicy::IndoorStreamPolicy(float nearDistance, float farDistance) : ILayoutPolicy(4)
{
    nearSq = nearDistance * nearDistance;
    nearDistance = farDistance - 4.0;
    unkC = nearDistance * nearDistance;
    nearDistance = farDistance + 4.0;
    unk10 = nearDistance * nearDistance;
}

// From src/World/0x005D3FA0_EC_IndoorStreamPolicy_Decide.cpp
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
    float d = c->box120.DistanceSquared((const Math::Vector4f*)&p);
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

