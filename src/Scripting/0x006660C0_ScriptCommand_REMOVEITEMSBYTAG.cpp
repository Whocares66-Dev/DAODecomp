#include <windows.h>

#define STDWSTRING_GS_BUFFER
#include "ItemMove.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ItemPossessor {
public:
    virtual void vf0();
    virtual void vf4();
    virtual ItemMove RemoveByTag(std::wstring* tag, int count);
};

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
        ItemMove move = p->RemoveByTag(&tag, count);
        move.DestroyDisplacedItems();
    }
    return 0;
}


