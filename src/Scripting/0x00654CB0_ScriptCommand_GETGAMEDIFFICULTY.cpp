#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CClientOptions {
public:
    char pad0[0x68];
    SmartData::Attribute attr68;
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientOptions* g_ClientOptions;

class ScriptCommand {
public:
    int GETGAMEDIFFICULTY(int, int);
};

// FUNCTION: 0x00654CB0
int ScriptCommand::GETGAMEDIFFICULTY(int, int)
{
    int v = g_ClientOptions->attr68.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
