#include <xmmintrin.h>

// Stand-in for the subobject embedded at Lod+0x70 (vftable at its start).
class LodModelSub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual int GetModelLevel();
};

class Lod {
public:
    int pad0[0x1c];
    LodModelSub model;
};

struct AISubObject {
    void* vptr;
};

struct AICreature {
    void* vptr;
    char pad0[0x6c];
    AISubObject sub70;
};

typedef int (__thiscall *AIVirtFn)(void*);

class CCreature;

class CCObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual CCreature* vf10();
    int pad0[(0x120 - 4) / 4];
    float pos0;
    float pos1;
    float pos2;
    int pad1[(0x1ac - 0x12c) / 4];
    bool unk1AC;
};

class CCreature {
public:
    int pad0[0xcfc / 4];
    bool unk_cfc;
};

class CFocusState {
public:
    int pad0[0x550 / 4];
    __m128 pos;
};

class CControlledArea {
public:
    int pad0[0x658 / 4];
    CFocusState* focus;
};

class CClientExoApp {
public:
    CControlledArea* GetControlledCreatureArea();
};

extern CClientExoApp* g_clientExoApp;

struct Vec4f {
    float x, y, z, w;
};

namespace Math {
namespace Vector4f {
float __cdecl DistanceSquaredXY(float* a, float* b);
}
}

// From src/Game/0x007C4990_Lod_IsModelLevelAtMost2.cpp
// FUNCTION: 0x007C4990
unsigned char __cdecl Lod_IsModelLevelAtMost2(void *object)
{
    return ((Lod*)object)->model.GetModelLevel() <= 2;
}

// From src/Game/0x007C49B0_AI_AdjustAILevelForBand.cpp
// FUNCTION: 0x007C49B0
int __cdecl AI_AdjustAILevelForBand(void* creature, int baseLevel)
{
    int level = baseLevel;
    AICreature* c = (AICreature*)creature;
    int r = ((AIVirtFn)(*(void***)c)[0x1d0 / 4])(c);
    if (r == 0) {
        int s = ((AIVirtFn)(*(void***)&c->sub70)[0x64 / 4])(&c->sub70);
        switch (s) {
        case 0:
            level = level + 2;
            break;
        case 2:
            level = level + 1;
            break;
        }
    } else {
        level = level - 1;
    }
    int u = ((level <= 0) - 1) & level;
    if (u >= 4) {
        u = 4;
    }
    return u;
}

// From src/Game/0x007C4AE0_IsObjectNearCameraFocus.cpp
// FUNCTION: 0x007C4AE0
bool __cdecl IsObjectNearCameraFocus(CCObject* obj)
{
    bool result = false;
    if (obj->unk1AC == result) {
        goto done;
    }
    if (obj->vf10() != 0 && obj->vf10()->unk_cfc == result) {
        goto done;
    }
    {
        CControlledArea* area = g_clientExoApp->GetControlledCreatureArea();
        if (area != 0 && area->focus != 0) {
            Vec4f v;
            *(__m128*)&v = area->focus->pos;
            float d = Math::Vector4f::DistanceSquaredXY((float*)&v, &obj->pos0);
            result = d < 2500.0f;
        }
    }
done:
    return result;
}
