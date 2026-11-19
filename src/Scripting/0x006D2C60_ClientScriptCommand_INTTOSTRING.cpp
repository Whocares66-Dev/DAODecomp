#include <windows.h>

namespace ECBase {
class ECString {
public:
    void* FromLong(long value, const wchar_t* format);
};
}

namespace std {
class wstring {
public:
    wchar_t pad[14];
    __forceinline wstring(long v) {
        ((ECBase::ECString*)this)->FromLong(v, 0);
    }
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(long* out);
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
    int INTTOSTRING(int id, int nArgs);
};

// FUNCTION: 0x006D2C60
int ClientScriptCommand::INTTOSTRING(int id, int nArgs)
{
    long value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    std::wstring s(value);
    if (g_VirtualMachine->StackPushString(&s) == 0) {
        return -0x27e;
    }
    return 0;
}
