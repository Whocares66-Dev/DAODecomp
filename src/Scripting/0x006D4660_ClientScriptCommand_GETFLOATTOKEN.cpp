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
    int pad0;
    int buf4;
    int pad8[3];
    unsigned int unk14;
    unsigned int unk18;
    ~ScriptBackend();
    float ForScript_StringToFloat();
};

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
    virtual void vslot28();
    virtual void vslot2C();
    virtual ScriptBackend GetValue();
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(std::wstring* name, void* dflt);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETFLOATTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4660
int ClientScriptCommand::GETFLOATTOKEN(int commandId, int argumentCount)
{
    std::wstring name;
    float value = -1.0f;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    SmartData::Token* tok = SmartData::TokenManager::Get()->Find(&name, 0);
    if (tok != 0) {
        value = tok->GetValue().ForScript_StringToFloat();
    }
    if (g_VirtualMachine->StackPushFloat(value) == 0)
        return -0x27e;
    return 0;
}
