// Candidate for 0x00A42F90 CNetLayerBufferPage::GetRefCount. Check: python tools/daocheck.py <this file>

class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    unsigned int GetRefCount(unsigned char slot);
};

// FUNCTION: 0x00A42F90
unsigned int CNetLayerBufferPage::GetRefCount(unsigned char slot) {
    if (slot < 0x40) {
        return refCounts[slot];
    }
    return 0;
}
