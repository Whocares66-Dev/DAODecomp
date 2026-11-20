extern unsigned int DAT_00b58dfc;

class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    unsigned int ChangeRefCount(unsigned char slot, int delta);
};

// FUNCTION: 0x00A42FB0
unsigned int CNetLayerBufferPage::ChangeRefCount(unsigned char slot, int delta) {
    unsigned int uVar2;
    if (slot < 0x40) {
        unsigned int* count = &refCounts[slot];
        uVar2 = *count;
        unsigned int uVar1 = uVar2;
        if (delta < 0 && -delta > (int)uVar2) {
            uVar2 = 0;
        } else {
            uVar2 += delta;
            if ((int)uVar2 > (int)DAT_00b58dfc) uVar2 = DAT_00b58dfc;
        }
        *count = uVar2;
        if (uVar1 != 0) {
            if (uVar2 == 0) {
                --usedSlots;
                if (firstFreeSlot > slot) {
                    firstFreeSlot = slot;
                }
            }
        } else if (uVar2 != 0) {
            ++usedSlots;
            if (firstFreeSlot == slot) {
                do {
                    ++firstFreeSlot;
                    if (firstFreeSlot >= 0x40) {
                        break;
                    }
                } while (refCounts[firstFreeSlot] != 0);
            }
        }
    } else {
        uVar2 = 0;
    }
    return uVar2;
}
