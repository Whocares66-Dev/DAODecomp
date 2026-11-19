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
    virtual std::wstring GetText();
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(const std::wstring* key, void* extra);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETSTRINGTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D4770
int ClientScriptCommand::GETSTRINGTOKEN(int commandId, int argumentCount)
{
    std::wstring popped;
    std::wstring result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    SmartData::Token* tok = SmartData::TokenManager::Get()->Find(&popped, 0);
    if (tok != 0)
        result = tok->GetText();
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}
