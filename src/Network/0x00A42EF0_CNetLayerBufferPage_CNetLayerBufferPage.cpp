void* operator_new(unsigned int size);

extern unsigned int DAT_00b58df4;
extern unsigned int DAT_00b58e08;

class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    CNetLayerBufferPage();
    ~CNetLayerBufferPage();
};

// FUNCTION: 0x00A42EF0
CNetLayerBufferPage::CNetLayerBufferPage() {
    firstFreeSlot = 0;
    usedSlots = 0;
    unsigned int* p = refCounts;
    int n = 64;
    do {
        p[-64] = DAT_00b58df4;
        *p = 0;
        p[64] = 0;
        ++p;
        --n;
    } while (n != 0);
    buffers = operator_new(DAT_00b58e08 << 6);
}
