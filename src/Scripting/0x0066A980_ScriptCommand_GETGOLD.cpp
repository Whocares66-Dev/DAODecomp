#include <windows.h>

struct Inventory;
struct Money;

namespace SmartData {
class AttributeInventory {
public:
    Inventory& Get();
};
class AttributeMoney {
public:
    Money& Get();
};
class AttributeInt {
public:
    int Get();
};
}

struct Inventory {
    char pad0[0x28];
    SmartData::AttributeMoney money;
};

struct Money {
    char pad0[0x90];
    SmartData::AttributeInt total;
};

struct CCCreature {
    char pad0[0xbf0];
    SmartData::AttributeInventory inventory;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETGOLD(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066A980
int ScriptCommand::GETGOLD(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        value = c->inventory.Get().money.Get().total.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
