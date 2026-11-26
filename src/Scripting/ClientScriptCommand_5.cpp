#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>
#include "ECBase/ECString.h"

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static float Magnitude(const Vector3& v);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Token {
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
    virtual void SetFormatted(ECBase::ECString* s);
};
class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(ECBase::ECString* name, void* zero);
};
}

// From src/Scripting/0x006D3F60_ClientScriptCommand_GETDISTANCEBETWEENOBJECTS.cpp
// FUNCTION: 0x006D3F60
int ClientScriptCommand::GETDISTANCEBETWEENOBJECTS(int id, int nArgs)
{
    float dist = -1.0f;
    int id1;
    if (g_VirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    int id2;
    if (g_VirtualMachine->StackPopObject(&id2) == 0)
        return -0x27f;
    int o1 = g_clientExoApp->GetObjectById(id1);
    int o2 = g_clientExoApp->GetObjectById(id2);
    if (o1 != 0 && o2 != 0) {
        Vector3 diff;
        *(__m128*)&diff = _mm_sub_ps(*(__m128*)((char*)o1 + 0x120), *(__m128*)((char*)o2 + 0x120));
        dist = Vector3::Magnitude(diff);
    }
    return g_VirtualMachine->StackPushFloat(dist) ? 0 : -0x27e;
}

// From src/Scripting/0x006D48B0_ClientScriptCommand_SETFLOATTOKEN.cpp
// FUNCTION: 0x006D48B0
int ClientScriptCommand::SETFLOATTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float value;
    int flag = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -0x27f;
    SmartData::Token* token = SmartData::TokenManager::Get()->Find(&name, 0);
    if (token != 0) {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, (unsigned short*)L"%f", (double)value);
        token->SetFormatted(&text);
        flag = 1;
    }
    int pushed = g_VirtualMachine->StackPushInteger(flag);
    if (pushed == 0)
        return -0x27e;
    return 0;
}
