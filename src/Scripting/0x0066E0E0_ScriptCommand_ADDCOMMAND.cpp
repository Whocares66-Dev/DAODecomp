#include "CommandPool.h"  // verified class header (tools/adopt.py)
// CSCommandHandler.h carries layout-only helper declarations that overlap
// CommandPool.h. Keep those helpers distinct within this translation unit.
#define CommandPool CSCommandHandlerPoolLayout
#define vector CSCommandHandlerVector
#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)
#undef vector
#undef CommandPool


class CClientAIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CCObject {
public:
    int AddCommand(int a, int b, int c);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CClientAIMaster* aiMaster;
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ADDCOMMAND(int, int);
};

// FUNCTION: 0x0066E0E0
int ScriptCommand::ADDCOMMAND(int, int paramCount)
{
    int value = 0;
    int local_14 = 0;
    int local_10 = -1;
    CSCommandHandler* pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    unsigned int local_c;
    int local_8;
    int local_4;

    if (g_pVirtualMachine->StackPopObject(&local_c) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &local_14) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return -0x27f;
    if (paramCount > 4) {
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return -0x27f;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0) {
        if (pCVar1 != 0 && local_14 != 0) {
            reinterpret_cast<CommandPool*>(&pCVar1->pool)->Release(&local_14);
        }
    } else {
        *(int*)(local_14 + 0xc) = local_8;
        value = obj->AddCommand(local_14, local_4, local_10);
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : -0x27e;
}
