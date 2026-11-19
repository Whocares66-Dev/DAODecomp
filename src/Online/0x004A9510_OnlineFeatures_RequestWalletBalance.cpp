class OfferManager;

class OnlineFeatures;

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class OfferManager {
public:
    void RequestWalletBalance();
};

class OnlineFeatures {
public:
    static void RequestWalletBalance();
private:
    char pad0[0x6d1c];
    OfferManager* offerManager;
};

// FUNCTION: 0x004A9510
void OnlineFeatures::RequestWalletBalance()
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        if (f->offerManager != 0) {
            EclipseGame::Get()->GetOnlineFeatures()->offerManager->RequestWalletBalance();
            return;
        }
    }
}
