#include "ScriptArray.h"  // verified class header (tools/adopt.py)

namespace std {
template<> class vector<unsigned int> {
public:
    vector(unsigned int count);
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    int pad[4];
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushArray(ScriptArray* param);
};

class CCItem {
public:
    void CollectProperties(std::vector<unsigned int>* out, bool flag);
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
void operator_delete(void* p);

class ScriptCommand {
public:
    int GETITEMPROPERTIES(int, int);
};

// FUNCTION: 0x00674260
int ScriptCommand::GETITEMPROPERTIES(int, int)
{
    int flag = 0;
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    std::vector<unsigned int> v(0u);
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->CollectProperties(&v, flag != 0);
    ScriptArray* p = new ScriptArray(&v);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    if (p != 0) {
        p->~ScriptArray();
        operator_delete(p);
    }
    return 0;
}
