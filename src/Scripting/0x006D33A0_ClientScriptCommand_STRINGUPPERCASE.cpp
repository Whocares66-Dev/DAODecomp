#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

class ScriptBackend {
public:
    void ForScript_StringUpperCase(std::wstring* out);
    void ForScript_StringLowerCase(std::wstring* out);
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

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
    int STRINGUPPERCASE(int id, int nArgs);
};

// FUNCTION: 0x006D33A0
int ClientScriptCommand::STRINGUPPERCASE(int id, int nArgs)
{
    std::wstring src;
    std::wstring dst;
    if (g_VirtualMachine->StackPopString(&src) == 0)
        return -639;
    if (id == 0x55)
        ((ScriptBackend*)&src)->ForScript_StringUpperCase(&dst);
    else if (id == 0x56)
        ((ScriptBackend*)&src)->ForScript_StringLowerCase(&dst);
    if (g_VirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}
