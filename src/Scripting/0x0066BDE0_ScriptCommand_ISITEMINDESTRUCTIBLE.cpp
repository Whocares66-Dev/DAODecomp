#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* obj);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISITEMINDESTRUCTIBLE(int, int);
};

// FUNCTION: 0x0066BDE0
int ScriptCommand::ISITEMINDESTRUCTIBLE(int, int)
{
    unsigned int obj;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(obj);
    if (item != 0) {
        result = ((Stub*)((char*)item + 0x640))->GetByte_0xC();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}
