#include <windows.h>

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
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065E2C0
int ScriptCommand::GETBASEITEMTYPE(int, int)
{
    int id = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        result = *(unsigned short*)((char*)item + 0x464);
    int ok = g_pVirtualMachine->StackPushInteger(result);
    return ok ? 0 : -638;
}
