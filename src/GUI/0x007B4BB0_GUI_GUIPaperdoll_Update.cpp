// Candidate for 0x007B4BB0 GUI::GUIPaperdoll::GUIPaperdoll::Update.
#include <xmmintrin.h>
// The shared declarations omit the command state and these static math helpers.
#define Finish() Finish(); bool done
#include "GUI/GUIPaperdoll/Command.h"  // verified class header (tools/adopt.py)
#undef Finish
#define NormalizedOrXAxis(...) NormalizedOrXAxis(__VA_ARGS__); static Math::Vector4f* __cdecl Lerp(Math::Vector4f* out, Math::Vector4f* a, Math::Vector4f* b, float t)
#define NormalizedXYZ(...) NormalizedXYZ(__VA_ARGS__); static float __cdecl DistanceSquared(const Vector4f* a, const Vector4f* b)
#define Negate() Negate(); static Quaternion* __cdecl Slerp(void* out, Quaternion* a, Quaternion* b, float t)
namespace Math { class Vector4f; }
#include "Quaternion.h"  // verified class header (tools/adopt.py)

#undef NormalizedOrXAxis
#undef NormalizedXYZ
#undef Negate

extern "C" int __cdecl rand(void);
void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CameraRig {
public:
    void SetPosition(Math::Vector4f* pos, float blend, int mode);
    void SetOrientation(Quaternion* ori, float blend, int mode);
};

class GameModeController {
public:
    char pad0[0x5C];
    CameraRig* cameraRig;
};

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int Update(float unused);
};

class CCModule {
public:
    char pad0[0x388];
    CCArea* overrideArea;
};

class CCObject {
public:
    void DispatchAnimationEvents(bool soundOnly);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    CCModule* GetModule();
};

class VfxManager {
public:
    static VfxManager* __cdecl Get();
    void Update(float dt, bool forceWhilePaused);
};

class LodManager {
public:
    void Update(float deltaTime);
};
extern LodManager g_lodManager;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    void RemoveAt(unsigned int index);
    static T s_default;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& At0() {
        if (first == 0 || size() == 0) return s_default;
        if (!(size() > 0)) _invalid_parameter_noinfo();
        return *first;
    }
};
}

namespace GUI {
namespace GUIPaperdoll {
class GUIPaperdoll {
public:

    char pad0000[0x5C];
    SmartData::Attribute attr5c;         // +0x5C
    char pad005D[0x140 - 0x5D];
    int field140;                        // +0x140
    SmartData::Attribute attr144;        // +0x144
    char pad0145[0x170 - 0x145];
    __declspec(align(16)) Math::Vector4f v170;                 // +0x170
    Math::Vector4f v180;                 // +0x180
    char pad0190[0x1A0 - 0x190];
    Quaternion v1A0;                     // +0x1A0
    Quaternion v1B0;                     // +0x1B0
    int field1C0;                        // +0x1C0
    char pad01C4[0x1C8 - 0x1C4];
    float field1C8;                      // +0x1C8
    float field1CC;                      // +0x1CC
    char pad01D0[0x2DC - 0x1D0];
    ECBase::ECDynArray<GUI::GUIPaperdoll::Command*> field2DC;  // +0x2DC
    char pad02EC[0x2EC - 0x2E8];
    GUI::GUIPaperdoll::Command* field2EC;     // +0x2EC

    void Update(float dt);

    static float s_cameraBlendExtraSeconds;
};
}
}

__forceinline int RandMod(int n) { return rand() % n; }
__forceinline unsigned int RandModU(unsigned int n) { return (unsigned int)rand() % n; }

// FUNCTION: 0x007B4BB0
void GUI::GUIPaperdoll::GUIPaperdoll::Update(float dt)
{
    if (attr144.Get() != 1) {
        field1CC = field1CC - dt;
    }
    if (field1CC <= 0.0f) {
        int r = RandMod(5) + 0x280;
        if (attr5c.Get() != 0) {
            int* p = (int*)attr5c.Get();
            typedef void (__thiscall *Fn)(void*, int, float, float, int);
            Fn fn = *(Fn*)(*(int*)p + 0xb0);
            fn(p, r, 1.0f, -2.0f, 1);
        }
        unsigned int u = RandModU(0x28);
        field1CC = (float)u + 10.0 + field1CC;
    }
    if (attr5c.Get() != 0) {
        ((CCObject*)attr5c.Get())->DispatchAnimationEvents(false);
    }
    if (field140 == 1) {
        if (field1C0 != 0) {
            Math::Vector4f* pCur = &v170;
            Math::Vector4f* pTgt = &v180;
            float d = Math::Vector4f::DistanceSquared(pTgt, pCur);
            if (!(d < 1e-6f)) {
                float v = field1C8 + dt;
                field1C8 = v;
                float lim = s_cameraBlendExtraSeconds + 4.0;
                if (v > lim) {
                    _mm_store_ps(&pCur->x, _mm_load_ps(&pTgt->x));
                    Quaternion* o1 = &v1A0;
                    o1->x = v1B0.x;
                    o1->y = v1B0.y;
                    o1->z = v1B0.z;
                    o1->w = v1B0.w;
                    field1C0 = 0;
                    field1C8 = 0.0f;
                    g_clientExoApp->gameModeController->cameraRig->SetPosition(&v170, 0.0f, 0);
                    g_clientExoApp->gameModeController->cameraRig->SetOrientation(&v1A0, 0.0f, 0);
                }
                else {
                    v = v / (s_cameraBlendExtraSeconds + 4.0);
                    __declspec(align(16)) Math::Vector4f tmp;
                    Math::Vector4f* lp = Vector3::Lerp(&tmp, pCur, pTgt, v);
                    _mm_store_ps(&pCur->x, _mm_load_ps(&lp->x));
                    Quaternion* o2 = &v1A0;
                    Quaternion* q = Quaternion::Slerp(&tmp, o2, &v1B0, v);
                    o2->x = q->x;
                    o2->y = q->y;
                    o2->z = q->z;
                    o2->w = q->w;
                    g_clientExoApp->gameModeController->cameraRig->SetPosition(&v170, 0.0f, 0);
                    g_clientExoApp->gameModeController->cameraRig->SetOrientation(&v1A0, 0.0f, 0);
                }
            }
        }
        CCModule* module = g_clientExoApp->GetModule();
        module->overrideArea->Update(dt);
    }
    VfxManager::Get()->Update(dt, true);
    g_lodManager.Update(dt);
    if (field2DC.size() != 0) {
        field2DC.At0()->Execute();
        if (!field2DC.At0()->done) {
            if (field2EC == field2DC.At0()) field2EC = 0;
            GUI::GUIPaperdoll::Command* c = field2DC.At0();
            if (c) delete c;
            field2DC.RemoveAt(0);
        }
    }
}

float GUI::GUIPaperdoll::GUIPaperdoll::s_cameraBlendExtraSeconds = 0.0f;
