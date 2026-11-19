#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Stub {
public:
    unsigned char GetByte_0xC();
};

class ScriptCommand {
public:
    int ISITEMIRREMOVABLE(int, int);
};

// FUNCTION: 0x0066BD70
int ScriptCommand::ISITEMIRREMOVABLE(int, int)
{
    unsigned int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        Stub* s = (Stub*)((char*)item + 0x630);
        result = s->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}
