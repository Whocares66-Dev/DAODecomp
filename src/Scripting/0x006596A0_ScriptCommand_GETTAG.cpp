#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    int x;
    std::wstring* GetAddress_0xC() const;
};

class Holder {
public:
    int pad[0x130 / 4];
    Stub stub;
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual class Holder* vf4C();
    char pad4[0x14 - 4];
    char type;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETTAG(int, int);
};

// FUNCTION: 0x006596A0
int ScriptCommand::GETTAG(int, int)
{
    int id;
    std::wstring s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        std::wstring* p;
        if (obj->vf18() != 0) {
            p = (std::wstring*)((char*)obj->vf18() + 0xb8);
        }
        else if (obj->type == 4) {
            p = (std::wstring*)((char*)obj->vf08() + 0x180);
        }
        else if (obj->type == 3) {
            p = (std::wstring*)((char*)obj->vf1C() + 0x24c);
        }
        else if (obj->type == 0x11) {
            Holder* h = obj->vf4C();
            p = h->stub.GetAddress_0xC();
        }
        else
            goto push;
        s = *p;
    }
push:
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
