#include <windows.h>

namespace std {
class wstring {
public:
    int pad0[3];
    wchar_t buf[8];
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    unsigned find(int c, unsigned pos);
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(unsigned count);
};
}

class CVirtualMachine {
public:
    int StackPopObject(void** obj);
    int StackPopResource(std::wstring* res);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCObjectCtl {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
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
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual bool IsActive();
};

class CCObject {
public:
    char pad0[0x70];
    CCObjectCtl ctl;
    int ForScript_IsDead();
    unsigned char BeginConversation(int initiator, std::wstring* dialog);
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int BEGINCONVERSATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D9A0
int ScriptCommand::BEGINCONVERSATION(int, int argc)
{
    void* objs[2];
    objs[1] = (void*)-1;
    objs[0] = (void*)-1;
    int value = 0;
    std::wstring resource;
    if (argc > 0) {
        if (g_pVirtualMachine->StackPopObject(&objs[0]) == 0)
            return -639;
        if (g_pVirtualMachine->StackPopObject(&objs[1]) == 0)
            return -639;
        if (g_pVirtualMachine->StackPopResource(&resource) == 0)
            return -639;
    }
    std::wstring name(resource);
    name = ((ECBase::ECString*)&name)->Left(name.find(0x2e, 0));
    if (objs[0] == objs[1])
        objs[0] = (void*)g_clientExoApp->GetControlledCreatureId();
    CCObject* obj = g_clientExoApp->GetObjectById((unsigned)objs[1]);
    if (obj != 0) {
        if (obj->ctl.IsActive()) {
            if (obj->ForScript_IsDead() == 0)
                value = obj->BeginConversation((int)objs[0], &name);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
