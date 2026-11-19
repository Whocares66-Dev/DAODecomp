#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CClientOptions {
public:
    int pad0[0x2A];
    SmartData::Attribute attr;
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientOptions* g_ClientOptions;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETGAMEPLOTASSIST(int, int);
};

// FUNCTION: 0x00666B10
int ScriptCommand::GETGAMEPLOTASSIST(int, int)
{
    int v = g_ClientOptions->attr.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
