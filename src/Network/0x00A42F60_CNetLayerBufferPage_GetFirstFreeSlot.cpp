// Candidate for 0x00A42F60 CNetLayerBufferPage::GetFirstFreeSlot. Check: python tools/daocheck.py <this file>

class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    unsigned char GetFirstFreeSlot();
};

// FUNCTION: 0x00A42F60
unsigned char CNetLayerBufferPage::GetFirstFreeSlot() {
    unsigned char s = firstFreeSlot;
    if (s >= 0x40) {
        return 0xff;
    }
    return s;
}
