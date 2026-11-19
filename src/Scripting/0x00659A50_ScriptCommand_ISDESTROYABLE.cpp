#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

class GameObject {
public:
    char pad0[0x2bc];
    unsigned char unk2BC;
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISDESTROYABLE(int, int);
};

// FUNCTION: 0x00659A50
int ScriptCommand::ISDESTROYABLE(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    unsigned char flag = 0;
    GameObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        flag = o->unk2BC;
    return g_pVirtualMachine->StackPushInteger(flag) != 0 ? 0 : -638;
}
