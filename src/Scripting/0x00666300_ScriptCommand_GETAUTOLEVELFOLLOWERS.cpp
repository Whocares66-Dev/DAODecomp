#include <windows.h>

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CCParty {
public:
    char pad0[0x84];
    Stub autoLevel;
};

class CClientExoApp {
public:
    CCParty& GetParty();
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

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
