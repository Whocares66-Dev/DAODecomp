#include <windows.h>
#define STDWSTRING_GS_BUFFER
// Complete the nonvirtual removal API omitted by the shared header.
#define MoveItemFindingPlace(...) MoveItemFindingPlace(__VA_ARGS__); static ItemMove RemoveItemFromItsLocation(CCItem*, int)
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#undef MoveItemFindingPlace

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEITEMFROMINVENTORY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066C400
int ScriptCommand::REMOVEITEMFROMINVENTORY(int, int argc)
{
    unsigned int objId;
    int count;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    count = -1;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return -639;
    }
    CCItem* item = g_clientExoApp->GetItemById(objId);
    if (item != 0) {
        if (((Stub*)((char*)item + 0x5d0))->GetByte_0xC() == 0) {
            ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, count);
            if (move.success && move.item != 0) {
                move.item->ForScript_DestroyObject(0);
            }
        }
    }
    return 0;
}
