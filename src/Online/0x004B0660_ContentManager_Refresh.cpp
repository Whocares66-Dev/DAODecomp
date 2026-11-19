// Candidate for 0x004B0660 ContentManager::Refresh.

class OnlineFeatures {
public:
    void RequestWalletBalance();
};

class ContentManager {
public:
    int pad0[0xdc / 4];
    void UpdateInstalledContentList();
    void UpdateOfferList();
    void RefreshPurchaseOffer();
    void Refresh(char refresh_wallet, char refresh_content);
};

// FUNCTION: 0x004B0660
void ContentManager::Refresh(char refresh_wallet, char refresh_content)
{
    UpdateInstalledContentList();
    if (refresh_content != 0) {
        UpdateOfferList();
        RefreshPurchaseOffer();
    }
    if (refresh_wallet != 0) {
        ((OnlineFeatures*)this)->RequestWalletBalance();
    }
}
