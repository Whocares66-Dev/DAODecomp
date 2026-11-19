// Candidate for 0x00A42F50 CNetLayerBufferPage::~CNetLayerBufferPage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct ECMemory {
    static void operator_delete(void* p);
};

class CNetLayerBufferPage {
public:
    unsigned char firstFreeSlot;
    unsigned char usedSlots;
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    ~CNetLayerBufferPage();
};

// FUNCTION: 0x00A42F50
CNetLayerBufferPage::~CNetLayerBufferPage() {
    ECMemory::operator_delete(buffers);
}
