#include <windows.h>
#include "ItemMove.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
    void* GetItemById(unsigned int id);
};



class ItemPossessor {
public:
    ItemMove MoveItemIn(void* item);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;

class InventoryFlagsScope {
public:
    unsigned int saved;
    InventoryFlagsScope() {
        saved = g_inventoryFlags;
        g_inventoryFlags |= 0x10;
    }
    ~InventoryFlagsScope() {
        g_inventoryFlags = saved;
    }
};

class ScriptCommand {
public:
    int MOVEITEM(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665EF0
int ScriptCommand::MOVEITEM(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    int c = 0;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return -639;
    void* p1 = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor* p2 = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(b);
    void* item = g_clientExoApp->GetItemById(c);
    if (item != 0 && p1 != 0 && p2 != 0) {
        InventoryFlagsScope s;
        p2->MoveItemIn(item);
    }
    return 0;
}
