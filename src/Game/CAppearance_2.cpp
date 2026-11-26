#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "CAppearance.h"
#include <windows.h>
#include "CExoGFF.h"  // verified class header (tools/adopt.py)

struct Key { ECBase::ECString s; __forceinline Key(const char* x):s(x) {} __forceinline operator const ECBase::ECString&() const { return s; } };

extern CRules* g_rules;

extern CRules* g_rules;



struct __declspec(align(16)) ScaleVec {
    float x, y, z;
};

__forceinline unsigned short AppearanceTypeOf(void* appearance)
{
    return ((CAppearance*)appearance)->appearanceType;
}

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

unsigned short CAppearance::GetSlotBaseItem(unsigned char slot) { if (slot < 7) return slotBaseItem[slot]; return 0xffff; }
unsigned char CAppearance::GetSlotVariation(unsigned char slot) { if (slot < 7) return slotVariation[slot]; return 0xff; }
float CAppearance::GetSlotGore(unsigned char slot) { if (slot < 7) return gore[slot]; return 0.0f; }
int CAppearance::GetSlotMaterialType(unsigned char slot) { if (slot < 7) return slotMaterialType[slot]; return 0xff; }
int CAppearance::GetSlotTintOverride(unsigned char slot) { if (slot < 7) return slotTintOverride[slot]; return 0; }
unsigned short CAppearance::GetHeadPartId(unsigned char part) { if (part < 6) return headPartId[part]; return 0xffff; }
unsigned char CAppearance::GetHeadPartVariation(unsigned char part) { if (part < 6) return headPartVariation[part]; return 0xff; }
float CAppearance::GetHeadPartGore(unsigned char part) { if (part < 6) return headPartGore[part]; return 0.0f; }

#pragma inline_depth(0)

namespace TintFile {
bool __stdcall LoadMaterialTypeTint(void* out, int row);
bool __stdcall LoadTintOverride(void* out, int row);
}

// From src/Game/0x0069F030_CAppearance_IsCombatHumanoid.cpp
// FUNCTION: 0x0069F030
bool __cdecl IsCombatHumanoid(int aprRow)
{
    bool found = false;
    ECBase::ECString rowText;
    if (g_rules != 0) {
        if (g_rules->GetString(2, aprRow, 0xde80b418, &rowText)) {
            bool hit;
            {
                hit = rowText.find(Key("combat_humanoid"), 0) != -1;
            }
            if (hit) {
                found = true;
            }
        }
    }
    return found;
}

// From src/Game/0x006A13C0_CAppearance_ApplyModelScale.cpp
// FUNCTION: 0x006A13C0
bool __cdecl ApplyModelScale(void* appearance, void* model)
{
    ScaleVec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;

    if (g_rules->GetFloat(2, AppearanceTypeOf(appearance), 0xa3977767, &v.x)) {
        if (g_rules->GetFloat(2, AppearanceTypeOf(appearance), 0xba8c4626, &v.y)) {
            if (g_rules->GetFloat(2, AppearanceTypeOf(appearance), 0x91a115e5, &v.z)) {
                typedef void (__thiscall *ScaleFn)(void*, float*);
                ScaleFn fn = (ScaleFn)(*(void***)model)[31];
                fn(model, &v.x);
                return true;
            }
        }
    }
    return false;
}

// From src/Game/0x006A4F00_CAppearance_LoadFromCreatureTemplate.cpp
// FUNCTION: 0x006A4F00
bool __cdecl CAppearance::LoadFromCreatureTemplate(CAppearance* appearance, void* resref)
{

    CResGFFList list;
    unsigned int root;
    unsigned int elem;
    int success;
    unsigned char slot;
    unsigned int index;
    CExoGFF* gff = new CExoGFF(ResRefAddress(*(const ECBase::ECString*)resref), 0x7eb);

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
                gff->GetListElement(&elem, &list, index);
                success = 0;
                if (gff->ReadFieldINT(&elem, "SetNumber", &success, -1) != 1) {
                    slot = SlotOfInventorySlot((unsigned char)gff->GetStructType(&elem));
                    ResRef slotRes = gff->ReadFieldCResRef(&elem, "TemplateResRef", &success, CResRef(""));
                    if (success != 0) {
                        if (item.LoadTemplate((CResRef*)&slotRes, false, 0) && slot != 0xff) {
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

// From src/Game/0x00747EF0_CAppearance_IsDifferentFrom.cpp
// FUNCTION: 0x00747EF0
int CAppearance::IsDifferentFrom(CAppearance* other)
{
    if (appearanceType != other->appearanceType ||
        originalAppearanceType != other->originalAppearanceType ||
        gender != other->gender ||
        bodyTintMask != other->bodyTintMask ||
        bodyTint != other->bodyTint ||
        skinTint != other->skinTint ||
        tattooTint != other->tattooTint ||
        hairColor != other->hairColor ||
        eyesColor != other->eyesColor)
        return 1;

    unsigned char slot = 0;
    do {
        if (GetSlotVariation(slot) != other->GetSlotVariation(slot)) return 1;
        if (GetSlotBaseItem(slot) != other->GetSlotBaseItem(slot)) return 1;
        if (GetSlotGore(slot) != other->GetSlotGore(slot)) return 1;
        if (GetSlotMaterialType(slot) != other->GetSlotMaterialType(slot)) return 1;
        if (GetSlotTintOverride(slot) != other->GetSlotTintOverride(slot)) return 1;
        slot++;
    } while (slot < 7);
    slot = 0;
    do {
        if (GetHeadPartVariation(slot) != other->GetHeadPartVariation(slot)) return 1;
        if (GetHeadPartId(slot) != other->GetHeadPartId(slot)) return 1;
        if (GetHeadPartGore(slot) != other->GetHeadPartGore(slot)) return 1;
        slot++;
    } while (slot < 6);
    return 0;
}

// From src/Game/0x00748120_CAppearance_EquipmentPartName.cpp
// FUNCTION: 0x00748120
void __stdcall CAppearance::EquipmentPartName(ECBase::ECString* out, unsigned char part)
{
    static unsigned char s_equipmentPartNames[7 * sizeof(ECBase::ECString)];
    if (part < 7) {
        ECBase::ECString& (ECBase::ECString::*assign)(const ECBase::ECString&) = &ECBase::ECString::operator=;
        (out->*assign)(reinterpret_cast<ECBase::ECString*>(s_equipmentPartNames)[part]);
        return;
    }
    reinterpret_cast<ECBase::ECString*>(out)->Assign("");
}

// From src/Game/0x00748160_CAppearance_HeadPartName.cpp
// FUNCTION: 0x00748160
bool CAppearance::HeadPartName(ECBase::ECString* out, unsigned char part)
{
    static unsigned char s_headPartNames[6 * sizeof(ECBase::ECString)];
    if (part < 6) {
        *out = reinterpret_cast<ECBase::ECString*>(s_headPartNames)[part];
        return true;
    }
    out->Assign("");
    return false;
}

// From src/Game/0x00749BE0_CAppearance_LoadSlotTints.cpp
// FUNCTION: 0x00749BE0
bool CAppearance::LoadSlotTints(void* record, unsigned int slot)
{
    bool bVar1;
    bool bVar2;
    int iVar3;

    iVar3 = GetSlotMaterialType((unsigned char)slot);
    bVar1 = TintFile::LoadMaterialTypeTint(record, iVar3);
    iVar3 = GetSlotTintOverride((unsigned char)slot);
    bVar2 = TintFile::LoadTintOverride(record, iVar3);
    if (bVar2 && bVar1) {
        return true;
    }
    return false;
}
