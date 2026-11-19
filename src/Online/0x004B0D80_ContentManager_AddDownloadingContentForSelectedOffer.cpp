// Candidate for 0x004B0D80 ContentManager::AddDownloadingContentForSelectedOffer. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Stub {
    void* GetAddress_0xC();
};

class ContentManager {
public:
    int pad0[0xdc / 4];
    Stub field_0xDC;
    void AddDownloadingContentForOffer(void* offerId);
    void AddDownloadingContentForSelectedOffer();
};

// FUNCTION: 0x004B0D80
void ContentManager::AddDownloadingContentForSelectedOffer()
{
    void* offerId = field_0xDC.GetAddress_0xC();
    AddDownloadingContentForOffer(offerId);
}
