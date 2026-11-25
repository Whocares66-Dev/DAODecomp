#include "CVirtualMachine.h"
#include <windows.h>
#include "ItemPossessor.h"
#include "ItemMove.h"

class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEITEMSBYTAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006660C0
int ScriptCommand::REMOVEITEMSBYTAG(int, int argc)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int count;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    count = -1;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return -639;
    }
    ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(objId);
    if (p != 0) {
        ItemMove move = p->TakeItemsByTag(&tag, count);
        move.DestroyDisplacedItems();
    }
    return 0;
}


