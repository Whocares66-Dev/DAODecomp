#include <windows.h>
#include "AttachRuneToItemMessage.h"  // verified class header (tools/adopt.py)

class CCItem {
public:
    void HandleMessage_AttachRuneToItemMessage(Messages::Message* msg);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ADDITEMSUBITEM(int, int);
};

// FUNCTION: 0x00654E40
int ScriptCommand::ADDITEMSUBITEM(int, int)
{
    int obj;
    int obj2;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&obj2) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(obj);
    if (item != 0) {
        AttachRuneToItemMessage msg;
        msg.slotIndex = val;
        msg.runeItemId = obj2;
        item->HandleMessage_AttachRuneToItemMessage(&msg);
    }
    return 0;
}
