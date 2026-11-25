#include "CVirtualMachine.h"
#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}



class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMVALUE(int, int);
};

// FUNCTION: 0x0066BD00
int ScriptCommand::GETITEMVALUE(int, int)
{
    int id;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = ((SmartData::Attribute*)((char*)item + 0x5a8))->Get();
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
