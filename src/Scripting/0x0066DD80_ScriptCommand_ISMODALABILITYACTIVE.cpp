#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Core {
template<class T>
class VectorOwner {
public:
    bool VectorContains(T* value);
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(unsigned int* value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISMODALABILITYACTIVE(int, int);
};

// FUNCTION: 0x0066DD80
int ScriptCommand::ISMODALABILITYACTIVE(int, int)
{
    unsigned int flags = 0x80000000;
    int obj = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flags) == 0)
        return -639;
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        SmartData::Attribute* a = (SmartData::Attribute*)(creature + 0x7c4);
        char* p = (char*)a->Get();
        unsigned int f = flags;
        bool b = ((Core::VectorOwner<unsigned int>*)(p + 0xf8))->VectorContains(&f);
        value = (b == true);
    }
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return (pushed != 0) ? 0 : -638;
}
