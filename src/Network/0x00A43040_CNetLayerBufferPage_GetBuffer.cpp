// Candidate for 0x00A43040 CNetLayerBufferPage::GetBuffer. Check: python tools/daocheck.py <this file>

extern int DAT_00b58e08;

class CNetLayerBufferPage {
public:
    char pad0[0x304];
    void* buffers;

    void* GetBuffer(unsigned char slot);
};

// FUNCTION: 0x00A43040
void* CNetLayerBufferPage::GetBuffer(unsigned char slot) {
    if (slot < 0x40) {
        return (void*)((unsigned int)slot * DAT_00b58e08 + (unsigned int)buffers);
    }
    return 0;
}
