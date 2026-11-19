// Candidate for 0x00A430E0 CNetLayerBufferPage::SetData. Check: python tools/daocheck.py <this file>

extern unsigned int DAT_00B58E08;

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    int SetData(unsigned char slot, const void* data, unsigned int size, unsigned int aux, int unused);
};

// FUNCTION: 0x00A430E0
int CNetLayerBufferPage::SetData(unsigned char slot, const void* data, unsigned int size, unsigned int aux, int unused) {
    if (slot < 0x40 && size <= DAT_00B58E08) {
        memcpy((char*)buffers + (unsigned int)slot * DAT_00B58E08, data, size);
        sizes[slot] = size;
        endpointIds[slot] = aux;
        return 1;
    }
    return 0;
}
