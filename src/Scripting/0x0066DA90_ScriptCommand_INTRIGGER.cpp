#include <windows.h>

namespace Core {
class VectorHolder {
public:
    template<class T> bool VectorContains(T* value);
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* obj);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int INTRIGGER(int, int);
};

// FUNCTION: 0x0066DA90
int ScriptCommand::INTRIGGER(int, int)
{
    unsigned int id;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 0;
    char* creature = (char*)g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        Core::VectorHolder* v = (Core::VectorHolder*)(creature + 0xba8);
        if (v != 0)
            value = v->VectorContains(&id);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
