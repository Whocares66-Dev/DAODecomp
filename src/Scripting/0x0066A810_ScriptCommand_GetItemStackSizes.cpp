#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCItem {
public:
    char pad0[0x5f0];
    SmartData::Attribute stackSize;
    bool IsStackable();
    int GetMaxStackSize();
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GetItemStackSizes(int, int);
};

// FUNCTION: 0x0066A810
int ScriptCommand::GetItemStackSizes(int command, int)
{
    int value = 0;
    unsigned int id;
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
