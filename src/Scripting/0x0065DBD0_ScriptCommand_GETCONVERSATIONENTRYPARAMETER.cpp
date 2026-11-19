#include <windows.h>

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int pad0[0x210 / 4];
    int conversationParameter;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCONVERSATIONENTRYPARAMETER(int, int);
};

// FUNCTION: 0x0065DBD0
int ScriptCommand::GETCONVERSATIONENTRYPARAMETER(int, int)
{
    int v = g_clientExoApp->conversationParameter;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
