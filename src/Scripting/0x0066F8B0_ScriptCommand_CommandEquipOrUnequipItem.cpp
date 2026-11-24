#include <windows.h>
#undef small
// Keep the standalone header's auxiliary data-array declaration separate.
#include "Command.h"
// CommandPool carries its own minimal Command and vector declarations.
// This caller uses the instance overload omitted by the standalone header.
#include "CommandPool.h"

class CAIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CAIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;


class ScriptCommand {
public:
    bool PopEquipSlotAndWeaponSet(int* a, int* b);
    int CommandEquipOrUnequipItem(int argc, int unused);
};

// FUNCTION: 0x0066F8B0
int ScriptCommand::CommandEquipOrUnequipItem(int argc, int unused)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CAIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* pool = master->commandHandler;
    CDataArrays* data = 0;
    Command* made = 0;
    Command* cmd = 0;
    if (pool) {
        Command* active = reinterpret_cast<Command*>(pool->New());
        cmd = active;
        data = new CDataArrays();
        data->SetObject(0, obj);
        if (argc == 0x232) {
            argc = 0;
            int slot = -1;
            if (!this->PopEquipSlotAndWeaponSet(&argc, &slot))
                return -639;
            data->SetInteger(0, argc);
            data->SetInteger(1, slot);
            active->SetType(0x1d);
        } else {
            active->SetType(0x1e);
        }
        active->data = data;
        made = active;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)made) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(reinterpret_cast<unsigned int*>(&cmd));
    return 0;
}
