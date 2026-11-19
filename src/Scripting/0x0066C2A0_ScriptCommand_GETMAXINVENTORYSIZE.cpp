#include <windows.h>

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int GetControlledCreatureId();
    void* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETMAXINVENTORYSIZE(int, int);
};

// FUNCTION: 0x0066C2A0
int ScriptCommand::GETMAXINVENTORYSIZE(int, int)
{
    int id = -1;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (id == -1)
        id = g_clientExoApp->GetControlledCreatureId();
    char* creature = (char*)g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        int* p = (int*)((Stub*)(creature + 0xbf0))->GetAddress_0xC();
        int* q = (int*)((Stub*)(char*)(*p + 8))->GetAddress_0xC();
        if (*q != 0)
            value = ((SmartData::Attribute*)(*q + 0x28))->Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
