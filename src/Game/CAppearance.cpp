#include "C2DASource.h"

#include "CAppearance.h"
#include "ECBase/ECString.h"
#include <math.h>
#include "CRules.h"
#include <windows.h>
#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "AnimModelLods.h"
#include "AnimBase.h"
#include "Multithreading/SynchSafePointer.h"
#include "Stub.h"
#include "CClientOptions.h"

class C2DASource;

extern CRules* g_rules;

struct NumberedNameOperand {
    ECBase::ECString FUN_004C3510(long value) const;
};

Graphics::IRenderableNode* FindEquipmentPartNode(CAppearance* app, AnimBase* model, unsigned char part);

static __forceinline void SetNodeHidden(Graphics::IRenderableNode* node, bool hidden)
{
    unsigned int oldFlags = node->flags;
    if (hidden)
        node->flags |= 0x400;
    else
        node->flags &= ~0x400;
    if (node->flags != oldFlags)
        node->SyncUmbraProperties(oldFlags);
}

class TintFile
{
public:
    bool LoadFromGdaRow(void* out, unsigned int row, int tableId);
};

extern CClientOptions* g_ClientOptions;

class ScriptBackend {
public:
    int pad0[0x180 / 4];
    float creatureGoreLevel;
    float ForScript_GetCreatureGoreLevel();
};

// From src/Game/0x006A6B90_CAppearance_UpdateHeadPartVisibility.cpp
// FUNCTION: 0x006A6B90
void CAppearance::UpdateHeadPartVisibility(void* appearance, void* model)
{
    if (appearance != 0 && model != 0) {
        Graphics::IBaseObject* holderModel = ((AnimBase*)model)->modelLods->currentModel;
        if (holderModel != 0) {
            unsigned char decap = ((CAppearance*)appearance)->decapitated;
            unsigned char part = 0;
            for (; part < 6; ++part) {
                ECBase::ECString name;
                ((CAppearance*)appearance)->HeadPartName(&name, part);
                if (name.size() == 0)
                    continue;
                {
                    int i;
                    for (i = 1; i < 10; ++i) {
                        ECBase::ECString key
                            = reinterpret_cast<const NumberedNameOperand&>(name.Left(name.size() - 1)).FUN_004C3510(i);
                        Graphics::IRenderableNode* node = holderModel->FindRenderableNodeByName(&key);
                        if (node == 0) {
                            break;
                        }
                        if (decap == 1) {
                            if (part == 4)
                                SetNodeHidden(node, false);
                            else
                                SetNodeHidden(node, true);
                        } else {
                            if (part == 4)
                                SetNodeHidden(node, true);
                            else
                                SetNodeHidden(node, false);
                        }
                    }
                }
            }

            Graphics::IRenderableNode* n = FindEquipmentPartNode((CAppearance*)appearance, (AnimBase*)model, 5);
            if (n != 0) {
                if (decap == 1)
                    SetNodeHidden(n, true);
                else
                    SetNodeHidden(n, false);
            }
        }
    }
}

// FUNCTION: 0x00747B40
void CAppearance::SetOriginalType(unsigned short type)
{
    originalAppearanceType = type;
}

// From src/Game/0x00747B50_CAppearance_SetGender.cpp
// FUNCTION: 0x00747B50
void CAppearance::SetGender(unsigned char g)
{
    if ((unsigned char)(g - 1) <= 2) {
        gender = g;
        return;
    }
    gender = 1;
}

// From src/Game/0x00747BA0_CAppearance_SetMorphName.cpp
// FUNCTION: 0x00747BA0
void CAppearance::SetMorphName(const ECBase::ECString* name)
{
    int pos = name->find(L'.', 0);
    headMorphName = pos <= 0 ? *name : const_cast<ECBase::ECString*>(name)->Left(pos);
}

// From src/Game/0x00747C40_CAppearance_SetGore.cpp
// FUNCTION: 0x00747C40
void CAppearance::SetGore(float value)
{
    value = (0.0 > (value < 1.0 ? value : 1.0f)) ? 0.0f : (value < 1.0 ? value : 1.0f);
    gore[0] = value;
    gore[1] = value;
    gore[2] = value;
    gore[3] = value;
    gore[4] = value;
    gore[5] = value;
    gore[6] = value;
    headPartGore[0] = value;
    headPartGore[1] = value;
    headPartGore[2] = value;
    headPartGore[3] = value;
    headPartGore[4] = value;
    headPartGore[5] = value;
}

// From src/Game/0x00747CF0_CAppearance_GetSlotBaseItem.cpp
// FUNCTION: 0x00747CF0
unsigned short CAppearance::GetSlotBaseItem(unsigned char slot)
{
    if (slot < 7) {
        return slotBaseItem[slot];
    }
    return 0xffff;
}

// From src/Game/0x00747D10_CAppearance_SetSlotBaseItem.cpp
// FUNCTION: 0x00747D10
void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7) {
        slotBaseItem[slot] = baseItem;
    }
}

// From src/Game/0x00747D30_CAppearance_GetSlotVariation.cpp
// FUNCTION: 0x00747D30
unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7) {
        return slotVariation[slot];
    }
    return 0xff;
}

// From src/Game/0x00747D50_CAppearance_SetSlotVariation.cpp
// FUNCTION: 0x00747D50
void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7) {
        slotVariation[slot] = variation;
    }
}

// From src/Game/0x00747D70_CAppearance_GetSlotHeraldry.cpp
// FUNCTION: 0x00747D70
unsigned char CAppearance::GetSlotHeraldry(unsigned char slot)
{
    if (slot < 7) {
        return slotHeraldry[slot];
    }
    return 0xff;
}

// From src/Game/0x00747D90_CAppearance_SetSlotHeraldry.cpp
// FUNCTION: 0x00747D90
void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value)
{
    if (slot < 7) {
        slotHeraldry[slot] = value;
    }
}

// From src/Game/0x00747DB0_CAppearance_GetSlotMaterialType.cpp
// FUNCTION: 0x00747DB0
int CAppearance::GetSlotMaterialType(unsigned char slot)
{
    if (slot < 7) {
        return slotMaterialType[slot];
    }
    return 0xff;
}

// From src/Game/0x00747DD0_CAppearance_SetSlotMaterialType.cpp
// FUNCTION: 0x00747DD0
void CAppearance::SetSlotMaterialType(unsigned char slot, int value)
{
    if (slot < 7) {
        slotMaterialType[slot] = value;
    }
}

// From src/Game/0x00747DF0_CAppearance_GetSlotTintOverride.cpp
// FUNCTION: 0x00747DF0
int CAppearance::GetSlotTintOverride(unsigned char slot)
{
    if (slot < 7) {
        return slotTintOverride[slot];
    }
    return 0;
}

// From src/Game/0x00747E10_CAppearance_SetSlotTintOverride.cpp
// FUNCTION: 0x00747E10
void CAppearance::SetSlotTintOverride(unsigned char slot, int value)
{
    if (slot < 7) {
        slotTintOverride[slot] = value;
    }
}

// From src/Game/0x00747E30_CAppearance_GetSlotGore.cpp
// FUNCTION: 0x00747E30
float CAppearance::GetSlotGore(unsigned char slot)
{
    if (slot < 7) {
        return gore[slot];
    }
    return 0.0f;
}

// From src/Game/0x00747E50_CAppearance_SetSlotGore.cpp
// FUNCTION: 0x00747E50
void CAppearance::SetSlotGore(unsigned char slot, float value)
{
    if (slot < 7) {
        gore[slot] = value;
    }
}

// From src/Game/0x00747E70_CAppearance_GetHeadPartId.cpp
// FUNCTION: 0x00747E70
unsigned short CAppearance::GetHeadPartId(unsigned char part)
{
    if (part < 6) {
        return headPartId[part];
    }
    return 0xffff;
}

// From src/Game/0x00747E90_CAppearance_GetHeadPartVariation.cpp
// FUNCTION: 0x00747E90
unsigned char CAppearance::GetHeadPartVariation(unsigned char part)
{
    if (part < 6) {
        return headPartVariation[part];
    }
    return 0xff;
}

// From src/Game/0x00747EB0_CAppearance_SetHeadPartVariation.cpp
// FUNCTION: 0x00747EB0
void CAppearance::SetHeadPartVariation(unsigned char part, unsigned char value)
{
    if (part < 6) {
        headPartVariation[part] = value;
    }
}

// From src/Game/0x00747ED0_CAppearance_GetHeadPartGore.cpp
// FUNCTION: 0x00747ED0
float CAppearance::GetHeadPartGore(unsigned char part)
{
    if (part < 6) {
        return headPartGore[part];
    }
    return 0.0f;
}

// From src/Game/0x007480B0_CAppearance_IsChestClothing.cpp
// FUNCTION: 0x007480B0
bool CAppearance::IsChestClothing() const
{
    return slotBaseItem[0] == 0x26;
}

// From src/Game/0x007480C0_CAppearance_IsChestMassiveNoBoots.cpp
// FUNCTION: 0x007480C0
bool CAppearance::IsChestMassiveNoBoots() const
{
    return slotBaseItem[0] == 0x16;
}

// From src/Game/0x007480D0_CAppearance_SlotOfInventorySlot.cpp
// FUNCTION: 0x007480D0
unsigned char CAppearance::SlotOfInventorySlot(unsigned int inventorySlot)
{
    switch (inventorySlot) {
    case 0:
        return 3;
    case 1:
    case 2:
        return 4;
    default:
        return 0xff;
    case 4:
        return 0;
    case 5:
        return 5;
    case 6:
        return 2;
    case 7:
        return 1;
    case 8:
        return 6;
    }
}

// From src/Game/0x00748240_CAppearance_ClearSlots.cpp
// FUNCTION: 0x00748240
void CAppearance::ClearSlots()
{
    for (unsigned char slot = 0; slot < 7; ++slot) {
        SetSlotBaseItem(slot, 0xffff);
        SetSlotVariation(slot, 0xff);
    }
}

// From src/Game/0x007484A0_CAppearance_SetRadius.cpp
// FUNCTION: 0x007484A0
void CAppearance::SetRadius(float r)
{
    radius = r;
    float d = r + r;
    float s = d * d + height * height;
    sizeExtent = sqrtf(s);
}

// From src/Game/0x007484E0_CAppearance_SetHeight.cpp
// FUNCTION: 0x007484E0
void CAppearance::SetHeight(float h)
{
    height = h;
    float d = radius + radius;
    float s = h * h + d * d;
    sizeExtent = sqrtf(s);
}

// FUNCTION: 0x00748520
float ScriptBackend::ForScript_GetCreatureGoreLevel()
{
    if (g_ClientOptions != 0) {
        if (!((Stub*)&g_ClientOptions->attr88)->GetByte_0xC()) {
            return 0.0f;
        }
    }
    return creatureGoreLevel;
}

// From src/Game/0x00748630_CAppearance_HeadVariationTable.cpp
// FUNCTION: 0x00748630
C2DASource* CAppearance::HeadVariationTable(unsigned char part)
{
    unsigned int table;
    C2DASource* result = 0;
    if (part < 6) {
        unsigned int column = 0;
        switch (part) {
        case 0:
            column = 0x72a9cf04;
            break;
        case 1:
            column = 0x8a324c1;
            break;
        case 2:
            column = 0x513675a5;
            break;
        case 3:
            column = 0x74296f4f;
            break;
        }
        unsigned short type = appearanceType;
        if (g_rules->GetInt(2, type, column, (int*)&table)) {
            GdaStore* store = g_rules->gdaStore;
            result = store->FindTable(table);
        }
    }
    return result;
}

// From src/Game/0x007486C0_CAppearance_GetTattooMaskFile.cpp
// FUNCTION: 0x007486C0
ECBase::ECString CAppearance::GetTattooMaskFile()
{
    if (tattoo) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* table = store->FindTable(0x51);
        if (table) {
            ECBase::ECString s;
            table->GetStringByRowId(tattoo, 0xe7b466a0, &s);
            return s;
        }
    }
    return ECBase::ECString(L"");
}

// From src/Game/0x00748790_CAppearance_GetBodyTintMaskFile.cpp
// FUNCTION: 0x00748790
ECBase::ECString CAppearance::GetBodyTintMaskFile()
{
    if (bodyTintMask != 0) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* t = store->FindTable(0x52);
        if (t) {
            ECBase::ECString s;
            t->GetStringByRowId(bodyTintMask, 0xe7b466a0, &s);
            return s;
        }
    }
    return ECBase::ECString(L"");
}

// From src/Game/0x00748A40_CAppearance_SizeFromAprBase.cpp
// FUNCTION: 0x00748A40
void CAppearance::SizeFromAprBase(unsigned short type)
{
    appearanceType = type;
    float radius = 0.6f;
    float height = 1.8f;
    g_rules->GetFloat(2, type, 0xb04db298, &radius);
    if (gender == 2) {
        g_rules->GetFloat(2, appearanceType, 0x1b23d645, &height);
    } else {
        g_rules->GetFloat(2, appearanceType, 0xdd1f4c1, &height);
    }
    SetRadius(radius);
    SetHeight(height);
}

// From src/Game/0x00749020_CAppearance_GenderLetter.cpp
// FUNCTION: 0x00749020
wchar_t __stdcall CAppearance::GenderLetter(unsigned char param_1)
{
    ECBase::ECString s("m");
    if (g_rules->GetString(0x5c, param_1, 0x57246f5c, &s) == true) {
        return *s.c_str();
    }
    return *s.c_str();
}

// From src/Game/0x007490D0_CAppearance_GetModelKind.cpp
// FUNCTION: 0x007490D0
unsigned int CAppearance::GetModelKind(unsigned char original)
{
    unsigned int type = appearanceType;
    unsigned int kind = 0;
    if (original != 0) {
        type = originalAppearanceType;
    }
    if (type == 0) {
        kind = 1;
    } else {
        ECBase::ECString name;
        if (g_rules->GetString(2, type, 0x5d092182, &name)) {
            unsigned short c = *name.ToLowerAscii().c_str();
            switch (c) {
            case 0x73:
                kind = 1;
                break;
            case 0x77:
                kind = 2;
                break;
            case 0x68:
                kind = 4;
                break;
            case 0x70:
                kind = 8;
                break;
            }
        }
    }
    return kind;
}

// FUNCTION: 0x00749200
ECBase::ECString CAppearance::VariationModelName(C2DASource* table, unsigned char variation)
{
    ECBase::ECString result;
    ECBase::ECString tmp;

    table->GetStringByRowId(variation, 0x5d092182, &tmp);
    if (tmp.length() != 0) {
        result.append(tmp.c_str());
    }
    table->GetStringByRowId(variation, 0xab6204fb, &tmp);
    if (tmp.length() != 0) {
        result.append("_");
        result.append(tmp.c_str());
    }
    table->GetStringByRowId(variation, 0x1cc6f842, &tmp);
    if (tmp.length() != 0) {
        result.append(tmp.c_str());
    }
    if (result.length() != 0) {
        ECBase::ECString x;
        ECBase::ECString y;
        if (g_rules->GetString(2, GetAppearanceType(), 0x364f5082, &x) == 1) {
            if (g_rules->GetString(2, GetAppearanceType(), 0x7b02eb1a, &y) == 1 && y.length() != 0) {
                ECBase::ECString::Format(&tmp, L"%hc%hc_", x._Ptr_at_clamped(0), y._Ptr_at_clamped(0));
            } else {
                union { unsigned int word; unsigned char byte; } g;
                g.byte = gender;
                const wchar_t* xs = x.c_str();
                ECBase::ECString::Format(&tmp, L"%hc%hc_", (unsigned int)xs[0], (unsigned int)GenderLetter(g.word));
            }
            result = tmp + result;
        }
    }
    return result;
}

// From src/Game/0x00749BC0_CAppearance_LoadHairTint.cpp
// FUNCTION: 0x00749BC0
bool CAppearance::LoadHairTint(void* dest)
{
    return ((TintFile*)this)->LoadFromGdaRow(dest, hairColor, 0x54);
}

// From src/Game/0x00749C30_CAppearance_CAppearance.cpp
// FUNCTION: 0x00749C30
CAppearance::~CAppearance()
{
    loaded = false;
}
