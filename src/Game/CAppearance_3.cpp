#include "CAppearance.h"
#include "CRules.h"
#include "ECBase/ECString.h"

extern CRules* g_rules;

unsigned short CAppearance::GetSlotBaseItem(unsigned char slot)
{
    if (slot < 7) {
        return slotBaseItem[slot];
    }
    return 0xffff;
}

unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7) {
        return slotVariation[slot];
    }
    return 0xff;
}

#pragma inline_depth(0)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class CResGFF {
public:
    int GetStruct(int* outStruct, unsigned int* structHandle, char* label);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    std::wstring ReadFieldCExoString(void* structRef, char* label, int* success, void* defaultValue);
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    unsigned int GetStructType(unsigned int* structHandle);
};



__forceinline int ReadAppearanceInt(CResGFF* gff, unsigned int* handle, char* name, int* success, unsigned int value) {
 return gff->ReadFieldINT(handle,name,success,value);
}
template<class T> __forceinline T Snapshot(const T& field) {
    T value = field;
    _ReadWriteBarrier();
    return value;
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    char pad0[0x20];
    int dword20;
    __declspec(noinline) void SetDword_0x20(int value);
    static void __stdcall SetDword_0x10(int value);
};

__declspec(noinline) void Stub::SetDword_0x20(int value)
{
    dword20 = value;
}

struct ItemData {
    char pad0[0x464];
    unsigned short baseItem;      // +0x464
    unsigned char variation;      // +0x466
    unsigned char pad1;
    int tintOverride;             // +0x468
    unsigned char heraldry;       // +0x46C
    char pad2[0x4b4 - 0x46d];
    int f4b4;                     // +0x4B4
    int f4b8;                     // +0x4B8
    char pad3[0x4fc - 0x4bc];
    SmartData::Attribute attr;    // +0x4FC
};



void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7) {
        slotBaseItem[slot] = baseItem;
    }
}

void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7) {
        slotVariation[slot] = variation;
    }
}

void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value)
{
    if (slot < 7) {
        slotHeraldry[slot] = value;
    }
}

void CAppearance::SetSlotMaterialType(unsigned char slot, int value)
{
    if (slot < 7) {
        slotMaterialType[slot] = value;
    }
}

// From src/Game/0x00748550_CAppearance_EquipmentVariationTable.cpp
// FUNCTION: 0x00748550
C2DASource* CAppearance::EquipmentVariationTable(unsigned int slot)
{
    C2DASource* result = 0;
    unsigned short baseItem = GetSlotBaseItem((unsigned char)slot);
    unsigned char variation = GetSlotVariation((unsigned char)slot);
    if (variation != 0xff && baseItem != 0xffff) {
        int table;
        if (g_rules->GetInt(6, baseItem, 0x43b54707, &table) == true) {
            GdaStore* store = g_rules->gdaStore;
            result = store->FindTable(table);
        }
    } else {
        GdaStore* store = g_rules->gdaStore;
        result = store->FindTable(0x50);
    }
    return result;
}

// From src/Game/0x00748AE0_CAppearance_ReadFromGff3.cpp
// FUNCTION: 0x00748AE0
void* __cdecl CAppearance::ReadFromGff3(CAppearance* self, CResGFF* a, unsigned int* b, void* c)
{
    void* success;
    unsigned int handle;
    unsigned int tmp;
    unsigned int elem;
    a->GetStruct((int*)&handle, b, "Appearance Data");
    ((unsigned char*)&tmp)[0] = self->gender;
    self->SetGender(a->ReadFieldBYTE(&handle, "Gender", (int*)&success, tmp));
    unsigned short at = self->appearanceType;
    int t = ReadAppearanceInt(a, &handle, "Appearance_Type", (int*)&success, (unsigned int)at);
    self->SizeFromAprBase((unsigned short)t);
    self->SetOriginalType(Snapshot(self->appearanceType));
    int v = ReadAppearanceInt(a, &handle, "BodyTintMask", (int*)&success, self->bodyTintMask);
    self->SetBodyTintMask(v);
    v = ReadAppearanceInt(a, &handle, "BodyTint", (int*)&success, self->bodyTint);
    self->SetBodyTint(v);
    self->originalBodyTint = Snapshot(self->bodyTint);
    _ReadWriteBarrier();
    self->originalBodyTintMask = Snapshot(self->bodyTintMask);
    v = ReadAppearanceInt(a, &handle, "SkinTint", (int*)&success, self->skinTint);
    self->SetSkinTint(v);
    v = ReadAppearanceInt(a, &handle, "TattooTint", (int*)&success, self->tattooTint);
    self->SetTattooTint(v);
    unsigned int eyes = ReadAppearanceInt(a, &handle, "EyesColor", (int*)&success, self->eyesColor);
    self->SetEyesColor(eyes);
    int hair = ReadAppearanceInt(a, &handle, "HairColor", (int*)&success, self->hairColor);
    self->SetHairColor(hair);
    ((unsigned char*)&tmp)[0] = self->tattoo;
    self->SetTattoo(a->ReadFieldBYTE(&handle, "Tattoo", (int*)&success, tmp));
    {
        self->SetMorphName((const ECBase::ECString*)&a->ReadFieldCExoString(&handle, "HeadMorph", (int*)&success, &self->headMorphName));
    }
    char list[20];
    a->GetList(list, &handle, "PartList");
    if (a->GetListCount(list) < 6)
        tmp = a->GetListCount(list);
    else
        tmp = 6;
    unsigned int n = tmp;
    unsigned char index = 0;
    if (index < n) {
        do {
            if (a->GetListElement(&elem, list, index) == 1) {
                unsigned int part = a->GetStructType(&elem);
                self->SetHeadPartVariation((unsigned char)part, a->ReadFieldBYTE(&elem, "PartVariation", (int*)&success, self->GetHeadPartVariation((unsigned char)part)));
            }
            index = index + 1;
        } while (index < n);
    }
    return success;
}

// From src/Game/0x00748DA0_CAppearance_SetSlotFromItem.cpp
// FUNCTION: 0x00748DA0
void CAppearance::SetSlotFromItem(unsigned int inv_slot, const void* item_)
{
    ItemData* item = (ItemData*)item_;
    unsigned char variation = item->variation;
    unsigned char value = item->heraldry;
    int value_01 = item->attr.Get();
    int value_00 = item->tintOverride;
    unsigned char slot = SlotOfInventorySlot(inv_slot);
    if (slot != 0xff) {
        SetSlotBaseItem(slot, item->baseItem);
        SetSlotVariation(slot, variation);
        SetSlotHeraldry(slot, value);
        SetSlotMaterialType(slot, value_01);
        SetSlotTintOverride(slot, value_00);
    }
    int v = item->f4b4;
    if (v != 0) {
        ((Stub*)this)->SetDword_0x20(item->f4b8);
        Stub::SetDword_0x10(v);
    }
}
