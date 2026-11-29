#include "ScriptCommand.h"
#include <string>
#include "CVirtualMachine.h"
#include <windows.h>
extern "C" unsigned long __stdcall GetTickCount();
#include "ECBase/ECString.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "RandomGenerator.h" // verified class header (tools/adopt.py)
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
#include "Math/Vector3.h"
#include <dao_x87.h>
#pragma inline_depth(1)
#include <LocString.h>
#include "CDataArrays.h"
#undef GetObject
#include "Stub.h"
#include "CAmbientDialogManager.h"
#include "SoundManager.h"
#include "PartyTactics.h"
#include "Renderer/FBFloat32Resource.h" // verified class header (tools/adopt.py)
#undef FindResource
#define Refresh()                                                                                                      \
    Refresh();                                                                                                         \
    void *FindResource(void *name)
#include "Renderer/FrameBufferEffects.h" // verified class header (tools/adopt.py)
#undef Refresh
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "EC/WorldTimer.h" // verified class header (tools/adopt.py)
#include "C2DASource.h"    // verified class header (tools/adopt.py)
#include "CRules.h"
#define LoadEnvironmentTables()                                                                                        \
    LoadEnvironmentTables();                                                                                           \
    void *FindTableByName(void *name)
#include "CRules.h" // verified class header (tools/adopt.py)
#undef LoadEnvironmentTables
#include "C2DASource.h"
#include "CTlkTable.h" // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"
#include "CCModule.h"
#include "CCItem.h"
#include "AttachRuneToItemMessage.h" // verified class header (tools/adopt.py)
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include "CCArea.h"
#include "EffectsHolder.h"
#include "RootMotion.h"
#include "AnimBase.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "AIMaster.h"
#include "CClientOptions.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

namespace ScriptType = Scripting::ScriptType;
namespace VMError = Scripting::VMError;

namespace
{
// Handler IDs from the CVirtualMachineCommands dispatch table.
enum ServerCommandId
{
    kGetArea = 0xdf,
    kGetAttackTarget = 0x20a,
    kUnlockAchievementById = 0x268,
    kUnlockAchievement = 0x27e,
    kSetEffectInteger = 0x2ac,
    kSetEffectFloat = 0x2ae,
    kSetEffectObject = 0x2b0,
    kSetEffectString = 0x2b2,
};
} // namespace

extern "C" void _ReadWriteBarrier(void);

struct __declspec(align(16)) VecAligned
{
    float x;
    float y;
    float z;
    float w;
};

namespace EngineServices
{
void *__cdecl GetRandomGenerator();
}

struct PowArgs
{
    float first;
    float second;
};

__declspec(align(16)) struct Vec3f
{
    float x;
    float y;
    float z;
};

int _ftol2_sse();

__declspec(align(16)) struct Vec4f
{
    float v[3];
};

struct ECObject
{
    char pad0[0x20];
    int field20;
};

class EngineStructure
{
  public:
    int pad[8];
    int unk20;
    ~EngineStructure();
};

void ForScript_PreloadCharGen();

extern Renderer::FrameBufferEffects *g_currentFrameBufferEffects;

class WorldTimer
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual double GetTotalSeconds();
};

extern CClientExoApp *g_clientExoApp;

extern wchar_t DAT_00adee0c[];

extern CRules *g_rules;

extern const wchar_t DAT_00ADEE0C[];

extern CTlkTable *g_tlkTable;

extern unsigned char DAT_00AF1110;

extern unsigned char DAT_00AF1111;

static __forceinline void SetTlkFlagAndGet(CTlkTable *t, unsigned char flag, int id, ECBase::ECString *out)
{
    t->unk1C = flag;
    t->GetString(id, out, 0);
}

extern CClientOptions *g_ClientOptions;

struct VMScript
{
    ECBase::ECString name;
    int pad[(0x240 - 0x1c) / 4];
};

class CCObject;

void __cdecl SetFacing(CCObject *param_1, Vector3 *param_2);

__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};

struct __declspec(align(16)) Vec3
{
    float x;
    float y;
    float z;
};

extern float g_lineOfSightEyeHeight;

// From src/Scripting/0x0064DF50_ScriptCommand_PRINTINTEGER.cpp
// FUNCTION: 0x0064DF50
int ScriptCommand::PRINTINTEGER(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064DFA0_ScriptCommand_PRINTFLOAT.cpp
// FUNCTION: 0x0064DFA0
int ScriptCommand::PRINTFLOAT(int, int)
{
    float f;
    int args[3];
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return VMError::StackUnderflow;
    if (args[1] < 0x12)
    {
        if (args[1] < 0)
            args[1] = 0;
    }
    else
    {
        args[1] = 0x12;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return VMError::StackUnderflow;
    if (args[0] < 9)
    {
        if (args[0] < 0)
            args[0] = 0;
    }
    else
    {
        args[0] = 9;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s;
    if (args[2] == 0)
    {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> %%%1d.%02df\n", args[1], args[0]);
    }
    else
    {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%1d.%02df\n", args[1], args[0]);
    }
    return 0;
}

// From src/Scripting/0x0064E0F0_ScriptCommand_PRINTSTRING.cpp
// FUNCTION: 0x0064E0F0
int ScriptCommand::PRINTSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E1A0_ScriptCommand_PRINTOBJECT.cpp
// FUNCTION: 0x0064E1A0
int ScriptCommand::PRINTOBJECT(int, int)
{
    void *obj;
    int value;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    int m = g_pVirtualMachine->StackPopInteger(&value) != 0 ? -1 : 0;
    int t = m & -VMError::StackUnderflow;
    _ReadWriteBarrier();
    return t + VMError::StackUnderflow;
}

// From src/Scripting/0x0064E1F0_ScriptCommand_PRINTVECTOR.cpp
// FUNCTION: 0x0064E1F0
int ScriptCommand::PRINTVECTOR(int, int)
{
    VecAligned v;
    int flag;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064E250_ScriptCommand_PRINTTOLOGANDFLUSH.cpp
// FUNCTION: 0x0064E250
int ScriptCommand::PRINTTOLOGANDFLUSH(int, int)
{
    void *s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return VMError::StackUnderflow;
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x0064E290_ScriptCommand_PRINTTOSCREEN.cpp
// FUNCTION: 0x0064E290
int ScriptCommand::PRINTTOSCREEN(int, int)
{
    ECBase::ECString s;
    float f = 15.0f;
    int n = 12;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E370_ScriptCommand_PRINTTOLOGWINDOW.cpp
// FUNCTION: 0x0064E370
int ScriptCommand::PRINTTOLOGWINDOW(int, int argc)
{
    ECBase::ECString msg;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString second;
    bool flag = true;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopString(&second) == 0)
            return VMError::StackUnderflow;
    }
    return 0;
}

// From src/Scripting/0x0064E450_ScriptCommand_IgnoreString.cpp
// FUNCTION: 0x0064E450
int ScriptCommand::IgnoreString(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E4E0_ScriptCommand_SENDGAMEEVENTTORUNDB.cpp
// FUNCTION: 0x0064E4E0
int ScriptCommand::SENDGAMEEVENTTORUNDB(int, int argc)
{
    ECBase::ECString w0;
    int v0, v1, v2, v3, v4;
    v3 = -1;
    v0 = -1;
    ECBase::ECString wA;
    ECBase::ECString wB;
    ECBase::ECString wC;
    ECBase::ECString wD;
    ECBase::ECString wE;
    ECBase::ECString wF;
    v1 = 0;
    v2 = 0;
    v4 = 0;
    if (!g_pVirtualMachine->StackPopInteger(&v1))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&v3))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&v0))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&v2))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&v4))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&wD))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&wE))
        return VMError::StackUnderflow;
    if (argc >= 8)
    {
        if (!g_pVirtualMachine->StackPopString(&wA))
            return VMError::StackUnderflow;
    }
    else
    {
        ECBase::ECString::Format(&wA, (unsigned short *)L"xE");
    }
    return 0;
}

// From src/Scripting/0x0064E7B0_ScriptCommand_SCREENSHOT.cpp
// FUNCTION: 0x0064E7B0
int ScriptCommand::SCREENSHOT(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E8B0_ScriptCommand_PROBE.cpp
// FUNCTION: 0x0064E8B0
int ScriptCommand::PROBE(int, int)
{
    ECBase::ECString s;
    float f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E960_ScriptCommand_GETLOWRESTIMER.cpp
// FUNCTION: 0x0064E960
int ScriptCommand::GETLOWRESTIMER(int, int)
{
    DWORD t = GetTickCount();
    int r = g_pVirtualMachine->StackPushInteger((int)t);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EAB0_ScriptCommand_RANDOM.cpp
// FUNCTION: 0x0064EAB0
int ScriptCommand::RANDOM(int, int)
{
    int range;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger(&range) == 0)
        return VMError::StackUnderflow;
    if (range != 0)
    {
        RandomGenerator *gen = (RandomGenerator *)EngineServices::GetRandomGenerator();
        result = gen->Next();
        result = result % range;
        if (range < 0)
            result = -result;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB20_ScriptCommand_RANDOMFLOAT.cpp
// FUNCTION: 0x0064EB20
int ScriptCommand::RANDOMFLOAT(int, int)
{
    static unsigned s_seed;
    s_seed = s_seed * 0x343fd + 0x269ec3;
    unsigned v = (s_seed >> 0x10) & 0x7fff;
    float f = (float)((double)(int)v * 3.0518509447574615e-05);
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB80_ScriptCommand_ABS.cpp
// FUNCTION: 0x0064EB80
int ScriptCommand::ABS(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushInteger(abs(v));
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EBD0_ScriptCommand_FABS.cpp
// FUNCTION: 0x0064EBD0
int ScriptCommand::FABS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = fabs(v);
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC30_ScriptCommand_COS.cpp
// FUNCTION: 0x0064EC30
int ScriptCommand::COS(int, int)
{
    float v;
    int r = g_pVirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float c = (float)cos((double)v);
    r = g_pVirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC90_ScriptCommand_SIN.cpp
// FUNCTION: 0x0064EC90
int ScriptCommand::SIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)sin((double)value);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ECF0_ScriptCommand_TAN.cpp
// FUNCTION: 0x0064ECF0
int ScriptCommand::TAN(int, int)
{
    float a;
    float b;
    if (g_pVirtualMachine->StackPopFloat(&a) == 0)
        return VMError::StackUnderflow;
    b = tanf(a);
    if (g_pVirtualMachine->StackPushFloat(b) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ED50_ScriptCommand_ACOS.cpp
// FUNCTION: 0x0064ED50
int ScriptCommand::ACOS(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)acos(value);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EDB0_ScriptCommand_ASIN.cpp
// FUNCTION: 0x0064EDB0
int ScriptCommand::ASIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)asin((float)(value * 0.017453279346227646));
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EE20_ScriptCommand_ATAN.cpp
// FUNCTION: 0x0064EE20
int ScriptCommand::ATAN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float radians = (float)((double)value * 0.017453279346227646);
    float result = (float)atan((double)radians);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EE90_ScriptCommand_LOG.cpp
// FUNCTION: 0x0064EE90
int ScriptCommand::LOG(int, int)
{
    float r;
    float x;
    if (g_pVirtualMachine->StackPopFloat(&x) == 0)
        return VMError::StackUnderflow;
    r = 0.0f;
    if (x > 0.0f)
    {
        r = (float)log(x);
    }
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EF00_ScriptCommand_POW.cpp
// FUNCTION: 0x0064EF00
int ScriptCommand::POW(int, int)
{
    PowArgs a;
    if (g_pVirtualMachine->StackPopFloat(&a.first) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&a.second) == 0)
        return VMError::StackUnderflow;
    float value;
    if (a.first != 0.0 || a.second >= 0.0)
        value = (float)pow(a.first, a.second);
    else
        value = 0.0;
    if (g_pVirtualMachine->StackPushFloat(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EFA0_ScriptCommand_SQRT.cpp
// FUNCTION: 0x0064EFA0
int ScriptCommand::SQRT(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result;
    if (value > 0.0f)
    {
        result = (float)sqrt(value);
    }
    else
        result = 0.0f;
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F010_ScriptCommand_ISVECTOREMPTY.cpp
// FUNCTION: 0x0064F010
int ScriptCommand::ISVECTOREMPTY(int, int)
{
    Vec3f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    int empty = 0;
    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f)
        empty = 1;
    if (g_pVirtualMachine->StackPushInteger(empty) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F0A0_ScriptCommand_VECTOR.cpp
// FUNCTION: 0x0064F0A0
int ScriptCommand::VECTOR(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.y) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.z) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushVector((float *)&v) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F120_ScriptCommand_GETVECTORMAGNITUDE.cpp
// FUNCTION: 0x0064F120
int ScriptCommand::GETVECTORMAGNITUDE(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    float z = v.z;
    float y = v.y;
    float x = v.x;
    float d = sqrtf(x * x + y * y + z * z);
    return g_pVirtualMachine->StackPushFloat(d) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F1B0_ScriptCommand_GETVECTORNORMALIZE.cpp
// FUNCTION: 0x0064F1B0
int ScriptCommand::GETVECTORNORMALIZE(int, int)
{
    VecAligned in;
    VecAligned out;
    VecAligned tmp;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&in) == 0)
        return VMError::StackUnderflow;
    if (in.x != 0.0f && in.y != 0.0f && in.z != 0.0f)
    {
        Vector3 *r = Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&in);
        *(__m128 *)&out = *(__m128 *)r;
    }
    return g_pVirtualMachine->StackPushVector((float *)&out) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F260_ScriptCommand_ANGLETOVECTOR.cpp
// FUNCTION: 0x0064F260
int ScriptCommand::ANGLETOVECTOR(int, int)
{
    float angle;
    float s;
    float c;
    float rad;
    VecAligned v;
    VecAligned t;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    rad = (float)((double)(-angle) * 0.017453279346227646);
    DAO_SinCos(rad, &s, &c);
    t.x = s;
    t.y = c;
    t.z = 0.0f;
    *(__m128 *)&v = *(__m128 *)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F3A0_ScriptCommand_INTTOFLOAT.cpp
// FUNCTION: 0x0064F3A0
int ScriptCommand::INTTOFLOAT(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    float f = (float)v;
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F3F0_ScriptCommand_FLOATTOINT.cpp
// FUNCTION: 0x0064F3F0
int ScriptCommand::FLOATTOINT(int, int)
{
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    int v = (int)f;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F440_ScriptCommand_INTTOSTRING.cpp
// FUNCTION: 0x0064F440
int ScriptCommand::INTTOSTRING(int, int)
{
    int v;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&s)->IntToWide(v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F510_ScriptCommand_StringToInt.cpp
// FUNCTION: 0x0064F510
int ScriptCommand::StringToInt(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = ((ECBase::ECString *)&s)->WideToLongSigned();
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F7C0_ScriptCommand_STRINGTOFLOAT.cpp
// FUNCTION: 0x0064F7C0
int ScriptCommand::STRINGTOFLOAT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    float f = ((ECBase::ECString *)&s)->WideToFloat();
    if (g_pVirtualMachine->StackPushFloat(f) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F890_ScriptCommand_OBJECTTOSTRING.cpp
// FUNCTION: 0x0064F890
int ScriptCommand::OBJECTTOSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopObject(&v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%d", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F9D0_ScriptCommand_VECTORTOSTRING.cpp
// FUNCTION: 0x0064F9D0
int ScriptCommand::VECTORTOSTRING(int, int)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopVector(vec.v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FAD0_ScriptCommand_STRINGTOVECTOR.cpp
// FUNCTION: 0x0064FAD0
int ScriptCommand::STRINGTOVECTOR(int, int)
{
    __declspec(align(16)) float v[4];
    ECBase::ECString s;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", &v[0], &v[1], &v[2]);
    if (g_pVirtualMachine->StackPushVector(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FBC0_ScriptCommand_INTTOHEXSTRING.cpp
// FUNCTION: 0x0064FBC0
int ScriptCommand::INTTOHEXSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"0x%08x", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FCA0_ScriptCommand_INTTOCHAR.cpp
// FUNCTION: 0x0064FCA0
int ScriptCommand::INTTOCHAR(int, int)
{
    char v[4];
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger((int *)v) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&s)->IntToWide(v[0]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FD70_ScriptCommand_FEETTOMETERS.cpp
// FUNCTION: 0x0064FD70
int ScriptCommand::FEETTOMETERS(int, int)
{
    float feet;
    if (g_pVirtualMachine->StackPopFloat(&feet) == 0)
        return VMError::StackUnderflow;
    float meters = feet * 0.30480000376701355;
    return g_pVirtualMachine->StackPushFloat(meters) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064FDD0_ScriptCommand_YARDSTOMETERS.cpp
// FUNCTION: 0x0064FDD0
int ScriptCommand::YARDSTOMETERS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = (float)((double)v * 0.9114000201225281);
    if (g_pVirtualMachine->StackPushFloat(r) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064FE30_ScriptCommand_STRINGUPPERCASE.cpp
// FUNCTION: 0x0064FE30
int ScriptCommand::STRINGUPPERCASE(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&src)->ToUpperAscii(dst);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FF30_ScriptCommand_STRINGLOWERCASE.cpp
// FUNCTION: 0x0064FF30
int ScriptCommand::STRINGLOWERCASE(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&a)->ToLowerAscii(b);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650030_ScriptCommand_STRINGRIGHT.cpp
// FUNCTION: 0x00650030
int ScriptCommand::STRINGRIGHT(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int n;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    b = ((ECBase::ECString *)&a)->Right(n);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650170_ScriptCommand_STRINGLEFT.cpp
// FUNCTION: 0x00650170
int ScriptCommand::STRINGLEFT(int, int)
{
    ECBase::ECString s;
    ECBase::ECString r;
    int n;
    if (!g_pVirtualMachine->StackPopString(&s))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&n))
        return VMError::StackUnderflow;
    r = ((ECBase::ECString *)&s)->Left(n);
    if (!g_pVirtualMachine->StackPushString(&r))
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650550_ScriptCommand_FINDSUBSTRING.cpp
// FUNCTION: 0x00650550
int ScriptCommand::FINDSUBSTRING(int, int)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_pVirtualMachine->StackPopString(&haystack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&needle) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return VMError::StackUnderflow;
    int r = haystack.find(needle, pos);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650680_ScriptCommand_GETSTRINGBYSTRID.cpp
// FUNCTION: 0x00650680
int ScriptCommand::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    LocString s(id);
    void *text = s.GetText();
    if (g_pVirtualMachine->StackPushString((ECBase::ECString *)text) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650740_ScriptCommand_GETEVENTINTEGER.cpp
// FUNCTION: 0x00650740
int ScriptCommand::GETEVENTINTEGER(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    int iStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    iStack = -1;
    if (pCStack != 0)
        iStack = pCStack->GetInteger(uStack);
    if (g_pVirtualMachine->StackPushInteger(iStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x006507C0_ScriptCommand_SETEVENTINTEGER.cpp
// FUNCTION: 0x006507C0
int ScriptCommand::SETEVENTINTEGER(int, int)
{
    CDataArrays *cs;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&cs) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    if (cs != 0)
        cs->SetInteger(a, b);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, cs) == 0)
        return VMError::StackOverflow;
    if (cs != 0)
        delete cs;
    return 0;
}

// From src/Scripting/0x00650860_ScriptCommand_GETEVENTFLOAT.cpp
// FUNCTION: 0x00650860
int ScriptCommand::GETEVENTFLOAT(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    fStack = pCStack->GetFloat(uStack);
    if (g_pVirtualMachine->StackPushFloat(fStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x006508F0_ScriptCommand_SETEVENTFLOAT.cpp
// FUNCTION: 0x006508F0
int ScriptCommand::SETEVENTFLOAT(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&fStack) == 0)
        return VMError::StackUnderflow;
    pCStack->SetFloat(uStack, fStack);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, pCStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x00650990_ScriptCommand_GETEVENTOBJECT.cpp
// FUNCTION: 0x00650990
int ScriptCommand::GETEVENTOBJECT(int, int)
{
    CDataArrays *pStack;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)(int *)&pStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    int obj = pStack->GetObject(idx);
    if (g_pVirtualMachine->StackPushObject(obj) == 0)
        return VMError::StackOverflow;
    delete pStack;
    return 0;
}

// From src/Scripting/0x00650A10_ScriptCommand_SETEVENTOBJECT.cpp
// FUNCTION: 0x00650A10
int ScriptCommand::SETEVENTOBJECT(int, int)
{
    CDataArrays *pStack;
    int idx;
    int obj;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)(int *)&pStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    pStack->SetObject(idx, obj);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                    (void *)(int)pStack) == 0)
        return VMError::StackOverflow;
    delete pStack;
    return 0;
}

// From src/Scripting/0x00650AB0_ScriptCommand_GETEVENTSTRING.cpp
// FUNCTION: 0x00650AB0
int ScriptCommand::GETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays *arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    s = *(ECBase::ECString *)arr->GetString(idx);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// From src/Scripting/0x00650BC0_ScriptCommand_SETEVENTSTRING.cpp
// FUNCTION: 0x00650BC0
int ScriptCommand::SETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays *arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    arr->SetString(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, arr) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    return 0;
}

// From src/Scripting/0x00650F90_ScriptCommand_GETAREAFROMLOCATION.cpp
// FUNCTION: 0x00650F90
int ScriptCommand::GETAREAFROMLOCATION(int, int)
{
    void *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure, &obj) == 0)
        return VMError::StackUnderflow;
    int v = ((ECObject *)obj)->field20;
    if (g_pVirtualMachine->StackPushObject(v) == 0)
        return VMError::StackOverflow;
    if (obj == 0)
        return 0;
    Stub *s = (Stub *)obj;
    s->NoOp();
    ::operator delete(s);
    return 0;
}

// From src/Scripting/0x00651000_ScriptCommand_SETLOCATIONAREA.cpp
// FUNCTION: 0x00651000
int ScriptCommand::SETLOCATIONAREA(int, int)
{
    EngineStructure *obj = 0;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                   (void **)(int *)&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return VMError::StackUnderflow;
    obj->unk20 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                    (void *)(int)obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00651090_ScriptCommand_ISCOMMANDPLAYERISSUED.cpp
// FUNCTION: 0x00651090
int ScriptCommand::ISCOMMANDPLAYERISSUED(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Command - ScriptType::EngineStructure, (void **)&obj) ==
        0)
        return VMError::StackUnderflow;
    int value = 0;
    if (obj != 0)
        value = *(int *)(obj + 0x10);
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006510F0_ScriptCommand_CLEARAMBIENTDIALOGS.cpp
// FUNCTION: 0x006510F0
int ScriptCommand::CLEARAMBIENTDIALOGS(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CAmbientDialogManager::Get()->Clear(obj, obj == -1, 1);
    if (g_pVirtualMachine->StackPushInteger(1) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x00651150_ScriptCommand_PopEquipSlotAndWeaponSet.cpp
// FUNCTION: 0x00651150
bool ScriptCommand::PopEquipSlotAndWeaponSet(int *a, int *b)
{
    if (g_pVirtualMachine->StackPopInteger(a) == 0)
        return false;
    if (g_pVirtualMachine->StackPopInteger(b) != 0)
        return true;
    return false;
}

// From src/Scripting/0x00651190_ScriptCommand_STOPSOUND.cpp
// FUNCTION: 0x00651190
int ScriptCommand::STOPSOUND(int, int)
{
    ECBase::ECString path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return VMError::StackUnderflow;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}

// From src/Scripting/0x00651240_ScriptCommand_PLAYCUTSCENE.cpp
// FUNCTION: 0x00651240
int ScriptCommand::PLAYCUTSCENE(int, int)
{
    int obj = -1;
    int r = g_pVirtualMachine->StackPopObject(&obj);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00651430_ScriptCommand_SetEffectValue.cpp
// FUNCTION: 0x00651430
int ScriptCommand::SetEffectValue(int param, int)
{
    CDataArrays *arr = 0;
    int id;
    union {
        int i;
        float f;
    } value;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, (void **)&arr) ==
        0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (param == kSetEffectInteger)
    {
        if (g_pVirtualMachine->StackPopInteger(&value.i) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetInteger(id, value.i);
    }
    else if (param == kSetEffectFloat)
    {
        if (g_pVirtualMachine->StackPopFloat(&value.f) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetFloat(id, value.f);
    }
    else if (param == kSetEffectObject)
    {
        if (g_pVirtualMachine->StackPopObject(&value.i) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetObject(id, value.i);
    }
    else if (param == kSetEffectString)
    {
        ECBase::ECString s;
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetString(id, &s);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, arr) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    return 0;
}

// From src/Scripting/0x00651610_ScriptCommand_GETPARTY.cpp
// FUNCTION: 0x00651610
int ScriptCommand::GETPARTY(int, int)
{
    void *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushObject(-1);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651650_ScriptCommand_GETTACTICPRESETID.cpp
// FUNCTION: 0x00651650
int ScriptCommand::GETTACTICPRESETID(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
        result = t->GetPresetId();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006516B0_ScriptCommand_SETTACTICPRESETID.cpp
// FUNCTION: 0x006516B0
int ScriptCommand::SETTACTICPRESETID(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
        t->SetPresetId(id);
    return 0;
}

// From src/Scripting/0x00651710_ScriptCommand_ADDTACTICPRESETID.cpp
// FUNCTION: 0x00651710
int ScriptCommand::ADDTACTICPRESETID(int, int)
{
    int obj;
    int presetId;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&presetId) == 0)
        return VMError::StackUnderflow;
    PartyTactics *tactics = PartyTactics::Of(obj);
    if (tactics != 0)
        tactics->AddPresetId(presetId);
    return 0;
}

// From src/Scripting/0x00651770_ScriptCommand_PRELOADCHARGEN.cpp
// FUNCTION: 0x00651770
int ScriptCommand::PRELOADCHARGEN(int, int)
{
    ForScript_PreloadCharGen();
    return 0;
}

// From src/Scripting/0x00651780_ScriptCommand_SHOWTUTORIAL.cpp
// FUNCTION: 0x00651780
int ScriptCommand::SHOWTUTORIAL(int, int)
{
    int value = 0;
    int r = g_pVirtualMachine->StackPopInteger(&value);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00651880_ScriptCommand_FB_SETEFFECTRESOURCE.cpp
// FUNCTION: 0x00651880
int ScriptCommand::FB_SETEFFECTRESOURCE(int, int)
{

    ECBase::ECString name;
    ECBase::ECString res;
    float value;
    if (!g_pVirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&res))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopFloat(&value))
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *e = g_currentFrameBufferEffects->Find(&name);
        if (e == 0)
            return 0;
        {
            Renderer::FBFloat32Resource *r = (Renderer::FBFloat32Resource *)e->FindResource(&res);
            if (r != 0 && r->kind == 3)
                r->SetValue(value);
        }
    }
    return 0;
}

// From src/Scripting/0x006519B0_ScriptCommand_FB_SETEFFECTENABLED.cpp
// FUNCTION: 0x006519B0
int ScriptCommand::FB_SETEFFECTENABLED(int, int)
{
    ECBase::ECString name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *fx = g_currentFrameBufferEffects->Find(&name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}

// From src/Scripting/0x00651AB0_ScriptCommand_GETPLATFORM.cpp
// FUNCTION: 0x00651AB0
int ScriptCommand::GETPLATFORM(int, int)
{
    int r = g_pVirtualMachine->StackPushInteger(ScriptConst::PLATFORM_PC);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651AD0_ScriptCommand_DEBUGSENDRAWINPUTEVENT.cpp
// FUNCTION: 0x00651AD0
int ScriptCommand::DEBUGSENDRAWINPUTEVENT(int, int)
{
    int v = 0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x00651B90_ScriptCommand_DEBUGSETCURSORPOSITION.cpp
// FUNCTION: 0x00651B90
int ScriptCommand::DEBUGSETCURSORPOSITION(int, int)
{
    int a = 0;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x00651BE0_ScriptCommand_UnlockAchievement.cpp
// FUNCTION: 0x00651BE0
int ScriptCommand::UnlockAchievement(int id, int)
{
    ECBase::ECString name;
    int index;
    if (id == kUnlockAchievement)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByName(name);
    }
    else if (id == kUnlockAchievementById)
    {
        if (g_pVirtualMachine->StackPopInteger(&index) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByIndex(index);
    }
    return 0;
}

// From src/Scripting/0x00652260_ScriptCommand_ISPRC.cpp
// FUNCTION: 0x00652260
int ScriptCommand::ISPRC(int, int)
{
    ECBase::ECString s;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00653650_ScriptCommand_PRINTRESOURCE.cpp
// FUNCTION: 0x00653650
int ScriptCommand::PRINTRESOURCE(int, int)
{
    ECBase::ECString name;
    int value;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x00653C30_ScriptCommand_GETDEBUGHELPERSENABLED.cpp
// FUNCTION: 0x00653C30
int ScriptCommand::GETDEBUGHELPERSENABLED(int, int)
{
    int iVar1 = g_pVirtualMachine->StackPushInteger(0);
    return iVar1 != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00653C50_ScriptCommand_GETTIME.cpp
// FUNCTION: 0x00653C50
int ScriptCommand::GETTIME(int, int)
{
    int t = 0;
    if (g_clientExoApp != 0)
    {
        WorldTimer *w = (WorldTimer *)(g_clientExoApp->worldTimer);
        if (w != 0)
            t = (int)w->GetTotalSeconds();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00653C90_ScriptCommand_ASSIGNFUNCTION.cpp
// FUNCTION: 0x00653C90
int ScriptCommand::ASSIGNFUNCTION(int, int)
{
    int iStack_8 = 0;
    int iStack_4;
    if (g_pVirtualMachine->StackPopObject(&iStack_4) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopCommand((CVirtualMachineScript **)&iStack_8) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(iStack_4) != 0)
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, selfId, iStack_4, 1, iStack_8);
    return 0;
}

// From src/Scripting/0x00653D20_ScriptCommand_DELAYFUNCTION.cpp
// FUNCTION: 0x00653D20
int ScriptCommand::DELAYFUNCTION(int, int)
{
    float f;
    int cmd = 0;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopCommand((CVirtualMachineScript **)&cmd) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(selfId) != 0)
    {
        EC::WorldTimer *wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(f);
        EC::WorldTimer *wt2 = g_clientExoApp->worldTimer;
        int ms = wt2->SecondsToDayMilliseconds(f);
        g_clientExoApp->aiMaster->AddEventDeltaTime(days, ms, selfId, selfId, 1, cmd);
    }
    return 0;
}

// From src/Scripting/0x00653DE0_ScriptCommand_EXECUTESCRIPT.cpp
// FUNCTION: 0x00653DE0
int ScriptCommand::EXECUTESCRIPT(int, int)
{
    ECBase::ECString name;
    int objectId;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString copy(name);
    CGameObject *found = g_clientExoApp->GetGameObjectById(objectId);
    if (found != 0)
        g_pVirtualMachine->RunScript(&copy, objectId, true, -1);
    else
        g_pVirtualMachine->RunScript(&copy, -1, false, -1);
    return 0;
}

// From src/Scripting/0x00653EF0_ScriptCommand_GETM2DASTRING.cpp
// FUNCTION: 0x00653EF0
int ScriptCommand::GETM2DASTRING(int, int argc)
{
    ECBase::ECString columnName;
    ECBase::ECString result;
    int handle = -1;
    ECBase::ECString tableName;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&handle) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&columnName) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return VMError::StackUnderflow;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopString(&tableName) == 0)
            return VMError::StackUnderflow;
    }
    if (g_rules != 0)
    {
        C2DASource *table;
        if (handle != -1)
        {
            GdaStore *store = g_rules->gdaStore;
            table = store->FindTable(handle);
        }
        else
        {
            GdaStore *store = g_rules->gdaStore;
            table = store->FindTableByName(&tableName);
        }
        if (table != 0)
        {
            table->GetStringByRowId(row, columnName.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &result);
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006543B0_ScriptCommand_GETM2DAROWIDFROMROWINDEX.cpp
// FUNCTION: 0x006543B0
int ScriptCommand::GETM2DAROWIDFROMROWINDEX(int, int argc)
{
    int tableIdx = -1;
    if (g_pVirtualMachine->StackPopInteger(&tableIdx) == 0)
        return VMError::StackUnderflow;
    int rowIdx = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString name;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableIdx != -1)
    {
        GdaStore *s = g_rules->gdaStore;
        table = (C2DASource *)s->FindTable(tableIdx);
    }
    else
    {
        GdaStore *s = g_rules->gdaStore;
        table = (C2DASource *)s->FindTableByName(&name);
    }
    int outRow = -1;
    if (table != 0)
        table->GetIntByRowIndex(rowIdx, 0x66fbc936, &outRow);
    if (g_pVirtualMachine->StackPushInteger(outRow) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006544F0_ScriptCommand_GETM2DAINT.cpp
// FUNCTION: 0x006544F0
int ScriptCommand::GETM2DAINT(int, int argc)
{
    unsigned int tableIdx = -1;
    ECBase::ECString name;
    int rowIdx = 0;
    int out = 0;
    ECBase::ECString name2;
    if (g_pVirtualMachine->StackPopInteger((int *)&tableIdx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return VMError::StackUnderflow;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopString(&name2) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table = 0;
    if (tableIdx != -1)
    {
        table = g_rules->gdaStore->FindTable(tableIdx);
    }
    else
    {
        GdaStore *store = g_rules->gdaStore;
        table = (C2DASource *)store->FindTableByName(&name2);
    }
    if (table != 0)
    {
        table->GetIntByRowId(rowIdx, name.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &out);
    }
    if (g_pVirtualMachine->StackPushInteger(out) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654700_ScriptCommand_GETHASHEDM2DAINT.cpp
// FUNCTION: 0x00654700
int ScriptCommand::GETHASHEDM2DAINT(int, int)
{
    int tableId;
    unsigned int row;
    int rowId;
    int value;
    tableId = -1;
    row = 0;
    rowId = 0;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&row) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return VMError::StackUnderflow;
    if (tableId != -1)
    {
        GdaStore *store = g_rules->gdaStore;
        C2DASource *t = store->FindTable(tableId);
        if (t != 0)
            t->GetIntByRowId(rowId, row, &value);
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x006547C0_ScriptCommand_GETM2DAFLOAT.cpp
// FUNCTION: 0x006547C0
int ScriptCommand::GETM2DAFLOAT(int, int argc)
{
    int tableId = -1;
    ECBase::ECString colName;
    float value = 0.0f;
    int rowId = 0;
    ECBase::ECString tableName;
    if (!g_pVirtualMachine->StackPopInteger(&tableId))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&colName))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&rowId))
        return VMError::StackUnderflow;
    if (argc > 3 && !g_pVirtualMachine->StackPopString(&tableName))
        return VMError::StackUnderflow;
    C2DASource *table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else
    {
        GdaStore *store = g_rules->gdaStore;
        table = store->FindTableByName(&tableName);
    }
    if (table)
        table->GetFloatByRowId(rowId, colName.Trim(DAT_00ADEE0C).ToLowerAscii().Crc32(), &value);
    if (!g_pVirtualMachine->StackPushFloat(value))
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006549D0_ScriptCommand_GETM2DAROWS.cpp
// FUNCTION: 0x006549D0
int ScriptCommand::GETM2DAROWS(int, int argc)
{
    int tableId = -1;
    int value = 0;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else
    {
        GdaStore *store = g_rules->gdaStore;
        table = static_cast<C2DASource *>(store->FindTableByName(&name));
    }
    if (table != 0)
    {
        // Slot 0x14 returns the row count in the game ABI.
        typedef int(__thiscall * RowCount)(C2DASource *);
        C2DASource *source = reinterpret_cast<C2DASource *>(table);
        value = (*reinterpret_cast<RowCount **>(source))[5](source);
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654AE0_ScriptCommand_GETM2DACOLUMNS.cpp
// FUNCTION: 0x00654AE0
int ScriptCommand::GETM2DACOLUMNS(int, int)
{
    int id = -1;
    int count = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(id);
    if (table != 0)
        count = table->GetColumnCount();
    return g_pVirtualMachine->StackPushInteger(count) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654B50_ScriptCommand_GETTLKTABLESTRING.cpp
// FUNCTION: 0x00654B50
int ScriptCommand::GETTLKTABLESTRING(int, int)
{
    ECBase::ECString s1;
    ECBase::ECString s2;
    int flag;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    if (flag != DAT_00AF1110 && flag != DAT_00AF1111)
        flag = DAT_00AF1110;
    SetTlkFlagAndGet(g_tlkTable, (unsigned char)flag, id, &s1);
    s2 = s1;
    if (g_pVirtualMachine->StackPushString(&s2) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654CB0_ScriptCommand_GETGAMEDIFFICULTY.cpp
// FUNCTION: 0x00654CB0
int ScriptCommand::GETGAMEDIFFICULTY(int, int)
{
    int v = g_ClientOptions->attr68.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654D10_ScriptCommand_DEBUGSPAWNDEBUGGER.cpp
// FUNCTION: 0x00654D10
int ScriptCommand::DEBUGSPAWNDEBUGGER(int, int)
{
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0 && m->flag194 != 0)
        g_pVirtualMachine->RequestDebuggerBreak(1);
    return 0;
}

// From src/Scripting/0x00654D40_ScriptCommand_GETCURRENTSCRIPTNAME.cpp
// FUNCTION: 0x00654D40
int ScriptCommand::GETCURRENTSCRIPTNAME(int, int)
{
    ECBase::ECString *n = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    int r = g_pVirtualMachine->StackPushString(n);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654D70_ScriptCommand_GETCURRENTSCRIPTRESOURCE.cpp
// FUNCTION: 0x00654D70
int ScriptCommand::GETCURRENTSCRIPTRESOURCE(int, int)
{
    ECBase::ECString *name = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    ECBase::ECString resource(ECBase::ECString(*name + L".ncs"));
    if (g_pVirtualMachine->StackPushResource(&resource) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654E40_ScriptCommand_ADDITEMSUBITEM.cpp
// FUNCTION: 0x00654E40
int ScriptCommand::ADDITEMSUBITEM(int, int)
{
    int obj;
    int obj2;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&obj2) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return VMError::StackUnderflow;
    CCItem *item = (CCItem *)g_clientExoApp->GetItemById(obj);
    if (item != 0)
    {
        AttachRuneToItemMessage msg;
        msg.slotIndex = val;
        msg.runeItemId = obj2;
        item->HandleMessage_AttachRuneToItemMessage(&msg);
    }
    return 0;
}

// From src/Scripting/0x00655000_ScriptCommand_GetAreaOrAttackTarget.cpp
// FUNCTION: 0x00655000
int ScriptCommand::GetAreaOrAttackTarget(int param_1, int)
{
    int id = 0xffffffff;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (param_1 == kGetArea)
            value = obj->areaId;
        CCCreature *c = obj->GetCreature();
        if (c != 0 && param_1 == kGetAttackTarget && c->combatData != 0)
            value = c->combatData->attackTargetId;
    }
    return g_pVirtualMachine->StackPushObject(value) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00655090_ScriptCommand_GETFACING.cpp
// FUNCTION: 0x00655090
int ScriptCommand::GETFACING(int, int argc)
{
    volatile float facing = -1.0f;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int dir = 1;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&dir) == 0)
        return VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        __declspec(align(16)) Vector3 v;
        v.x = p->orientation.x;
        v.y = p->orientation.y;
        v.z = p->orientation.z;
        if (dir == 1)
            v.y = v.y * -1.0;
        facing = Vector3::ToAngle(v);
    }
    return g_pVirtualMachine->StackPushFloat(facing) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006551D0_ScriptCommand_SETFACING.cpp
// FUNCTION: 0x006551D0
int ScriptCommand::SETFACING(int, int argc)
{
    int flag;
    float angle;
    int obj;
    __declspec(align(16)) Vector3 v;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    flag = 1;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    Vector3::FromAngle(&v.x, angle);
    if (flag == 1)
        v.y = v.y * -1.0;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        SetFacing(o, &v);
    return 0;
}

// From src/Scripting/0x00655290_ScriptCommand_GETORIENTATION.cpp
// FUNCTION: 0x00655290
int ScriptCommand::GETORIENTATION(int, int)
{
    int id;
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CGameObject *o = g_clientExoApp->GetGameObjectById(id);
    if (o != 0)
    {
        if (o->AsObject() != 0)
        {
            o = (CGameObject *)o->AsObject();
            if (o != 0)
            {
                if (o->AsObject() != 0)
                {
                    *(__m128 *)&v = *(__m128 *)((char *)o + 0x130);
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector((float *)&v) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006554B0_ScriptCommand_SETPOSITION.cpp
// FUNCTION: 0x006554B0
int ScriptCommand::SETPOSITION(int, int)
{
    Vec4 pos;
    float objF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int flag;
    Vec4 out;
    if (g_pVirtualMachine->StackPopObject((int *)&objF) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = (CCObject *)g_clientExoApp->GetGameObjectById(*(int *)&objF);
    if (obj == 0)
        return 0;
    if ((CCObject *)obj->AsObject() == 0)
        return 0;
    CCObject *o = (CCObject *)obj->AsObject();
    if (o == 0)
        return 0;
    if ((CCObject *)o->AsObject() == 0)
        return 0;
    if (flag == 0 || o->objectType != 6)
    {
        o->SetPosition((Math::Vector4f *)&pos, false);
        return 0;
    }
    CCCreature *c = o->GetCreature();
    CCArea *area = o->Area();
    if (area != 0 && c != 0)
    {
        if (c->InPartyByte())
        {
            if (!c->IsControlled())
            {
                CCCreature *controlled = g_clientExoApp->GetControlledCreature();
                if (controlled != 0)
                {
                    Vec4 diff;
                    _mm_store_ps((float *)&diff,
                                 _mm_sub_ps(_mm_load_ps((float *)&pos), _mm_load_ps((float *)&controlled->position)));
                    if (Vector3::LengthSquared2D((float *)&diff) < 0.01f)
                        c->PlaceInPartyFormation(controlled, &pos.x);
                }
            }
        }
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        int r = area->GetSafeLocation((Math::Vector4f *)&pos, 5.0f, c->Movement(), 1, (Math::Vector4f *)&out, true, 1,
                                      0.0f);
        if (r == 1)
        {
            ((EffectsHolder *)(SEffectsHolder *)c)->RemoveSyncEffects();
            c->syncAlign.SetRate(0.0f);
            c->syncAlign.StopPartnerRate();
            AnimBase *anim = c->GetAnimation();
            anim->rootMotion.Reset();
            c->SetPosition((Math::Vector4f *)&out, false);
            return 0;
        }
    }
    return 0;
}

// From src/Scripting/0x00655CA0_ScriptCommand_CHECKLINEOFSIGHTPOSITION.cpp
// FUNCTION: 0x00655CA0
int ScriptCommand::CHECKLINEOFSIGHTPOSITION(int, int)
{
    Vec3 from;
    Vec3 to;
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    int value = 0;
    if (g_pVirtualMachine->StackPopVector((float *)&from) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector((float *)&to) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(this->selfId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *o = (CCObject *)obj->AsObject();
            CCArea *area = o->Area();
            if (area != 0)
            {
                from.z = from.z + g_lineOfSightEyeHeight;
                to.z = to.z + g_lineOfSightEyeHeight;
                value = area->LineOfSight(&from, &to, 0, -1, 0x24) ? 1 : 0;
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00655E90_ScriptCommand_RESOURCETOSTRING.cpp
// FUNCTION: 0x00655E90
int ScriptCommand::RESOURCETOSTRING(int, int)
{
    ECBase::ECString res;
    ECBase::ECString str;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return VMError::StackUnderflow;
    str = res;
    if (g_pVirtualMachine->StackPushString(&str) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656290_ScriptCommand_GETLOCALFLOAT.cpp
// FUNCTION: 0x00656290
int ScriptCommand::GETLOCALFLOAT(int, int)
{
    union {
        ScriptVariableKey *alignment;
        unsigned char bytes[sizeof(ScriptVariableKey)];
    } keyStorage;
    ScriptVariableKey &key = *reinterpret_cast<ScriptVariableKey *>(&keyStorage);
    float value;
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->typeId == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->typeId == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                int base = obj->AsObject();
                backend = (ScriptVariableTable *)(base + 0x2e0);
            }
        }
    }

    value = 0.0f;
    if (backend != 0)
    {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalFloat(&key);
    }

    if (g_pVirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006568D0_ScriptCommand_GETLOCALOBJECT.cpp
// FUNCTION: 0x006568D0
int ScriptCommand::GETLOCALOBJECT(int, int)
{
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    int value;
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->typeId == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->typeId == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                int base = obj->AsObject();
                backend = (ScriptVariableTable *)(base + 0x2e0);
            }
        }
    }

    value = -1;
    if (backend != 0)
    {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalObject(&key);
    }

    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657500_ScriptCommand_GETLOCALCOMMAND.cpp
// FUNCTION: 0x00657500
int ScriptCommand::GETLOCALCOMMAND(int, int)
{
    int obj;
    struct
    {
        wchar_t keyStorage[4];
        ECBase::ECString name;
    } locals;
    ScriptVariableKey &key = *(ScriptVariableKey *)locals.keyStorage;
    ECBase::ECString &name = locals.name;
    ScriptVariableTable *sb = 0;
    Command *b = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        if (go->typeId == 4)
        {
            char *p = (char *)go->AsArea();
            sb = (ScriptVariableTable *)(p + 0x260);
        }
        else if (go->typeId == 3)
        {
            char *p = (char *)go->AsModule();
            sb = (ScriptVariableTable *)(p + 0x394);
        }
        else
        {
            if (go->AsObject() != 0)
            {
                char *p = (char *)go->AsObject();
                sb = (ScriptVariableTable *)(p + 0x2e0);
            }
        }
        if (sb != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalCommand(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Command - ScriptType::EngineStructure, b) == 0)
        return VMError::StackOverflow;
    return 0;
}
