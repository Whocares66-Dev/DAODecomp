#include "CAppearance.h"


unsigned short CAppearance::GetSlotBaseItem(unsigned char slot) { if (slot < 7) return slotBaseItem[slot]; return 0xffff; }
unsigned char CAppearance::GetSlotVariation(unsigned char slot) { if (slot < 7) return slotVariation[slot]; return 0xff; }
float CAppearance::GetSlotGore(unsigned char slot) { if (slot < 7) return gore[slot]; return 0.0f; }
int CAppearance::GetSlotMaterialType(unsigned char slot) { if (slot < 7) return slotMaterialType[slot]; return 0xff; }
int CAppearance::GetSlotTintOverride(unsigned char slot) { if (slot < 7) return slotTintOverride[slot]; return 0; }
unsigned short CAppearance::GetHeadPartId(unsigned char part) { if (part < 6) return headPartId[part]; return 0xffff; }
unsigned char CAppearance::GetHeadPartVariation(unsigned char part) { if (part < 6) return headPartVariation[part]; return 0xff; }
float CAppearance::GetHeadPartGore(unsigned char part) { if (part < 6) return headPartGore[part]; return 0.0f; }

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
