// Candidate for 0x007A3B90 CSSubActionHandler::KeepWalkerOutOfConversation.
#include <xmmintrin.h>

class GameModeDialog;

namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
};

struct MovementPath {
    int inTheWayState;
    int inTheWayTimerMs;
};

class CCCreature {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual float PersonalSpace();
    MovementPath *Movement();
    char pad0[0x11c];
    float x120;
    float x124;
    float x128;
    float x12c;
};

class GameMode {};

class GameModeDialog : public GameMode {
public:
    bool IsPointInBounds(float *xy);
    void AddKeptCreature(unsigned int creatureId);
};

class GameModeController {
public:
    char pad0[0x58];
    GameMode *volatile *modes;
};

class CClientExoApp {
public:
    int GetGameMode();
    char pad0[0x114];
    GameModeController *gameModeController;
};

extern CClientExoApp *g_clientExoApp;

class CSSubActionHandler {
public:
    static void __cdecl KeepWalkerOutOfConversation(CCCreature * __restrict creature, float *param);
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

// FUNCTION: 0x007A3B90
void __cdecl CSSubActionHandler::KeepWalkerOutOfConversation(CCCreature * __restrict creature, float *param)
{
    if (g_clientExoApp->GetGameMode() != 4) return;
    MovementPath *mp;
    // Preserve the stack spill across the virtual call and the two bounds checks.
    (MovementPath *volatile &)mp = creature->Movement();
    if (mp == 0 || mp->inTheWayState == 4) return;
    GameModeDialog *dlg = static_cast<GameModeDialog *>(g_clientExoApp->gameModeController->modes[4]);

    float v = creature->PersonalSpace() * 2.0f;
    Vec4 off;
    off.x = param[0] * v;
    off.y = param[1] * v;
    off.z = param[2] * v;
    Vec4 sum;
    __m128 pos = _mm_load_ps(&creature->x120);
    *(__m128 *)&sum = _mm_add_ps(pos, *(__m128 *)&off);
    if (dlg->IsPointInBounds(&creature->x120)) return;
    if (!dlg->IsPointInBounds(&sum.x)) return;
    mp->inTheWayState = 4;
    mp->inTheWayTimerMs = 0x7fffffff;
    unsigned int id = ((SmartData::Attribute *)((char *)creature + 4))->Get();
    dlg->AddKeptCreature(id);
}
