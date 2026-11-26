#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <string>
#include "EclipseGame.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "Stub.h"
#include "SmartData/Attribute.h"

template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



class OnlineFeatures {
public:
    void ForScript_GetOnlineStatistic(std::wstring name, int value);
};

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

class CCObject {
public:
    virtual void* ReturnThis();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    int pad[(0x110 - 4) / 4];
    Vector3 position;
};

void __cdecl SetFacing(CCObject* param_1, Vector3* param_2);

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class EngineStructure {
public:
    virtual void vf0(int flags);
    char pad0[0x1c];
    int unk20;
};

class CClientOptions {
public:
    int pad0[62];
    Stub field_0xF8;
};



extern CClientOptions* g_ClientOptions;

class PartyTactics {
public:
    static void* EntryOf(void* id, int index);
};

// From src/Scripting/0x00652050_ScriptCommand_GETSTAT.cpp
// FUNCTION: 0x00652050
int ScriptCommand::GETSTAT(int, int)
{
    std::wstring s;
    int v;
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&s) == 0)
    {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
    {
        return -639;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_GetOnlineStatistic(s, v);
    }
    if (g_pVirtualMachine->StackPushFloat(0.0f) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006556B0_ScriptCommand_SETFACINGPOSITION.cpp
// FUNCTION: 0x006556B0
int ScriptCommand::SETFACINGPOSITION(int, int)
{
    int id;
    Vector3 tmp;
    Vector3 diff;
    Vector3 pos;
    CCObject* obj;
    Vector3* n;

    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    diff.x = 0.0;
    diff.y = 0.0;
    diff.z = 0.0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    obj = (CCObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    if (obj->vf6() == 0)
        return 0;
    obj = (CCObject*)obj->vf6();
    if (obj == 0)
        return 0;
    if (obj->vf6() == 0)
        return 0;
    *(__m128*)&diff = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&obj->position);
    n = Vector3::Normalized(&tmp, &diff);
    *(__m128*)&diff = *(__m128*)n;
    SetFacing(obj, &diff);
    return 0;
}

// From src/Scripting/0x006583F0_ScriptCommand_SETEVENTTYPE.cpp
// FUNCTION: 0x006583F0
int ScriptCommand::SETEVENTTYPE(int, int)
{
    EngineStructure* obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (obj != 0)
        obj->unk20 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void *)(int)obj) == 0)
        return -638;
    if (obj != 0)
        obj->vf0(1);
    return 0;
}

// From src/Scripting/0x00666340_ScriptCommand_GETSHOWSPECIALMOVEFLOATIES.cpp
// FUNCTION: 0x00666340
int ScriptCommand::GETSHOWSPECIALMOVEFLOATIES(int, int)
{
    unsigned char b = g_ClientOptions->field_0xF8.GetByte_0xC();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x0066B050_ScriptCommand_GETTACTICCOMMANDPARAM.cpp
// FUNCTION: 0x0066B050
int ScriptCommand::GETTACTICCOMMANDPARAM(int, int)
{
    int value = 0;
    void* obj;
    int index;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    index = index - 1;
    void* entry = PartyTactics::EntryOf(obj, index);
    if (entry != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)entry + 0xb8);
        value = attr->Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
