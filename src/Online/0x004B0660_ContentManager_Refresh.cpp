// Candidate for 0x004B0660 ContentManager::Refresh.

#include "ContentManager.h"
class OnlineFeatures {
public:
    void RequestWalletBalance();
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
