#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    unsigned char* GetPlaceableById(int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLESTATE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065F590
int ScriptCommand::GETPLACEABLESTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    unsigned char* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        state = *(unsigned short*)(p + 0x658);
    if (g_pVirtualMachine->StackPushInteger(state) != 0)
        return 0;
    return -638;
}
