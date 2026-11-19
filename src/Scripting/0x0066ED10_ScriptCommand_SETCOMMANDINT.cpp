#include <windows.h>

class CDataArrays {
public:
    void SetInteger(int index, int value);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* value);
};

class CommandPool {
public:
    void ReleaseCommand(void* command);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETCOMMANDINT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066ED10
int ScriptCommand::SETCOMMANDINT(int, int)
{
    int local_c = 0;
    int local_4 = 0;
    int local_8 = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &local_c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -639;
    if (local_c != 0)
        (*(CDataArrays**)(local_c + 4))->SetInteger(local_4, local_8);
    ((CommandPool*)this)->ReleaseCommand(&local_c);
    return 0;
}
