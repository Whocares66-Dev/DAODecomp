#include "CVirtualMachine.h"
#include <windows.h>

class CCItem;

class CCCreature {
public:
    char ForScript_CanUseItem(CCItem* item);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CANUSEITEM(int, int);
};

// FUNCTION: 0x00665710
int ScriptCommand::CANUSEITEM(int, int)
{
    int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(a);
    CCItem* item = g_clientExoApp->GetItemById(b);
    int value = 0;
    if (creature != 0 && item != 0)
        value = creature->ForScript_CanUseItem(item) != 0;
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return pushed != 0 ? 0 : -638;
}
