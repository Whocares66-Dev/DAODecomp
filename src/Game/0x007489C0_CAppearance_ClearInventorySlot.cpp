#include "CItem.h"  // verified class header (tools/adopt.py)
class CAppearance {
public:
    char pad0[0x10];
    unsigned int bodyTintMask;
    unsigned int originalBodyTintMask;
    char pad18[8];
    unsigned int bodyTint;
    unsigned int originalBodyTint;
    char pad28[0x12a-0x28];
    unsigned short slotBaseItem[7];
    unsigned char slotVariation[7];
    unsigned char slotHeraldry[7];
    char pad146[2];
    unsigned int slotMaterialType[7];
    unsigned int slotTintOverride[7];
    static unsigned char SlotOfInventorySlot(unsigned int inventorySlot);
    void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    void SetSlotVariation(unsigned char slot, unsigned char variation);
    void SetSlotHeraldry(unsigned char slot, unsigned char value);
    void SetSlotMaterialType(unsigned char slot, int value);
    void SetSlotTintOverride(unsigned char slot, int value);
    void SetBodyTint(unsigned int value);
    void SetBodyTintMask(unsigned int value);
    void ClearInventorySlot(int invSlot, CItem* item);
};
__declspec(noinline) void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem) { if (slot < 7) slotBaseItem[slot] = baseItem; }
__declspec(noinline) void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation) { if (slot < 7) slotVariation[slot] = variation; }
__declspec(noinline) void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value) { if (slot < 7) slotHeraldry[slot] = value; }
__declspec(noinline) void CAppearance::SetSlotMaterialType(unsigned char slot, int value) { if (slot < 7) slotMaterialType[slot] = value; }
__declspec(noinline) void CAppearance::SetSlotTintOverride(unsigned char slot, int value) { if (slot < 7) slotTintOverride[slot] = value; }
__declspec(noinline) void CAppearance::SetBodyTint(unsigned int value) { bodyTint = value; }
__declspec(noinline) void CAppearance::SetBodyTintMask(unsigned int value) { bodyTintMask = value; }
__declspec(noinline) unsigned char CAppearance::SlotOfInventorySlot(unsigned int inventorySlot)
{
    switch (inventorySlot) {
    case 0: return 3;
    case 1: case 2: return 4;
    case 4: return 0;
    case 5: return 5;
    case 6: return 2;
    case 7: return 1;
    case 8: return 6;
    default: return 0xff;
    }
}
// FUNCTION: 0x007489C0
void CAppearance::ClearInventorySlot(int invSlot, CItem* item)
{
    unsigned char slot = SlotOfInventorySlot(invSlot);
    if (slot != 0xff) {
        SetSlotBaseItem(slot, 0xffff);
        SetSlotVariation(slot, 0xff);
        SetSlotHeraldry(slot, 0xff);
        SetSlotMaterialType(slot, -1);
        SetSlotTintOverride(slot, -1);
    }
    if (item && *reinterpret_cast<const int*>(reinterpret_cast<const char*>(item) + 0x4b4)) {
        SetBodyTint(originalBodyTint);
        SetBodyTintMask(originalBodyTintMask);
    }
}
