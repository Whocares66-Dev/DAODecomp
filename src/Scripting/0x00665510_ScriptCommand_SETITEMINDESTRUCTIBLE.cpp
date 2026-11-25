#include "CVirtualMachine.h"
#include <windows.h>



class CCItem {
public:
    void SetIndestructible(bool value);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETITEMINDESTRUCTIBLE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665510
int ScriptCommand::SETITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    int flag;
    // flag is an int slot read back as bool at the call
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(obj);
    if (item != 0)
        item->SetIndestructible(flag);
    return 0;
}
