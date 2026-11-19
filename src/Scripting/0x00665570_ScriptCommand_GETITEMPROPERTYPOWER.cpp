#include <windows.h>

class CCItem {
public:
    void SumPropertyPower(int power, int* out, bool flag);
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMPROPERTYPOWER(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665570
int ScriptCommand::GETITEMPROPERTYPOWER(int, int)
{
    int local_10 = 0;
    int local_c = -1;
    unsigned int local_4;
    int local_8;
    CCItem* item;

    if (g_pVirtualMachine->StackPopObject(&local_4) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
        return -639;
    local_8 = 0;
    item = g_clientExoApp->GetItemById(local_4);
    if (item != 0)
        item->SumPropertyPower(local_c, &local_8, local_10 != 0);
    if (g_pVirtualMachine->StackPushInteger(local_8) != 0)
        return 0;
    return -638;
}
