#include "ScriptCommand.h"
void __cdecl _invalid_parameter_noinfo();
#include <windows.h>

#include "CVirtualMachine.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "CClientExoApp.h"

extern CVirtualMachine* g_pVirtualMachine;

#include "Stub.h"




class CCItem {
public:
    int pad0[0x4bc / 4];
    Stub runeSlots;
    void SetMaterialType(int type);
};


extern CClientExoApp* g_clientExoApp;



__forceinline bool ContainsRune(ECBase::ECDynArray<unsigned int>* a, unsigned int count, unsigned int i)
{
    for (; i < count; ++i) {
        if ((*a)[i] != 0xffffffff) return true;
    }
    return false;
}

// FUNCTION: 0x00669F90
int ScriptCommand::SETITEMMATERIALTYPE(int, int)
{
    unsigned int i = 0;
    int obj = -1;
    int mat = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mat) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    ECBase::ECDynArray<unsigned int>* a = (ECBase::ECDynArray<unsigned int>*)item->runeSlots.GetAddress_0xC();
    if (ContainsRune(a, a->size(), i)) return 0;
    item->SetMaterialType(mat);
    return 0;
}

