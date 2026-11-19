#include <windows.h>

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int pad0[0x214 / 4];
    bool conversationAmbient;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int DIALOGISAMBIENT(int, int);
};

// FUNCTION: 0x0065DC00
int ScriptCommand::DIALOGISAMBIENT(int, int)
{
    bool b = g_clientExoApp->conversationAmbient;
    int r = g_pVirtualMachine->StackPushInteger(b != false);
    return (r != 0) ? 0 : -638;
}
