#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

class CItem;

// the item's sub-item list (+0xC of the inventory at the item's +0x4BC), through the linker-folded address getter
class Stub {
public:
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETITEMSUBITEMS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00670BE0
int ScriptCommand::GETITEMSUBITEMS(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CItem* item = (CItem*)g_clientExoApp->GetItemById(id);
    if (item != 0) {
        ECBase::ECDynArray<unsigned int>* items = ((Stub*)((char*)item + 0x4bc))->GetAddress_0xC();
        ScriptArray* arr = new ScriptArray(items);
        if (g_pVirtualMachine->StackPushArray(arr) == 0)
            return -638;
    } else {
        ECBase::ECDynArray<unsigned int> list;
        ScriptArray* arr2 = new ScriptArray(&list);
        if (g_pVirtualMachine->StackPushArray(arr2) == 0)
            return -638;
    }
    return 0;
}
