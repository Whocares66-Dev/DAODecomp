#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

class ScriptBackend {
public:
    float ForScript_GetRemainingCooldown(unsigned int a, unsigned int b);
};

namespace SmartData {
class Attribute {
public:
    ScriptBackend* Get();
};
}

class CClientCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute attr7C4;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(unsigned int* out);
    int StackPopString(std::wstring* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETREMAININGCOOLDOWN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9200
int ClientScriptCommand::GETREMAININGCOOLDOWN(int commandId, int argumentCount)
{
    unsigned int objectId = 0xffffffff;
    unsigned int cooldownId;
    float remaining;

    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    cooldownId = 0;
    if (g_VirtualMachine->StackPopInteger(&cooldownId) == 0)
        return -0x27f;
    std::wstring name;
    if (argumentCount >= 3) {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return -0x27f;
    }
    remaining = 0.0f;
    CClientCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        ScriptBackend* sb = creature->attr7C4.Get();
        remaining = sb->ForScript_GetRemainingCooldown(cooldownId, (unsigned int)&name);
    }
    if (g_VirtualMachine->StackPushFloat(remaining) == 0)
        return -0x27e;
    return 0;
}
