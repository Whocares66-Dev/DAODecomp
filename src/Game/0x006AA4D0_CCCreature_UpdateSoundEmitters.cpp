#include <xmmintrin.h>
#define Vector3 PathfindingVector3
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)
#undef Vector3

namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
}

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    void* NormalizedW(float* source);
};
}

class Vector3 {
public:
    float x, y, z;
    static bool __cdecl NotEquals(const Vector3* a, const Vector3* b);
};

namespace Graphics { class IBaseObject {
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
    virtual float* GetPlace(float* out);
}; }

class AnimBase {
public:
    float* GetPosition(float* out);
};

class AnimBaseWield : public AnimBase {
public:
    char pad0[0x10];
    unsigned int flags;
    Graphics::IBaseObject* GetWeapon(int slot);
};

namespace SmartData { class Attribute {
public:
    int pad[4];
    unsigned int Get();
};

}
class SoundEmitter {
public:
    char pad0[0x1D];
    unsigned char dirty;       // 0x1D
    char pad1[0x30 - 0x1E];
    Math::Vector4f position;   // 0x30
    char pad2[0x60 - 0x40];
    void SetReverbPresetName(const std::wstring& name);
    __forceinline void SetPosition(Math::Vector4f& p) { if (Vector3::NotEquals((Vector3*)&position, (Vector3*)&p)) { *(__m128*)&position = *(__m128*)&p; dirty = 1; } }
};

class CCArea {
public:
    int pad0;
    SmartData::Attribute attr4;
    void GetReverbPresetAtPoint(float* point, std::wstring* outName);
};

class GameModeController {
public:
    int GetGameMode();
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;  // 0x114
    Pathfinding::World* pathfindingWorld;    // 0x118
    int GetControlledCreatureId();
};

extern CClientExoApp* g_clientExoApp;

#include "SEffectsHolder.h"

class CAppearance;

class CCCreature {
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
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual CCArea* GetArea();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual float GetHeight(bool useAppearance);

    SmartData::Attribute attr4;                 // 0x04
    char pad0[0x70 - 0x14];
    int pad1[(0x120 - 0x70) / 4];
    Math::Vector4f position;         // 0x120
    char pad2[0x7B0 - 0x130];
    CAppearance* appearance;                // 0x7B0
    char pad3[0x870 - 0x7B4];
    SoundEmitter soundEmitter;       // 0x870
    SoundEmitter soundEmitter2;      // 0x8D0
    char pad4[0xA04 - 0x930];
    float updateTimer;               // 0xA04
    char pad5[0xB6C - 0xA08];
    unsigned char surfaceSoundRow;   // 0xB6C

    void UpdateVegetationSound(const float* position);
    __forceinline SEffectsHolder* GetEffectsHolder() { return reinterpret_cast<SEffectsHolder*>(reinterpret_cast<char*>(this) + 0x70); }
    void UpdateSoundEmitters(float elapsed);
};

int __cdecl rand();

__forceinline void UpdateSurfaceRow(CClientExoApp* app, CCArea* area, Math::Vector4f& local, unsigned char& surfaceRow)
{
    __declspec(align(16)) struct Location { Math::Vector4f pos; float x, y, z; int unk; int area; } location;
    Pathfinding::World* world = app->pathfindingWorld;
    location.x = 0; location.y = 0; location.z = 0;
    location.area = area->attr4.Get();
    *(__m128*)&location.pos = *(__m128*)&local;
    unsigned char cell = 0;
    if (world->GetCellData(&location, &cell, 0))
    {
        surfaceRow = cell;
    }
}

// FUNCTION: 0x006AA4D0
void CCCreature::UpdateSoundEmitters(float elapsed)
{
    float local_b4;
    __declspec(align(16)) Math::Vector4f local;
    __declspec(align(16)) Math::Vector4f buf;

    CClientExoApp* app = g_clientExoApp;
    local.x = position.x;
    local.y = position.y;
    local.z = position.z;

    GameModeController* gm = app->gameModeController;
    if (gm != 0)
    {
        int mode = gm->GetGameMode();
        if (mode == 4 || mode == 5)
        {
            if (GetEffectsHolder()->GetAnimation() != 0)
            {
                *(__m128*)&local = *(__m128*)((AnimBaseWield*)GetEffectsHolder()->GetAnimation())->GetPosition(&buf.x);
                CCArea* area = GetArea();
                if (area != 0)
                {
                    UpdateSurfaceRow(g_clientExoApp, area, local, surfaceSoundRow);
                    UpdateVegetationSound(&local.x);
                }
            }
        }
    }

    local_b4 = 0.9f;
    if (appearance != 0)
    {
        local_b4 = (float)(GetHeight(false) * 0.5);
    }
    local.z = (volatile float&)local.z + local_b4;
    soundEmitter.SetPosition(local);

    __declspec(align(16)) Math::Vector4f local2;
    local2.x = local.x;
    local2.y = local.y;
    local2.z = local.z;
    AnimBaseWield* wield = (AnimBaseWield*)GetEffectsHolder()->GetAnimation();
    if (wield != 0 && (wield->flags & 2) != 0)
    {
        Graphics::IBaseObject* w = wield->GetWeapon(3);
        if (w != 0)
        {
            float* pw = w->GetPlace(&buf.x);
            local2.NormalizedW(pw);
        }
    }
    soundEmitter2.SetPosition(local2);

    local_b4 = updateTimer - elapsed;
    updateTimer = local_b4;
    if (local_b4 < 0.0f)
    {
        int r = rand() % 100;
        updateTimer = (float)r * 0.0020000000949949026 + 0.30000001192092896;
        CCArea* area = GetArea();
        if (area != 0)
        {
            if (attr4.Get() != g_clientExoApp->GetControlledCreatureId())
            {
                std::wstring name;
                area->GetReverbPresetAtPoint(&local.x, &name);
                soundEmitter.SetReverbPresetName(name);
                soundEmitter2.SetReverbPresetName(name);
            }
        }
    }
}
