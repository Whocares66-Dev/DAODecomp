#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ScriptBackend {
public:
    int ForScript_StringToInt();
};

namespace SmartData {
class TokenObject {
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
    virtual std::wstring GetString();
};

class TokenManager {
public:
    void* Find(std::wstring* name, int extra);
    static TokenManager* Get();
};
}

class ClientScriptCommand {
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
    virtual void unk3C(int value);
    int GETINTTOKEN(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

__forceinline ScriptBackend* AsBackend(const std::wstring& s)
{
    return (ScriptBackend*)&s;
}

// FUNCTION: 0x006D4560
int ClientScriptCommand::GETINTTOKEN(int commandId, int argumentCount)
{
    std::wstring name;
    int result = -1;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    SmartData::TokenObject* found = (SmartData::TokenObject*)SmartData::TokenManager::Get()->Find(&name, 0);
    if (found != 0) {
        result = AsBackend(found->GetString())->ForScript_StringToInt();
    }
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    return 0;
}
