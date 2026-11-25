#include "CVirtualMachine.h"
#include <windows.h>

#include "Stub.h"

class CClientOptions {
public:
    int pad0[62];
    Stub field_0xF8;
};



extern CClientOptions* g_ClientOptions;

class ScriptCommand {
public:
    int GETSHOWSPECIALMOVEFLOATIES(int, int);
};

// FUNCTION: 0x00666340
int ScriptCommand::GETSHOWSPECIALMOVEFLOATIES(int, int)
{
    unsigned char b = g_ClientOptions->field_0xF8.GetByte_0xC();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : -638;
}
