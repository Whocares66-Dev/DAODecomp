#include <windows.h>

class CCCreatureStats;

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreatureStats {
public:
    int ForScript_GetQuickslot(int key);
};

class CCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute quickslots;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETQUICKSLOT(int, int);
};

// FUNCTION: 0x0066B800
int ScriptCommand::GETQUICKSLOT(int, int)
{
    int obj = -1;
    int key = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&key) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (c != 0) {
        CCCreatureStats* sb = c->quickslots.Get();
        value = sb->ForScript_GetQuickslot(key);
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
