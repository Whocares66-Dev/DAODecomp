#include <windows.h>

class Equipment {
public:
    int GetActiveWeaponSet();
};

namespace SmartData {
class Attribute {
public:
    Equipment* Get();
};
}

class CCParty;

class CCreature {
public:
    char pad0[0xbe0];
    SmartData::Attribute equipAttr;
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    char pad0[0x114];
    void* gameModeController;
    CCParty* GetParty();
    int GetControlledCreatureId();
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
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
    int GETACTIVEWEAPONSET(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5D40
int ClientScriptCommand::GETACTIVEWEAPONSET(int commandId, int argumentCount)
{
    int weaponSet = 0;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCreature* c = g_clientExoApp->GetCreatureById(id);
        if (c != 0) {
            Equipment* e = c->equipAttr.Get();
            weaponSet = e->GetActiveWeaponSet();
        }
    }
    int r = g_VirtualMachine->StackPushInteger(weaponSet);
    return r != 0 ? 0 : -0x27e;
}
