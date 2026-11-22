#include <windows.h>

class CResRef {
public:
    char pad0[0x41];
    CResRef() {}
    __forceinline CResRef(const char* s) { FromCString((char*)s); }
    CResRef(void* wstring);
    void* FromCString(char* name);
};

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

class CResGFF {
public:
    virtual ~CResGFF();
    char pad0[0x5C - 4];
    int field_0x5C;
    void GetRootStruct(unsigned int* structHandle);
    unsigned int GetStructType(unsigned int* structHandle);
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    CResRef ReadFieldCResRef(void* structRef, char* label, int* success, const CResRef& defaultValue);
};

class CExoGFF : public CResGFF {
public:
    char pad60[0x78];
    CExoGFF(const CResRef& name, unsigned short resType);
};

class CAppearance {
public:
    char pad0[0x12A];
    unsigned short slotBaseItem[7];
    unsigned char slotVariation[7];
    unsigned char slotHeraldry[7];
    char pad3[0x148 - 0x13F - 7];
    unsigned int slotMaterialType[7];

    void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    void SetSlotVariation(unsigned char slot, unsigned char variation);
    void SetSlotHeraldry(unsigned char slot, unsigned char value);
    void SetSlotMaterialType(unsigned char slot, int value);
    void SetSlotTintOverride(unsigned char slot, int value);
    static unsigned char SlotOfInventorySlot(unsigned int inventorySlot);
    static void* __cdecl ReadFromGff3(CAppearance* appearance, CResGFF* gff, unsigned int* root, void* x);
    static bool __cdecl LoadFromCreatureTemplate(CAppearance* appearance, void* resref);
};

// FUNCTION: 0x006A4F00
bool __cdecl CAppearance::LoadFromCreatureTemplate(CAppearance* appearance, void* resref)
{

    CResGFFList list;
    unsigned int root;
    unsigned int elem;
    int success;
    unsigned char slot;
    unsigned int index;
    CExoGFF* gff = new CExoGFF(resref, 0x7eb);

    if (gff->field_0x5C == 0) {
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
                gff->GetListElement(&elem, &list, index);
                success = 0;
                if (gff->ReadFieldINT(&elem, "SetNumber", &success, -1) != 1) {
                    slot = SlotOfInventorySlot((unsigned char)gff->GetStructType(&elem));
                    CResRef slotRes = gff->ReadFieldCResRef(&elem, "TemplateResRef", &success, CResRef(""));
                    if (success != 0) {
                        if (item.LoadTemplate(&slotRes, false, 0) && slot != 0xff) {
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



