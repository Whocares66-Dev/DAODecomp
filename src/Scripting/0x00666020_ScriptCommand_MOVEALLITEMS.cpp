#include <windows.h>
#include "ItemMove.h"  // verified class header (tools/adopt.py)

class ItemPossessor;



class ItemPossessor {
public:
    void* MoveAllItemsIn(void* out, unsigned int sourceId);
};

class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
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
    int moveBuf[24];
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    void* p = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor* q = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(b);
    if (p != 0 && q != 0) {
        ItemMove* m = (ItemMove*)moveBuf;
        q->MoveAllItemsIn(m, a);
        m->~ItemMove();
    }
    return 0;
}
