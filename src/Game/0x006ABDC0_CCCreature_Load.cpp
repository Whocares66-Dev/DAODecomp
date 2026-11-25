#include <string>
#include "Gff4/BlockRef.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CCCreature.h"
#include <windows.h>
#include "ResRef.h"





#pragma pack(push, 1)
#pragma pack(pop)


extern unsigned int g_inventoryFlags;


// FUNCTION: 0x006ABDC0
int CCCreature::Load(CResGFF* templateReader, unsigned int* arg2, Gff4::BlockRef* saveStruct, int flag)
{
    bool savedAllowed = modelBuildAllowed;
    modelBuildAllowed = false;
    ResRef templateRes;
    int result = 0;
    loading = saveStruct->block != 0;
    int success;
    if (saveStruct->block != 0)
    {
        struct Guard {
            unsigned int saved;
            __forceinline Guard() : saved(g_inventoryFlags) { g_inventoryFlags |= 2; }
            __forceinline ~Guard() { g_inventoryFlags = saved; }
        } guard;
        void* defaultString = 0;
        ((CResRef*)&templateRes)->CopyLowered(CResRef(saveStruct->GetStringById(3, &defaultString)));
        result = 1;
        if (LoadTemplate(&templateRes, true, 0) == 0 || LoadFromStruct(saveStruct) == 0)
            result = 0;
    }
    else if (templateReader != 0)
    {
        ((CResRef*)&templateRes)->CopyLowered(templateReader->ReadFieldCResRef(arg2, "TemplateResRef", &success, CResRef("")));
        if (success == 1 && ((CResRef*)&templateRes)->IsNotEqualNoCase("") != 0)
        {
            result = LoadTemplate(&templateRes, false, 0);
            if (result != 0)
            {
                if (CResRef(*(CResRef*)((char*)templateReader + 0x68)).IsNotEqual(&templateRes) != 0)
                    result = ReadFields(templateReader, arg2, 2);
            }
        }
    }
    CResRef dialog = templateReader->ReadFieldCResRef(arg2, "DialogResRef", &success, CResRef(""));
    if (success != 0)
    {
        resRef.CopyLowered(dialog);
        dialogNotEmpty = dialog.IsNotEmpty() != 0;
    }
    modelBuildAllowed = savedAllowed;
    loading = 0;
    if (result != 0)
        OnCreated(flag);
    LoadEquipmentLayout();
    return result;
}
