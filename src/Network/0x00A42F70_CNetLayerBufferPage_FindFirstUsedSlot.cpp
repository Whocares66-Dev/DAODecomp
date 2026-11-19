class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    unsigned char FindFirstUsedSlot();
};

// FUNCTION: 0x00A42F70
unsigned char CNetLayerBufferPage::FindFirstUsedSlot() {
    unsigned char s = 0;
    do {
        if (refCounts[s] > 0) {
            return s;
        }
        s = s + 1;
    } while (s < 0x40);
    return 0xff;
}
