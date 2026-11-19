#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

class CCItem {
public:
    void SetIndestructible(bool value);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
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
    unsigned int obj;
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
