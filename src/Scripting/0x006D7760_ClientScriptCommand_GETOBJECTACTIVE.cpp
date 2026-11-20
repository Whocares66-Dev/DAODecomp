#include <windows.h>

class CCCreature;

class ClientSub {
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
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void vslot54();
    virtual void vslot58();
    virtual void vslot5C();
    virtual void vslot60();
    virtual void vslot64();
    virtual void vslot68();
    virtual bool vslot6C();
};

class ClientObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual CCCreature* GetCreature();
    int pad4[0x6c / 4];
    ClientSub sub70;
    int pad74[(0x42c - 0x74) / 4];
    char flag42c;
};

class CCCreature {
public:
    int GetWeaponStyle();
    int pad0[0x7f0 / 4];
    int stealthMode;
};

class CClientExoApp {
public:
    ClientObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETOBJECTACTIVE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7760
int ClientScriptCommand::GETOBJECTACTIVE(int commandId, int argumentCount)
{
    int skip;
    unsigned int objectId;
    int value;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    skip = -1;
    if (argumentCount > 1) {
        if (g_VirtualMachine->StackPopInteger(&skip) == 0)
            return -0x27f;
    }
    value = 0;
    ClientObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        bool handled = true;
        switch (commandId) {
        case 0x5e:
            value = obj->sub70.vslot6C() != 0;
            break;
        case 0xa4:
            value = obj->flag42c != 0;
            break;
        default:
            handled = false;
            break;
        }
        if (!handled) {
            CCCreature* c = obj->GetCreature();
            if (c != 0) {
                if (commandId != 0x76) {
                    if (commandId == 0x7f)
                        value = c->stealthMode;
                } else
                    value = c->GetWeaponStyle();
            }
        }
    }
    if (g_VirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -0x27e;
}
