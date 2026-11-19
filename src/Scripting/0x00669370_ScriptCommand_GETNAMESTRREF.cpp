#include <windows.h>

class Stub {
public:
    void* GetAddress_0xC();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETNAMESTRREF(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00669370
int ScriptCommand::GETNAMESTRREF(int, int)
{
    int value = 0;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        Stub* s = reinterpret_cast<Stub*>(o + 0xd4);
        int* p = (int*)s->GetAddress_0xC();
        value = p[1];
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
