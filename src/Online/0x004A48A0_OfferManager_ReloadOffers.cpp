// Candidate for 0x004A48A0 OfferManager::ReloadOffers. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OfferManager {
public:
    void ClearContentLists();
    void ClearAddInItems();
    void LoadOffers();
    void ReloadOffers();
};

// FUNCTION: 0x004A48A0
void OfferManager::ReloadOffers()
{
    ClearContentLists();
    ClearAddInItems();
    LoadOffers();
}
