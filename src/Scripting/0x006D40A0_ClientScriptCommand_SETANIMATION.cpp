#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D40A0
int ClientScriptCommand::SETANIMATION(int id, int nArgs)
{
    int objId = -1;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    unsigned short animArr[2];
    if (g_VirtualMachine->StackPopInteger((int *)animArr) == 0)
        return -0x27f;
    void* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        typedef void (__thiscall *AnimFn)(void*, int, float, float, int);
        void** vt = *(void***)obj;
        ((AnimFn)vt[0xb0 / 4])(obj, animArr[0], 1.0f, -2.0f, 1);
    }
    return 0;
}
