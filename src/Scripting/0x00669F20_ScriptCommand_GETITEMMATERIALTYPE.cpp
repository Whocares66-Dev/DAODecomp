#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMMATERIALTYPE(int, int);
};

// FUNCTION: 0x00669F20
int ScriptCommand::GETITEMMATERIALTYPE(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = ((SmartData::Attribute*)((char*)item + 0x4fc))->Get();
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
