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

class CCreature {
public:
    char pad0[0xbe0];
    SmartData::Attribute equipAttr;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETACTIVEWEAPONSET(int, int);
};

// FUNCTION: 0x0065CD20
int ScriptCommand::GETACTIVEWEAPONSET(int, int)
{
    int value = 0;
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        if (c->equipAttr.Get() != 0) {
            Equipment* e = c->equipAttr.Get();
            value = e->GetActiveWeaponSet();
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
