#include <string>
#include "CResRef.h"
#include "Gff4/BlockRef.h"
#include "CResGFF.h"
#include "CCPlaceable.h"
#include <windows.h>
#include "ResRef.h"  // verified class header (tools/adopt.py)



#pragma pack(push, 1)
#pragma pack(pop)

extern unsigned int g_inventoryFlags;
class InventoryFlagsGuard {
public:
    unsigned int saved;
    __forceinline InventoryFlagsGuard() : saved(g_inventoryFlags) { g_inventoryFlags |= 2; }
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};


// FUNCTION: 0x0074EFE0
unsigned int CCPlaceable::LoadFromAreaInstance(CResGFF* gff, unsigned int* structHandle, Gff4::BlockRef* blockRef, unsigned int param4, int param5)
{
    int success;
    ResRef templateRef;
    unsigned int result = 0;
    if (gff) {
        reinterpret_cast<CResRef&>(templateRef).CopyLowered(gff->ReadFieldCResRef(structHandle, "TemplateResRef", &success, CResRef("")));
        if (success)
            result = LoadTemplate(&templateRef, false, (void*)param5);
        if (CResRef(gff->ref68).IsNotEqual(reinterpret_cast<const CResRef&>(templateRef)))
            result |= ReadFields(gff, structHandle, 2);
        else
            result |= 1;
    } else {
        if (!blockRef->block) goto done;
        InventoryFlagsGuard guard;
        unsigned int defaultValue = 0;
        reinterpret_cast<CResRef&>(templateRef).CopyLowered(CResRef(blockRef->GetStringById(3, &defaultValue)));
        result = LoadTemplate(&templateRef, true, (void*)param5);
        result |= LoadFromStruct(blockRef);
    }
done:
    if (result) FinishLoad(param4);
    return result;
}
