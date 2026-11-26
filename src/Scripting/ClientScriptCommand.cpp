#include "ClientScriptCommand.h"
#include <string>
#include <vector>
#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "Animation/AnimationManager.h"
#include <xstring>
#include <stdlib.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <math.h>
#include "EclipseGame.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "GameMode.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include "C2DASource.h" // verified class header (tools/adopt.py)
#include "Equipment.h"
#include "SmartData/Attribute.h"
#include "C2DASource.h"
#include "CRules.h"
#include <CCPlaceable.h>
#include "CCParty.h"
#include "CGameObject.h" // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CCItem.h"
#include "CClientVirtualMachineCommands.h" // verified class header (tools/adopt.py)
#include "CCCreatureStats.h"
#include "ECBase/ECDynArray.h"
#include "GameModeController.h"
#include "GdaStore.h"
#include "CResRef.h"
#include "ResRef.h" // verified class header (tools/adopt.py)

namespace Console
{
class Console
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual ECBase::ECString* Convert(const ECBase::ECString& s, int flag);
    static Console* Get();
};
}

namespace SmartData
{
class TokenObject
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual ECBase::ECString GetString();
};

class TokenManager
{
public:
    void* Find(ECBase::ECString* name, int extra);
    static TokenManager* Get();
};
}

__forceinline ECBase::ECString* AsString(const ECBase::ECString& s)
{
    return (ECBase::ECString*)&s;
}

#pragma pack(push, 1)
struct Blob65 {
    int w0, w1, w2, w3, w4, w5, w6, w7;
    int w8, w9, w10, w11, w12, w13, w14, w15;
    char c;
};

struct LowerPair {
    unsigned short unk0;
    Blob65 src;
    Blob65 out;
};

class CCArea
{
public:
    char pad0[0x80];
    Blob65 res;
};
#pragma pack(pop)

class TacticSub
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void SetState(int on);

private:
    int unk04[3];
};

class TacticFlag
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void SetState(bool on);

private:
    int unk04[3];
};

class PartyTacticEntry
{
public:
    char pad0[0x58];
    TacticFlag s58;
    TacticSub s68;
    char pad1[0x10];
    TacticSub s88;
    char pad2[0x10];
    TacticSub sa8;
    TacticSub sb8;
};

class PartyTactics
{
public:
    static void* __cdecl EntryOf(int id, int index);
};

#define throw(...)
#undef throw
#pragma inline_depth(0)
#define LoadEnvironmentTables()                                                                                        \
    LoadEnvironmentTables();                                                                                           \
    void* FindTableByName(void* name)
#undef LoadEnvironmentTables

int _ftol2_sse();

class OnlineFeatures
{
public:
    unsigned char HasAchievementByIndex(unsigned int index);
};

struct Vec3 {
    float x;
    float y;
    float z;
};

class CCItem;

__declspec(align(16)) struct Vec4f {
    float v[3];
};

extern CRules* g_rules;

extern wchar_t DAT_00adee0c[];

struct Rules {
    char pad[4];
    GdaStore* gdaStore;
};

class WorldTimer;

namespace EC
{
class WorldTimer;
}

DWORD FUN_0041E870();

class CCParty;

class CCreature
{
public:
    char pad0[0xbe0];
    SmartData::Attribute<Equipment*, SmartData::NoMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification>
        equipAttr;
};

extern CClientExoApp* g_clientExoApp;

class GUISystem
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void vslot54();
    virtual void vslot58();
    virtual void vslot5C();
    virtual void vslot60();
    virtual void vslot64();
    virtual void vslot68();
    virtual void vslot6C();
    virtual void vslot70();
    virtual void vslot74();
    virtual void vslot78();
    virtual void vslot7C();
    virtual void vslot80();
    virtual void vslot84();
    virtual void vslot88();
    virtual void vslot8C();
    virtual void vslot90();
    virtual void vslot94();
    virtual void vslot98();
    virtual void vslot9C();
    virtual void vslotA0();
    virtual void vslotA4();
    virtual void vslotA8();
    virtual void vslotAC();
    virtual void vslotB0();
    virtual void vslotB4();
    virtual void vslotB8();
    virtual void vslotBC();
    virtual void vslotC0();
    virtual void vslotC4();
    virtual void vslotC8();
    virtual void vslotCC();
    virtual void vslotD0();
    virtual void vslotD4();
    virtual void vslotD8();
    virtual void vslotDC();
    virtual void vslotE0();
    virtual void vslotE4();
    virtual void vslotE8();
    virtual void vslotEC();
    virtual void vslotF0();
    virtual void vslotF4();
    virtual void vslotF8();
    virtual void vslotFC();
    virtual void vslot100();
    virtual void vslot104();
    virtual void vslot108();
    virtual void vslot10C();
    virtual void vslot110();
    virtual void vslot114();
    virtual void vslot118();
    virtual void vslot11C();
    virtual void vslot120();
    virtual void vslot124();
    virtual void vslot128();
    virtual void vslot12C();
    virtual void vslot130();
    virtual void vslot134();
    virtual void vslot138(ECBase::ECString* s);
};

typedef bool(__thiscall* GUIFindFn)(void* self, ECBase::ECString* a, ECBase::ECString* b);

class ScriptString
{
    wchar_t storage[sizeof(ECBase::ECString) / sizeof(wchar_t)];
    void FUN_004C0D90();
    void FUN_004C0DB0();

public:
    __forceinline ScriptString() { FUN_004C0D90(); }
    __forceinline ~ScriptString() { FUN_004C0DB0(); }
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(this); }
};

class GameObject
{
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCCreature* GetCreature();
};

class EngineStruct
{
public:
    virtual void vslot00(int flag);
    int unk04[7];
    int unk20;
};

class EngineStructure
{
public:
    virtual void vslot00(int flag);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
template <class T> T ECDynArray<T>::s_default;
}

extern CVirtualMachine* g_VirtualMachine;

typedef int(__thiscall* VFn)(void*);

__declspec(align(16)) struct Vec4 {
    float x, y, z;
};

class CClientItem;

// From src/Scripting/0x006D2950_ClientScriptCommand_UNEQUIPITEM.cpp

// FUNCTION: 0x006D2950
int ClientScriptCommand::UNEQUIPITEM(int commandId, int parameterCount)
{
    void* obj;
    int r = g_VirtualMachine->StackPopObject((int*)&obj);
    return r != 0 ? 0 : -0x27f;
}

// From src/Scripting/0x006D2980_ClientScriptCommand_STRINGTOINT.cpp
// FUNCTION: 0x006D2980
int ClientScriptCommand::STRINGTOINT(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((ECBase::ECString*)&s)->WideToLongSigned();
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006D2A90_ClientScriptCommand_GETANIMATIONLENGTH.cpp
// FUNCTION: 0x006D2A90
int ClientScriptCommand::GETANIMATIONLENGTH(int id, int nArgs)
{
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopString(&name) == 0) {
        return -0x27f;
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    float length = mgr->GetAnimationLength(name);
    if (g_VirtualMachine->StackPushFloat(length) == 0) {
        return -0x27e;
    }
    return 0;
}

// From src/Scripting/0x006D2B70_ClientScriptCommand_GETANIMATIONEVENTTIME.cpp
// FUNCTION: 0x006D2B70
int ClientScriptCommand::GETANIMATIONEVENTTIME(int id, int nArgs)
{
    ECBase::ECString name;
    int frame = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&frame) == 0) {
        return -0x27f;
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    float t = mgr->GetEventTime(name, frame);
    if (g_VirtualMachine->StackPushFloat(t) == 0) {
        return -0x27e;
    }
    return 0;
}

// From src/Scripting/0x006D2C60_ClientScriptCommand_INTTOSTRING.cpp
// FUNCTION: 0x006D2C60
int ClientScriptCommand::INTTOSTRING(int id, int nArgs)
{
    long value;
    if (g_VirtualMachine->StackPopInteger((int*)&value) == 0)
        return -0x27f;
    ECBase::ECString s(value, 0);
    if (g_VirtualMachine->StackPushString(&s) == 0) {
        return -0x27e;
    }
    return 0;
}

// From src/Scripting/0x006D2D20_ClientScriptCommand_PRINTTOCONSOLE.cpp
// FUNCTION: 0x006D2D20
int ClientScriptCommand::PRINTTOCONSOLE(int id, int nArgs)
{
    ECBase::ECString text;
    ECBase::ECString other;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return -0x27f;
    return 0;
}

// From src/Scripting/0x006D2DE0_ClientScriptCommand_PROBE.cpp
// FUNCTION: 0x006D2DE0
int ClientScriptCommand::PROBE(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    float f;
    if (g_VirtualMachine->StackPopFloat(&f) == 0)
        return -0x27f;
    return 0;
}

// From src/Scripting/0x006D2E90_ClientScriptCommand_INTTOFLOAT.cpp
// FUNCTION: 0x006D2E90
int ClientScriptCommand::INTTOFLOAT(int commandId, int argumentCount)
{
    int v;
    int r = g_VirtualMachine->StackPopInteger(&v);
    if (r == 0)
        return -0x27f;
    float f = (float)v;
    r = g_VirtualMachine->StackPushFloat(f);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D2EE0_ClientScriptCommand_FLOATTOINT.cpp
// FUNCTION: 0x006D2EE0
int ClientScriptCommand::FLOATTOINT(int commandId, int argumentCount)
{
    float f;
    int r = g_VirtualMachine->StackPopFloat(&f);
    if (r == 0)
        return -0x27f;
    int v = (int)f;
    r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3130_ClientScriptCommand_RANDOM.cpp
// FUNCTION: 0x006D3130
int ClientScriptCommand::RANDOM(int id, int nArgs)
{
    int range;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&range) == 0)
        return -0x27f;
    if (range != 0) {
        result = rand() % range;
        if (range < 0)
            result = -result;
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3190_ClientScriptCommand_OBJECTTOSTRING.cpp
// FUNCTION: 0x006D3190
int ClientScriptCommand::OBJECTTOSTRING(int id, int nArgs)
{
    ECBase::ECString s;
    void* obj;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, L"%x", obj);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D3270_ClientScriptCommand_FINDSUBSTRING.cpp
// FUNCTION: 0x006D3270
int ClientScriptCommand::FINDSUBSTRING(int id, int nArgs)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_VirtualMachine->StackPopString(&haystack) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&needle) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&pos) == 0)
        return -0x27f;
    int found = haystack.find(needle, pos);
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D33A0_ClientScriptCommand_STRINGUPPERCASE.cpp
// FUNCTION: 0x006D33A0
int ClientScriptCommand::STRINGUPPERCASE(int id, int nArgs)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_VirtualMachine->StackPopString(&src) == 0)
        return -639;
    if (id == 0x55)
        ((ECBase::ECString*)&src)->ToUpperAscii(dst);
    else if (id == 0x56)
        ((ECBase::ECString*)&src)->ToLowerAscii(dst);
    if (g_VirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006D34C0_ClientScriptCommand_SENDTPMMESSAGE.cpp
// FUNCTION: 0x006D34C0
int ClientScriptCommand::SENDTPMMESSAGE(int id, int nArgs)
{
    ECBase::ECString text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return -0x27f;
    return 0;
}

// From src/Scripting/0x006D3550_ClientScriptCommand_STRINGTOFLOAT.cpp
// FUNCTION: 0x006D3550
int ClientScriptCommand::STRINGTOFLOAT(int id, int nArgs)
{
    ECBase::ECString s;
    if (!g_VirtualMachine->StackPopString(&s))
        return -0x27f;
    float f = ((ECBase::ECString*)&s)->WideToFloat();
    if (g_VirtualMachine->StackPushFloat(f) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D3620_ClientScriptCommand_COS.cpp
// FUNCTION: 0x006D3620
int ClientScriptCommand::COS(int commandId, int argumentCount)
{
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return -0x27f;
    float c = (float)cos((double)v);
    r = g_VirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3680_ClientScriptCommand_SIN.cpp
// FUNCTION: 0x006D3680
int ClientScriptCommand::SIN(int commandId, int argumentCount)
{
    float buf[2];
    int r = g_VirtualMachine->StackPopFloat(&buf[0]);
    if (r == 0)
        return -0x27f;
    buf[1] = (float)sin((double)buf[0]);
    r = g_VirtualMachine->StackPushFloat(buf[1]);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D36E0_ClientScriptCommand_TAN.cpp
// FUNCTION: 0x006D36E0
int ClientScriptCommand::TAN(int commandId, int nArgs)
{
    float v;
    if (g_VirtualMachine->StackPopFloat(&v) == 0)
        return -0x27f;
    float r = (float)tan((double)v);
    return g_VirtualMachine->StackPushFloat(r) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3740_ClientScriptCommand_ACOS.cpp
// FUNCTION: 0x006D3740
int ClientScriptCommand::ACOS(int commandId, int argumentCount)
{
    float res;
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return -0x27f;
    res = (float)acos((double)v);
    r = g_VirtualMachine->StackPushFloat(res);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D37A0_ClientScriptCommand_ASIN.cpp
// FUNCTION: 0x006D37A0
int ClientScriptCommand::ASIN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return -0x27f;
    b = (float)(a * 0.017453279346227646);
    b = (float)asin((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3810_ClientScriptCommand_ATAN.cpp
// FUNCTION: 0x006D3810
int ClientScriptCommand::ATAN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return -0x27f;
    b = (float)(a * 0.017453279346227646);
    b = (float)atan((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3880_ClientScriptCommand_GETHASACHIEVEMENTBYID.cpp
// FUNCTION: 0x006D3880
int ClientScriptCommand::GETHASACHIEVEMENTBYID(int id, int nArgs)
{
    unsigned char value = 0;
    ECBase::ECString s;
    int arg;
    if (g_VirtualMachine->StackPopInteger(&arg) == 0)
        return -0x27f;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(arg) != 0)
            value = 1;
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D3C30_ClientScriptCommand_SHUTDOWN.cpp
// FUNCTION: 0x006D3C30
int ClientScriptCommand::SHUTDOWN(int id, int nArgs)
{
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* module = g_clientExoApp->GetModule();
        if (module->CurrentArea() != 0) {
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
    return 0;
}

// From src/Scripting/0x006D3D00_ClientScriptCommand_VECTOR.cpp
// FUNCTION: 0x006D3D00
int ClientScriptCommand::VECTOR(int id, int nArgs)
{
    __declspec(align(16)) Vec3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopFloat(&v.x) != 0) {
        if (g_VirtualMachine->StackPopFloat(&v.y) != 0) {
            if (g_VirtualMachine->StackPopFloat(&v.z) != 0)
                return g_VirtualMachine->StackPushVector((float*)&v) != 0 ? 0 : -0x27e;
        }
    }
    return -0x27f;
}

// From src/Scripting/0x006D3D80_ClientScriptCommand_EQUIPITEM.cpp
// FUNCTION: 0x006D3D80
int ClientScriptCommand::EQUIPITEM(int id, int nArgs)
{
    int creatureId;
    int itemId;
    int slot;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&slot) == 0)
        return -0x27f;
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        CCItem* item = (CCItem*)g_clientExoApp->GetItemById(itemId);
        if (item != 0)
            creature->Equip(item, slot, -1);
    }
    return 0;
}

// From src/Scripting/0x006D3E10_ClientScriptCommand_GETISOBJECTVALID.cpp
// FUNCTION: 0x006D3E10
int ClientScriptCommand::GETISOBJECTVALID(int id, int nArgs)
{
    void* obj;
    int found = 0;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    if (g_clientExoApp->GetGameObjectById((int)obj) != 0)
        found = 1;
    int r = g_VirtualMachine->StackPushInteger(found);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D3E70_ClientScriptCommand_GETOBJECTBYTAG.cpp
// FUNCTION: 0x006D3E70
int ClientScriptCommand::GETOBJECTBYTAG(int id, int nArgs)
{
    int value = -1;
    ECBase::ECString name;
    int tag;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&tag) == 0)
        return -0x27f;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0)
        value = module->ForScript_GetObjectByTag(&name, tag);
    if (g_VirtualMachine->StackPushObject(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D4030_ClientScriptCommand_GETCURRENTANIMATION.cpp
// FUNCTION: 0x006D4030
int ClientScriptCommand::GETCURRENTANIMATION(int commandId, int argumentCount)
{
    int anim = 0;
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        anim = o->GetPlayingAnimation();
    int r = g_VirtualMachine->StackPushInteger(anim);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D40A0_ClientScriptCommand_SETANIMATION.cpp
// FUNCTION: 0x006D40A0
int ClientScriptCommand::SETANIMATION(int id, int nArgs)
{
    int objId = -1;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    unsigned short animArr[2];
    if (g_VirtualMachine->StackPopInteger((int*)animArr) == 0)
        return -0x27f;
    void* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        typedef void(__thiscall * AnimFn)(void*, int, float, float, int);
        void** vt = *(void***)obj;
        ((AnimFn)vt[0xb0 / 4])(obj, animArr[0], 1.0f, -2.0f, 1);
    }
    return 0;
}

// From src/Scripting/0x006D4120_ClientScriptCommand_PLAYFIREANDFORGETANIMATION.cpp
// FUNCTION: 0x006D4120
int ClientScriptCommand::PLAYFIREANDFORGETANIMATION(int id, int nArgs)
{
    int obj = -1;
    int anim;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&anim) == 0)
        return -0x27f;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->PlayOverlayAnimation((unsigned short)anim, 0, 5.0f);
    return 0;
}

// From src/Scripting/0x006D4380_ClientScriptCommand_EXIT.cpp
// FUNCTION: 0x006D4380
int ClientScriptCommand::EXIT(int commandId, int argumentCount)
{
    int local_8 = 0;
    int local_4 = 0;
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0)
        return -0x27f;
    if (argumentCount > 1 && g_VirtualMachine->StackPopInteger(&local_4) == 0)
        return -0x27f;
    g_VirtualMachine->balancedRun = 0;
    if (local_8 != 0) {
        g_clientExoApp->ReturnToStartMenu(0);
        return 0;
    }
    EclipseGame::Get()->RequestExit(local_4);
    EclipseGame::Get()->Shutdown();
    return 0;
}

// From src/Scripting/0x006D4CE0_ClientScriptCommand_ISINDIALOG.cpp
// FUNCTION: 0x006D4CE0
int ClientScriptCommand::ISINDIALOG(int commandId, int argumentCount)
{
    int inDialog = 0;
    GameModeController* ctl = g_clientExoApp->gameModeController;
    if (ctl != 0) {
        GameMode* mode = ctl->currentModeObject;
        if (mode != 0 && mode->modeNumber == 4)
            inDialog = 1;
    }
    int r = g_VirtualMachine->StackPushInteger(inDialog);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D4D20_ClientScriptCommand_SETCOMBATSTATE.cpp
// FUNCTION: 0x006D4D20
int ClientScriptCommand::SETCOMBATSTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return -0x27f;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state == 1);
    return 0;
}

// From src/Scripting/0x006D4F60_ClientScriptCommand_VECTORTOSTRING.cpp
// FUNCTION: 0x006D4F60
int ClientScriptCommand::VECTORTOSTRING(int commandId, int argumentCount)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopVector(vec.v) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, L"%f, %f, %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D5120_ClientScriptCommand_GET2DARESOURCE.cpp
// FUNCTION: 0x006D5120
int ClientScriptCommand::GET2DARESOURCE(int commandId, int argumentCount)
{
    ECBase::ECString name;
    ECBase::ECString result;
    int tableId = -1;
    int rowId;
    if (!g_VirtualMachine->StackPopInteger(&tableId))
        return -0x27f;
    if (!g_VirtualMachine->StackPopString(&name))
        return -0x27f;
    if (!g_VirtualMachine->StackPopInteger(&rowId))
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table) {
        unsigned int crc = ((ECBase::ECString*)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32();
        table->GetStringByRowId(rowId, crc, &result);
    }
    if (!g_VirtualMachine->StackPushResource(&result))
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D54C0_ClientScriptCommand_GET2DAINT.cpp
// FUNCTION: 0x006D54C0
int ClientScriptCommand::GET2DAINT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    int value = 0;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(id);
    if (table != 0) {
        table->GetIntByRowId(row,
            ((ECBase::ECString*)&((ECBase::ECString*)&popped)->Trim(DAT_00adee0c))->ToLowerAscii().Crc32(), &value);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D5650_ClientScriptCommand_GET2DAFLOAT.cpp
// FUNCTION: 0x006D5650
int ClientScriptCommand::GET2DAFLOAT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    float value = 0.0f;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(id);
    if (table != 0) {
        table->GetFloatByRowId(row,
            ((ECBase::ECString*)&((ECBase::ECString*)&popped)->Trim(DAT_00adee0c))->ToLowerAscii().Crc32(), &value);
    }
    if (g_VirtualMachine->StackPushFloat(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D57E0_ClientScriptCommand_GET2DAROWS.cpp
// FUNCTION: 0x006D57E0
int ClientScriptCommand::GET2DAROWS(int commandId, int argumentCount)
{
    void* rows = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(tableId));
    if (table != 0) {
        // vf14 returns the row count in this implementation despite its void declaration.
        typedef void*(__thiscall * RowCountMethod)(C2DASource*);
        rows = reinterpret_cast<RowCountMethod>((*reinterpret_cast<void***>(table))[5])(table);
    }
    int r = g_VirtualMachine->StackPushInteger((int)rows);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D5850_ClientScriptCommand_GET2DACOLUMNS.cpp
// FUNCTION: 0x006D5850
int ClientScriptCommand::GET2DACOLUMNS(int commandId, int argumentCount)
{
    int columns = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table != 0)
        columns = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(columns);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D59E0_ClientScriptCommand_GETISVISIBLE.cpp
// FUNCTION: 0x006D59E0
int ClientScriptCommand::GETISVISIBLE(int commandId, int argumentCount)
{
    void* obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    void* o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        visible = *(unsigned char*)((char*)o + 0x23c);
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D5BD0_ClientScriptCommand_GETOBJECTTAG.cpp
// FUNCTION: 0x006D5BD0
int ClientScriptCommand::GETOBJECTTAG(int commandId, int argumentCount)
{
    int obj;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        s = *(ECBase::ECString*)((char*)p + 0xb8);
    }
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D5CB0_ClientScriptCommand_GETTIME.cpp
// FUNCTION: 0x006D5CB0
int ClientScriptCommand::GETTIME(int commandId, int argumentCount)
{
    DWORD t = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->worldTimer != 0)
        t = FUN_0041E870();
    int r = g_VirtualMachine->StackPushInteger((int)t);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D5D40_ClientScriptCommand_GETACTIVEWEAPONSET.cpp
// FUNCTION: 0x006D5D40
int ClientScriptCommand::GETACTIVEWEAPONSET(int commandId, int argumentCount)
{
    int weaponSet = 0;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCreature* c = (CCreature*)(g_clientExoApp->GetCreatureById(id));
        if (c != 0) {
            Equipment* e = c->equipAttr.Get();
            weaponSet = e->GetActiveWeaponSet();
        }
    }
    int r = g_VirtualMachine->StackPushInteger(weaponSet);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D5DB0_ClientScriptCommand_SWITCHWEAPONSET.cpp
// FUNCTION: 0x006D5DB0
int ClientScriptCommand::SWITCHWEAPONSET(int commandId, int argumentCount)
{
    int value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature* c = g_clientExoApp->GetCreatureById(id);
        if (c != 0)
            c->ForScript_SwitchWeaponSet(value);
    }
    return 0;
}

// From src/Scripting/0x006D5ED0_ClientScriptCommand_GUIPRINTHIERARCHY.cpp
// FUNCTION: 0x006D5ED0
int ClientScriptCommand::GUIPRINTHIERARCHY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    GUISystem* gui = (GUISystem*)(g_clientExoApp->guiSystem);
    if (gui != 0)
        gui->vslot138(&s);
    return 0;
}

// From src/Scripting/0x006D5F90_ClientScriptCommand_GUIFINDELEMENT.cpp
// FUNCTION: 0x006D5F90
int ClientScriptCommand::GUIFINDELEMENT(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return -0x27f;
    bool found = false;
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        int* vt = *(int**)gui;
        GUIFindFn fn = (GUIFindFn)vt[0x13c / 4];
        found = fn(gui, &a, &b);
    }
    if (g_VirtualMachine->StackPushInteger(found ? 1 : 0) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D6AF0_ClientScriptCommand_GETM2DASTRING.cpp
// FUNCTION: 0x006D6AF0
int ClientScriptCommand::GETM2DASTRING(int commandId, int argumentCount)
{
    int tableId = -1;
    ScriptString name;
    ScriptString value;
    ScriptString resource;
    float fval = 0.0f;
    int row = 0;
    int ival = 0;
    ScriptString tableName;
    if (!g_VirtualMachine->StackPopInteger(&tableId))
        return -639;
    if (!g_VirtualMachine->StackPopString(&name.value()))
        return -639;
    if (!g_VirtualMachine->StackPopInteger(&row))
        return -639;
    if (argumentCount > 3 && !g_VirtualMachine->StackPopString(&tableName.value()))
        return -639;
    C2DASource* src = 0;
    if (g_rules) {
        if (tableId != -1) {
            GdaStore* store = g_rules->gdaStore;
            src = store->FindTable(tableId);
        } else {
            GdaStore* store = g_rules->gdaStore;
            src = store->FindTableByName(&tableName.value());
        }
    }
    switch (commandId) {
    case 99:
        if (src)
            src->GetStringByRowId(row, name.value().Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &value);
        if (!g_VirtualMachine->StackPushString(&value.value()))
            return -638;
        break;
    case 100:
        if (src) {
            unsigned crc = name.value().Trim(DAT_00adee0c).ToLowerAscii().Crc32();
            src->GetStringByRowId(row, crc, &resource);
        }
        if (!g_VirtualMachine->StackPushResource(&resource.value()))
            return -638;
        break;
    case 101:
        if (src)
            src->GetIntByRowId(row, name.value().Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &ival);
        if (!g_VirtualMachine->StackPushInteger(ival))
            return -638;
        break;
    case 102:
        if (src)
            src->GetFloatByRowId(row, name.value().Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &fval);
        if (!g_VirtualMachine->StackPushFloat(fval))
            return -638;
        break;
    }
    return 0;
}

// From src/Scripting/0x006D6FD0_ClientScriptCommand_GETM2DAROWS.cpp
// FUNCTION: 0x006D6FD0
int ClientScriptCommand::GETM2DAROWS(int commandId, int argumentCount)
{
    int tableId = -1;
    int value = 0;
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    if (argumentCount > 1) {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return -0x27f;
    }
    C2DASource* table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        table = static_cast<C2DASource*>(store->FindTableByName(&name));
    }
    if (table != 0) {
        // vf14 returns the row count in EAX in the game ABI.
        typedef int(__thiscall * RowCount)(C2DASource*);
        C2DASource* source = reinterpret_cast<C2DASource*>(table);
        value = (*reinterpret_cast<RowCount**>(source))[0x14 / sizeof(void*)](source);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D70E0_ClientScriptCommand_GETM2DACOLUMNS.cpp
// FUNCTION: 0x006D70E0
int ClientScriptCommand::GETM2DACOLUMNS(int commandId, int argumentCount)
{
    int tableId = -1;
    int count = 0;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable((unsigned int)tableId);
    if (table != 0)
        count = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D73C0_ClientScriptCommand_GETCURRENTSCRIPTNAME.cpp
// FUNCTION: 0x006D73C0
int ClientScriptCommand::GETCURRENTSCRIPTNAME(int commandId, int argumentCount)
{
    CVirtualMachine* vm = g_VirtualMachine;
    ECBase::ECString* n = &vm->scripts[vm->nestingLevel].name;
    int r = vm->StackPushString(n);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D7640_ClientScriptCommand_RANDOMFLOAT.cpp
// FUNCTION: 0x006D7640
int ClientScriptCommand::RANDOMFLOAT(int commandId, int argumentCount)
{
    static unsigned int s_randomSeed;
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    int r = (int)((s_randomSeed >> 0x10) & 0x7fff);
    float f = (float)((double)r * 3.0518509447574615e-05);
    int ok = g_VirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D7840_ClientScriptCommand_SETSTEALTHENABLED.cpp
// FUNCTION: 0x006D7840
int ClientScriptCommand::SETSTEALTHENABLED(int commandId, int argumentCount)
{
    int value = 0;
    int id;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return -0x27f;
    if (argumentCount > 1) {
        if (g_VirtualMachine->StackPopInteger(&value) == 0)
            return -0x27f;
    }
    GameObject* obj = (GameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        CCCreature* c = obj->GetCreature();
        if (c != 0 && commandId == 0x77)
            c->SetStealthEnabled(value);
    }
    return 0;
}

// From src/Scripting/0x006D78C0_ClientScriptCommand_SETPLACEABLESTATE.cpp
// FUNCTION: 0x006D78C0
int ClientScriptCommand::SETPLACEABLESTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return -0x27f;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById((unsigned int)obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(state, 0);
    return 0;
}

// From src/Scripting/0x006D7920_ClientScriptCommand_GETPLACEABLESTATE.cpp
// FUNCTION: 0x006D7920
int ClientScriptCommand::GETPLACEABLESTATE(int commandId, int argumentCount)
{
    void* obj;
    int result = -1;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    void* p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        result = *(unsigned short*)((char*)p + 0x658);
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D7980_ClientScriptCommand_GETEFFECTID.cpp
// FUNCTION: 0x006D7980
int ClientScriptCommand::GETEFFECTID(int commandId, int argumentCount)
{
    EngineStruct* obj;
    if (g_VirtualMachine->StackPopEngineStructure(3, (void**)&obj) == 0)
        return -0x27f;
    int v = -1;
    if (obj != 0)
        v = obj->unk20;
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return -0x27e;
    if (obj != 0)
        obj->vslot00(1);
    return 0;
}

// From src/Scripting/0x006D79E0_ClientScriptCommand_ISEFFECTVALID.cpp
// FUNCTION: 0x006D79E0
int ClientScriptCommand::ISEFFECTVALID(int commandId, int argumentCount)
{
    EngineStructure* obj = 0;
    if (g_VirtualMachine->StackPopEngineStructure(3, (void**)(int*)&obj) == 0)
        return -0x27f;
    int result = 1;
    if (obj == 0 || ((int*)obj)[9] == 0 || ((int*)obj)[0x12] == 1)
        result = 0;
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    if (obj != 0)
        obj->vslot00(1);
    return 0;
}

// From src/Scripting/0x006D7AD0_ClientScriptCommand_GETHERO.cpp
// FUNCTION: 0x006D7AD0
int ClientScriptCommand::GETHERO(int commandId, int argumentCount)
{
    int hero = -1;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        hero = party->GetHero();
    }
    int r = g_VirtualMachine->StackPushObject(hero);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D7BE0_ClientScriptCommand_GETOBJECTVISIBILITY.cpp
// FUNCTION: 0x006D7BE0
int ClientScriptCommand::GETOBJECTVISIBILITY(int commandId, int argumentCount)
{
    void* obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    void* o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        visible = ((unsigned char(__thiscall*)(void*))(*(void***)o)[0x138 / 4])(o);
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D7DE0_ClientScriptCommand_SETPRIMARYCONTROLLED.cpp
// FUNCTION: 0x006D7DE0
int ClientScriptCommand::SETPRIMARYCONTROLLED(int commandId, int argumentCount)
{
    void* obj;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
        creature->ForScript_SetControllable(true);
        if (creature != 0 && creature->controllable) {
            int click = ((int(__thiscall*)(CCCreature*))((void**)*(void**)creature)[0x1d0 / 4])(creature);
            if (click == 0)
                party->SetSelection((unsigned int)obj, (unsigned char)click, 1);
        }
    }
    return 0;
}

// From src/Scripting/0x006D7F30_ClientScriptCommand_GETPLACEABLEBASETYPE.cpp
// FUNCTION: 0x006D7F30
int ClientScriptCommand::GETPLACEABLEBASETYPE(int commandId, int argumentCount)
{
    void* obj;
    unsigned int result = 0;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    void* p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        result = *(unsigned char*)((char*)p + 0x638);
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D7F90_ClientScriptCommand_GETBASEITEMTYPE.cpp
// FUNCTION: 0x006D7F90
int ClientScriptCommand::GETBASEITEMTYPE(int commandId, int argumentCount)
{
    int itemId = 0xffffffff;
    unsigned int value = 0;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
        value = *(unsigned short*)((char*)item + 0x464);
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D8000_ClientScriptCommand_GETCREATURETREASURECATEGORY.cpp
// FUNCTION: 0x006D8000
int ClientScriptCommand::GETCREATURETREASURECATEGORY(int commandId, int argumentCount)
{
    void* obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    int creature = (int)g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        value = *(int*)(creature + 0xbd0);
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D80C0_ClientScriptCommand_GETCREATURERACIALTYPE.cpp
// FUNCTION: 0x006D80C0
int ClientScriptCommand::GETCREATURERACIALTYPE(int commandId, int argumentCount)
{
    void* obj;
    int racial = -1;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    CGameObject* go = g_clientExoApp->GetGameObjectById((int)obj);
    if (go != 0) {
        CCCreature* c = (CCCreature*)go->GetCreature();
        if (c != 0)
            racial = c->GetRacialType();
    }
    int pushed = g_VirtualMachine->StackPushInteger(racial);
    return pushed != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D86F0_ClientScriptCommand_GETSELECTEDCHARACTER.cpp
// FUNCTION: 0x006D86F0
int ClientScriptCommand::GETSELECTEDCHARACTER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return -0x27f;
    if (g_clientExoApp->GetParty() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        value = party->selectedIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D8780_ClientScriptCommand_GETCONTROLLEDCHARACER.cpp
// FUNCTION: 0x006D8780
int ClientScriptCommand::GETCONTROLLEDCHARACER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return -0x27f;
    if (g_clientExoApp->GetParty() != 0) {
        CCParty* party = g_clientExoApp->GetParty();
        value = party->activePartyIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D8900_ClientScriptCommand_GETISDEAD.cpp
// FUNCTION: 0x006D8900
int ClientScriptCommand::GETISDEAD(int commandId, int argumentCount)
{
    int value = 0;
    int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    char* o = (char*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        if (((VFn)((void**)(*(void**)o))[4])(o) != 0) {
            char* p = (char*)((VFn)((void**)(*(void**)o))[4])(o);
            SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                SmartData::ObserverNotification>* a = (SmartData::Attribute<void*, SmartData::NoMemberLookup,
                SmartData::InternalStorage, SmartData::ObserverNotification>*)(p + 0x7c4);
            if (a->Get() != 0) {
                value = ((VFn)((void**)(*(void**)p))[0x1d0 / 4])(p);
            }
        }
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return (r != 0) ? 0 : -0x27e;
}

// From src/Scripting/0x006D89A0_ClientScriptCommand_GETPARTYSIZE.cpp
// FUNCTION: 0x006D89A0
int ClientScriptCommand::GETPARTYSIZE(int commandId, int argumentCount)
{
    int count = 0;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        int n = party->activePartyIds.InlineSize();
        count = n;
    }
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D9200_ClientScriptCommand_GETREMAININGCOOLDOWN.cpp
// FUNCTION: 0x006D9200
int ClientScriptCommand::GETREMAININGCOOLDOWN(int commandId, int argumentCount)
{
    int objectId = 0xffffffff;
    int cooldownId;
    float remaining;

    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    cooldownId = 0;
    if (g_VirtualMachine->StackPopInteger(&cooldownId) == 0)
        return -0x27f;
    ECBase::ECString name;
    if (argumentCount >= 3) {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return -0x27f;
    }
    remaining = 0.0f;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        CCCreatureStats* sb = creature->stats.Get();
        remaining = sb->ForScript_GetRemainingCooldown(cooldownId, (unsigned int)&name);
    }
    if (g_VirtualMachine->StackPushFloat(remaining) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D9330_ClientScriptCommand_GETITEMMATERIALTYPE.cpp
// FUNCTION: 0x006D9330
int ClientScriptCommand::GETITEMMATERIALTYPE(int commandId, int argumentCount)
{
    int obj = 0xffffffff;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)item + 0x4fc))
                    ->Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D96B0_ClientScriptCommand_FIREPROJECTILE.cpp
// FUNCTION: 0x006D96B0
int ClientScriptCommand::FIREPROJECTILE(int commandId, int argumentCount)
{
    int a = 0;
    if (g_VirtualMachine->StackPopInteger(&a) == 0)
        return -0x27f;
    Vec4 v1;
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    if (g_VirtualMachine->StackPopVector(&v1.x) == 0)
        return -0x27f;
    Vec4 v2;
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 0.0f;
    if (commandId == 0x9c && g_VirtualMachine->StackPopVector(&v2.x) == 0)
        return -0x27f;
    int b = -1;
    if (commandId == 0x9d && g_VirtualMachine->StackPopObject(&b) == 0)
        return -0x27f;
    int c = 0;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return -0x27f;
    int d = 0;
    if (commandId == 0x9c && g_VirtualMachine->StackPopInteger(&d) == 0)
        return -0x27f;
    int e = -1;
    if (g_VirtualMachine->StackPopObject(&e) == 0)
        return -0x27f;
    int r = -1;
    if (a != 0) {
        CProjectileManager* mgr = g_clientExoApp->projectileManager;
        CProjectile* p = mgr->NewProjectile();
        r = p->CGameObject_data.Get();
        p->projectileRow = a;
        *(__m128*)&p->sourcePosition = *(__m128*)&v1;
        *(__m128*)&p->destination = *(__m128*)&v2;
        p->targetId = b;
        p->attachedVfxRow = c;
        p->wideAngle = d != 0;
        p->eventTargetId = e;
        CCItem* item = g_clientExoApp->GetItemById(b);
        if (item == 0 || item->GetArea() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_VirtualMachine->StackPushObject(r) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D9890_ClientScriptCommand_GETITEMVALUE.cpp
// FUNCTION: 0x006D9890
int ClientScriptCommand::GETITEMVALUE(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject((int*)&obj) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>*)((char*)item + 0x5a8))
                    ->Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D99F0_ClientScriptCommand_PRINTTOLOG.cpp
// FUNCTION: 0x006D99F0
int ClientScriptCommand::PRINTTOLOG(int commandId, int argumentCount)
{
    ECBase::ECString s;
    int n = 0;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&n) == 0)
        return -0x27f;
    ((CClientVirtualMachineCommands*)this)->LogScriptOutput(&s, n);
    return 0;
}

// From src/Scripting/0x006D9F50_ClientScriptCommand_GETCREATUREPROPERTY.cpp
// FUNCTION: 0x006D9F50
int ClientScriptCommand::GETCREATUREPROPERTY(int commandId, int argumentCount)
{
    float value = -1.0f;
    int r = CClientVirtualMachineCommands::PopCreaturePropertyValue(&value);
    if (r != 0)
        return r;
    r = g_VirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D2830_ClientScriptCommand_CONSOLECOMMAND.cpp
// FUNCTION: 0x006D2830
int ClientScriptCommand::CONSOLECOMMAND(int commandId, int parameterCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    Console::Console* console = Console::Console::Get();
    result = *console->Convert(popped, 0);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D4560_ClientScriptCommand_GETINTTOKEN.cpp
// FUNCTION: 0x006D4560
int ClientScriptCommand::GETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int result = -1;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    SmartData::TokenObject* found = (SmartData::TokenObject*)SmartData::TokenManager::Get()->Find(&name, 0);
    if (found != 0) {
        result = AsString(found->GetString())->WideToLongSigned();
    }
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D4E00_ClientScriptCommand_GETAREANAME.cpp
// FUNCTION: 0x006D4E00
int ClientScriptCommand::GETAREANAME(int commandId, int argumentCount)
{
    LowerPair p;
    ECBase::ECString result;
    CCObject* obj = (CCObject*)g_clientExoApp->GetControlledCreature();
    if (obj != 0) {
        CCArea* area = obj->Area();
        if (area != 0) {
            char refBuf[0x41];
            ResRef* ref = (ResRef*)refBuf;
            ref->ResRef::ResRef();
            p.src = area->res;
            ((CResRef*)ref)->CopyLowered((CResRef*)&p.out, (const CResRef*)&p.src);
            char* text = ref->ToCString();
            result = text;
        }
        if (g_VirtualMachine->StackPushString(&result) == 0)
            return -0x27e;
    }
    return 0;
}

// From src/Scripting/0x006D7CB0_ClientScriptCommand_SETTACTICENTRY.cpp
// FUNCTION: 0x006D7CB0
int ClientScriptCommand::SETTACTICENTRY(int commandId, int argumentCount)
{
    int idx;
    int obj;
    int b;
    int c;
    int d;
    int e;
    int f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&idx) == 0)
        return -0x27f;
    idx = idx - 1;
    if (g_VirtualMachine->StackPopInteger(&b) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&d) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&e) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&f) == 0)
        return -0x27f;
    PartyTacticEntry* p = (PartyTacticEntry*)PartyTactics::EntryOf(obj, idx);
    if (p != 0) {
        p->s58.SetState(b != 0);

        p->s68.SetState(c);
        p->s88.SetState(d);
        p->sa8.SetState(e);
        p->sb8.SetState(f);
    }
    return 0;
}
