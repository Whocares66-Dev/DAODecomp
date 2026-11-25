#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCItem {
public:
    char pad0[0x5f0];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stackSize;
    bool IsStackable();
    int GetMaxStackSize();
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066A810
int ScriptCommand::GetItemStackSizes(int command, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        if (item->IsStackable()) {
            if (command == 299)
                value = item->GetMaxStackSize();
            else
                value = item->stackSize.Get();
        } else {
            value = 1;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
