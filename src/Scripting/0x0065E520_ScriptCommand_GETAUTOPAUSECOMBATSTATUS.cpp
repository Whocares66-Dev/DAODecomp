#include "CVirtualMachine.h"
#include <windows.h>

#include "Stub.h"

class CClientOptions {
public:
    int pad0[46];
    Stub unkB8;
};



extern CClientOptions* g_ClientOptions;

class ScriptCommand {
public:
    int GETAUTOPAUSECOMBATSTATUS(int, int);
};

// FUNCTION: 0x0065E520
int ScriptCommand::GETAUTOPAUSECOMBATSTATUS(int, int)
{
    unsigned char v = g_ClientOptions->unkB8.GetByte_0xC();
    int r = g_pVirtualMachine->StackPushInteger((int)v);
    return (r != 0) ? 0 : -638;
}
