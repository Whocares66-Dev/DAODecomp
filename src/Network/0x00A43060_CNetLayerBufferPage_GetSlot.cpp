extern unsigned int DAT_00b58e08;

class CNetLayerBufferPage {
public:
    unsigned char pad0[4];
    unsigned int endpointIds[64];
    unsigned int refCounts[64];
    unsigned int sizes[64];
    void* buffers;

    int GetSlot(unsigned char slot, void** buffer, unsigned int* length, unsigned int* tag, unsigned char* next);
};

// FUNCTION: 0x00A43060
int CNetLayerBufferPage::GetSlot(unsigned char slot, void** buffer, unsigned int* length, unsigned int* tag, unsigned char* next)
{
    int ok;
    if (slot < 0x40) {
        unsigned int s = slot;
        *buffer = (char*)buffers + (unsigned int)(slot * DAT_00b58e08);
        *length = sizes[s];
        *tag = endpointIds[s];
        ok = 1;
    } else {
        ok = 0;
    }
    unsigned int n = slot + 1;
    *next = 0xff;
    if (n < 0x40) {
        unsigned int* p = &refCounts[n];
        do {
            if (*next != 0xff)
                return ok;
            if (*p > 0)
                *next = (unsigned char)n;
            ++n;
            ++p;
        } while (n < 0x40);
    }
    return ok;
}
