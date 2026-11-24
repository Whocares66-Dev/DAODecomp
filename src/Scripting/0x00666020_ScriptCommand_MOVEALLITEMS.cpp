#include <windows.h>
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "ItemMove.h"

class CClientExoApp {
public:
    ItemPossessor* GetItemPossessorById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int MOVEALLITEMS(int, int);
};

// FUNCTION: 0x00666020
int ScriptCommand::MOVEALLITEMS(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    ItemPossessor* p = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor* q = g_clientExoApp->GetItemPossessorById(b);
    if (p != 0 && q != 0) {
        q->MoveAllItemsIn(a);
    }
    return 0;
}
