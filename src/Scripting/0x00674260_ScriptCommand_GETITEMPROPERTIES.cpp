#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class ScriptArray {
public:
    int pad[2];
    ScriptArray(void* intVector);
    ~ScriptArray();
};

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
    std::vector<unsigned int> v(0);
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



