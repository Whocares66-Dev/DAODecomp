#include "CVirtualMachine.h"
#include <windows.h>

class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();
    void Clear(int id, bool flag, int unk);
};

class ScriptCommand {
public:
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006510F0
int ScriptCommand::CLEARAMBIENTDIALOGS(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CAmbientDialogManager::Get()->Clear(obj, obj == -1, 1);
    if (g_pVirtualMachine->StackPushInteger(1) != 0)
        return 0;
    return -638;
}
