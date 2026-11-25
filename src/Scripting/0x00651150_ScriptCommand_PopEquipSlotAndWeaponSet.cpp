#include "CVirtualMachine.h"
#include <windows.h>

class ScriptCommand {
public:
    bool PopEquipSlotAndWeaponSet(int* a, int* b);
};

// FUNCTION: 0x00651150
bool ScriptCommand::PopEquipSlotAndWeaponSet(int* a, int* b)
{
    if (g_pVirtualMachine->StackPopInteger(a) == 0)
        return false;
    if (g_pVirtualMachine->StackPopInteger(b) != 0)
        return true;
    return false;
}
