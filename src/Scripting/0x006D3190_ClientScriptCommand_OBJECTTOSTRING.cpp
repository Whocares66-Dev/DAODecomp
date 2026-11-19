#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    static void Format(std::wstring* dest, const wchar_t* format, ...);
};
}

class CVirtualMachine {
public:
    int StackPopObject(void* out);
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
    int OBJECTTOSTRING(int id, int nArgs);
};

// FUNCTION: 0x006D3190
int ClientScriptCommand::OBJECTTOSTRING(int id, int nArgs)
{
    std::wstring s;
    void* obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, L"%x", obj);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
