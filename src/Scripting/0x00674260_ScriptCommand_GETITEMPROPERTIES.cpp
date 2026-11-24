#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushArray(const ScriptArray* array);
};

class CCItem {
public:
    void CollectProperties(ECBase::ECDynArray<int>* out, bool flag);
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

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
    ECBase::ECDynArray<int> v;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->CollectProperties(&v, flag != 0);
    ScriptArray* p = new ScriptArray(&v);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}
