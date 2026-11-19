#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

class Stub {
public:
    unsigned int GetDword_0x8();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCOMMANDQUEUESIZE(int, int);
};

// FUNCTION: 0x0066D1C0
int ScriptCommand::GETCOMMANDQUEUESIZE(int, int)
{
    unsigned int size = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        Stub* s = (Stub*)((char*)o + 0x2cc);
        size = s->GetDword_0x8();
    }
    return g_pVirtualMachine->StackPushInteger(size) != 0 ? 0 : -638;
}
