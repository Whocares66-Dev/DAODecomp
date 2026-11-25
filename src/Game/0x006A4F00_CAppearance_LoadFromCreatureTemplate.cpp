#include <windows.h>
#include "CExoGFF.h"  // verified class header (tools/adopt.py)

static __forceinline void* ResRefAddress(const CResRef& name) { return (void*)&name; }

struct CResGFFList {
    char pad0[20];
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class __declspec(align(16)) CCItem {
public:
    CCItem(int id, int baseItem);
    ~CCItem();
    char pad0[0x464];
    unsigned short baseItem;
    unsigned short modelVariation;
    unsigned int tintOverride;
    unsigned int heraldry;
    char pad1[0x4fc - 0x470];
    SmartData::Attribute materialType;
    char padEnd[0x700 - 0x500];
    int LoadTemplate(const CResRef* resref, bool flag, void* tagInfo);
};

#include "CAppearance.h"


// FUNCTION: 0x006A4F00
bool __cdecl CAppearance::LoadFromCreatureTemplate(CAppearance* appearance, void* resref)
{

    CResGFFList list;
    unsigned int root;
    unsigned int elem;
    int success;
    unsigned char slot;
    unsigned int index;
    CExoGFF* gff = new CExoGFF(ResRefAddress(*(const std::wstring*)resref), 0x7eb);

    if (gff->unk5C == 0) {
        delete gff;
        return false;
    }

    gff->GetRootStruct(&root);
    ReadFromGff3(appearance, gff, &root, 0);
    CCItem item(-1, 0);

    if (gff->GetList(&list, &root, "Equip_ItemList") == 1) {
        index = 0;
        if (gff->GetListCount(&list) > 0) {
            do {
                gff->GetListElement(&elem, (unsigned int*)&list, index);
                success = 0;
                if (gff->ReadFieldINT(&elem, "SetNumber", &success, -1) != 1) {
                    slot = SlotOfInventorySlot((unsigned char)gff->GetStructType(&elem));
                    ResRef slotRes = gff->ReadFieldCResRef(&elem, "TemplateResRef", &success, CResRef(""));
                    if (success != 0) {
                        if (item.LoadTemplate((const CResRef*)&slotRes, false, 0) && slot != 0xff) {
                            appearance->SetSlotBaseItem(slot, item.baseItem);
                            appearance->SetSlotVariation(slot, item.modelVariation);
                            appearance->SetSlotMaterialType(slot, ((SmartData::Attribute*)&item.materialType)->Get());
                            appearance->SetSlotTintOverride(slot, item.tintOverride);
                            appearance->SetSlotHeraldry(slot, item.heraldry);
                        }
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(&list));
        }
        delete gff;
        return true;
    }
    delete gff;
    return false;
}



