#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

// out of line in the exe (0x0049D170)
namespace std {
template<> void vector<int>::push_back(const int& value);
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;

// the item's effect list (+0x4 of the property block at the item's +0x158), through the linker-folded address getter
class Stub {
public:
    ECBase::ECDynArray<char*>* GetAddress_0x4();
};

class CCItem {
public:
    int pad[0x158 / 4];
    Stub* unk158;  // +0x158
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    static int __stdcall GETITEMVFXS(int, int);
};

// FUNCTION: 0x00673BE0
int __stdcall ScriptCommand::GETITEMVFXS(int, int)
{
    ECBase::ECDynArray<int> vfxIds;
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0 && item->unk158 != 0) {
        ECBase::ECDynArray<char*> effects(*item->unk158->GetAddress_0x4());
        for (unsigned int i = 0; i < effects.Count(); ++i) {
            char* e = effects[i];
            if (e != 0 && *(int*)(e + 0x24) == 4) {
                int value = *(int*)(e + 0x20);
                vfxIds.push_back(value);
            }
        }
    }
    ScriptArray* param = new ScriptArray(&vfxIds);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    delete param;
    return 0;
}
