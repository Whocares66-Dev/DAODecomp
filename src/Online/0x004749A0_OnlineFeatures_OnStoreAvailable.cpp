// Candidate for 0x004749A0 OnlineFeatures::OnStoreAvailable. Check: python tools/daocheck.py <this file>

class OnlineFeatures {
public:
    void OnStoreAvailable();
private:
    int pad0[55];       // 0x00..0xDC
    short pad1;         // 0xDC..0xDE
    unsigned char unkDE; // 0xDE
};

// FUNCTION: 0x004749A0
void OnlineFeatures::OnStoreAvailable()
{
    unkDE = 1;
}
