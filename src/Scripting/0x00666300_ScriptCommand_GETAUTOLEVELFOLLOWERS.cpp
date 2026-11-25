#include "CVirtualMachine.h"
#include <windows.h>

#include "Stub.h"

class CCParty {
public:
    char pad0[0x84];
    Stub autoLevel;
};

class CClientExoApp {
public:
    CCParty& GetParty();
};



extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETAUTOLEVELFOLLOWERS(int, int);
};

// FUNCTION: 0x00666300
int ScriptCommand::GETAUTOLEVELFOLLOWERS(int, int)
{
    unsigned char b = g_clientExoApp->GetParty().autoLevel.GetByte_0xC();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : -638;
}
