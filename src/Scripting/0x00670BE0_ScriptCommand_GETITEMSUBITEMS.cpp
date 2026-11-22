#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CItem.h"  // verified class header (tools/adopt.py)
#include "ScriptArray.h"  // verified class header (tools/adopt.py)

// Retain the temporary vector's original cleanup with the shared vector layout.
namespace std {
template<> class vector<void*> : public vector<int> {
public:
    vector(unsigned int count) : vector<int>(count) {}
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushArray(int* param);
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
        void* addr = ((Stub*)((char*)item + 0x4bc))->GetAddress_0xC();
        ScriptArray* arr = new ScriptArray((std::vector<int>*)addr);
        if (g_pVirtualMachine->StackPushArray((int*)arr) == 0)
            return -638;
    } else {
        std::vector<void*> list(0);
        ScriptArray* arr2 = new ScriptArray(&list);
        if (g_pVirtualMachine->StackPushArray((int*)arr2) == 0)
            return -638;
    }
    return 0;
}
