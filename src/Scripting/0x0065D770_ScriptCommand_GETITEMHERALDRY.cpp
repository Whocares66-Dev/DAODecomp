#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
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
    int id;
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
