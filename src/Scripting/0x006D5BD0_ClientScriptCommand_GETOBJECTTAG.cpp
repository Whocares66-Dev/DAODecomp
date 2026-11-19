#include <windows.h>

namespace std {
class wstring {
public:
    int pad[3];
    wchar_t buf[8];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushString(std::wstring* s);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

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
    int GETOBJECTTAG(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5BD0
int ClientScriptCommand::GETOBJECTTAG(int commandId, int argumentCount)
{
    unsigned int obj;
    std::wstring s;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        s = *(std::wstring*)((char*)p + 0xb8);
    }
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
