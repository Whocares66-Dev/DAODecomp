#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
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
    int GETISDEAD(int commandId, int argumentCount);
};

typedef int (__thiscall *VFn)(void*);

// FUNCTION: 0x006D8900
int ClientScriptCommand::GETISDEAD(int commandId, int argumentCount)
{
    int value = 0;
    unsigned int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    char* o = (char*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        if (((VFn)((void**)(*(void**)o))[4])(o) != 0) {
            char* p = (char*)((VFn)((void**)(*(void**)o))[4])(o);
            SmartData::Attribute* a = (SmartData::Attribute*)(p + 0x7c4);
            if (a->Get() != 0) {
                value = ((VFn)((void**)(*(void**)p))[0x1d0 / 4])(p);
            }
        }
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return (r != 0) ? 0 : -0x27e;
}
