#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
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
    int GETITEMHERALDRY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D770
int ScriptCommand::GETITEMHERALDRY(int, int)
{
    unsigned int id;
    int ok = g_pVirtualMachine->StackPopObject(&id);
    if (ok == 0)
        return -639;
    unsigned int value = 0;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = *(unsigned char*)((char*)item + 0x46c);
    ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : -638;
}
