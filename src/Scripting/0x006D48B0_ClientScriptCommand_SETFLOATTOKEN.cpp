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

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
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
    virtual void SetFormatted(std::wstring* s);
};
class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(std::wstring* name, void* zero);
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopFloat(float* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int SETFLOATTOKEN(int commandId, int argumentCount);
};

// FUNCTION: 0x006D48B0
int ClientScriptCommand::SETFLOATTOKEN(int commandId, int argumentCount)
{
    std::wstring name;
    float value;
    int flag = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -0x27f;
    SmartData::Token* token = SmartData::TokenManager::Get()->Find(&name, 0);
    if (token != 0) {
        std::wstring text;
        ECBase::ECString::Format(&text, (unsigned short*)L"%f", (double)value);
        token->SetFormatted(&text);
        flag = 1;
    }
    int pushed = g_VirtualMachine->StackPushInteger(flag);
    if (pushed == 0)
        return -0x27e;
    return 0;
}
