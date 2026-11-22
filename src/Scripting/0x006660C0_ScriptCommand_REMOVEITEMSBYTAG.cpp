#include <windows.h>
// Isolate the opaque result declarations from the detailed cleanup API.
#define ItemMove OpaqueItemMove
#define ItemLocation PossessorItemLocation
#include "ItemPossessor.h"
#undef ItemLocation
#undef ItemMove

#define STDWSTRING_GS_BUFFER
#include "ItemMove.h"

__forceinline OpaqueItemMove::~OpaqueItemMove()
{
    reinterpret_cast<ItemMove*>(this)->~ItemMove();
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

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
    unsigned int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int count;
    std::wstring tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    count = -1;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return -639;
    }
    ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(objId);
    if (p != 0) {
        OpaqueItemMove move = p->TakeItemsByTag(&tag, count);
        reinterpret_cast<ItemMove*>(&move)->DestroyDisplacedItems();
    }
    return 0;
}


