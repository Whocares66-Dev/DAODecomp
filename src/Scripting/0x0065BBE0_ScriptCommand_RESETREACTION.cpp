#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned* object);
};

class CGameObject {
public:
    int pad0[0x3b8 / 4];
    int unk3B8;
    int unk3BC;
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RESETREACTION(int, int);
};

// FUNCTION: 0x0065BBE0
int ScriptCommand::RESETREACTION(int, int)
{
    unsigned object;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetObjectById(object);
    if (obj != 0) {
        obj->unk3B8 = 0;
        obj->unk3BC = 0;
    }
    return 0;
}
