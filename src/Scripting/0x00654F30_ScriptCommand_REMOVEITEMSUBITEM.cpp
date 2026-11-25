#include "CVirtualMachine.h"
#include <windows.h>
#include "DetachRuneFromItemMessage.h"  // verified class header (tools/adopt.py)

class CCItem {
public:
    void HandleMessage_DetachRuneFromItemMessage(Messages::Message* msg);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEITEMSUBITEM(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00654F30
int ScriptCommand::REMOVEITEMSUBITEM(int, int)
{
    int itemId;
    int rune;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rune) == 0)
        return -639;
    CCItem* item = (CCItem*)((CClientExoApp*)g_clientExoApp)->GetItemById(itemId);
    if (item != 0) {
        DetachRuneFromItemMessage msg;
        msg.slotIndex = rune;
        item->HandleMessage_DetachRuneFromItemMessage(&msg);
    }
    return 0;
}
