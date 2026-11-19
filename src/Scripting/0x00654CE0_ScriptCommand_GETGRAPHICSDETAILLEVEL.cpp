#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CClientOptions {
public:
    int pad0[0x4F0 / 4];
    SmartData::Attribute field_4F0;
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientOptions* g_ClientOptions;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETGRAPHICSDETAILLEVEL(int, int);
};

// FUNCTION: 0x00654CE0
int ScriptCommand::GETGRAPHICSDETAILLEVEL(int, int)
{
    int v = g_ClientOptions->field_4F0.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
