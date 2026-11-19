namespace EC {
namespace Cutscene {
class Actor {
public:
    void ClearUnmaskedSlots(void* appearance);

    char pad0[0x4F0];
    unsigned char inventoryMask;
};
}
}

class CAppearance {
public:
    void ClearInventorySlot(int invSlot, void* item);
};

// FUNCTION: 0x007CD1C0
void EC::Cutscene::Actor::ClearUnmaskedSlots(void* appearance)
{
    CAppearance* a = (CAppearance*)appearance;
    if ((inventoryMask & 1) == 0)
        a->ClearInventorySlot(0, 0);
    if ((inventoryMask & 2) == 0) {
        a->ClearInventorySlot(1, 0);
        a->ClearInventorySlot(2, 0);
    }
    if ((inventoryMask & 4) == 0)
        a->ClearInventorySlot(4, 0);
    if ((inventoryMask & 8) == 0)
        a->ClearInventorySlot(5, 0);
    if ((inventoryMask & 0x10) == 0)
        a->ClearInventorySlot(6, 0);
    if ((inventoryMask & 0x20) == 0)
        a->ClearInventorySlot(7, 0);
}
