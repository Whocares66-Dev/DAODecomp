#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class Orders {
public:
    void UseObject(int a, int b, void* obj);
};

class GameModeController {
public:
    char pad0[0xac];
    Orders* orders;
};

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
    char pad0[0x114];
    GameModeController* gameModeController;
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D41A0
int ClientScriptCommand::PERFORMUSEOBJECT(int id, int nArgs)
{
    int a;
    int b;
    if (g_VirtualMachine->StackPopObject(&a) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&b) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        void* obj = g_clientExoApp->GetObjectById((unsigned int)b);
        if (obj != 0) {
            Orders* o = g_clientExoApp->gameModeController->orders;
            typedef void* (__thiscall *Fn)(void*, int);
            void* vt = *(void**)obj;
            void* r = ((Fn)((void**)vt)[64])(obj, 0);
            o->UseObject(a, b, r);
        }
    }
    return 0;
}
