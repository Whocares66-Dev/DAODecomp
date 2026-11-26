#include "OfferManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "Notifications.h"

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int a, unsigned int b, const ECBase::ECString& s, int c);
};


// From src/Online/0x0049B310_OfferManager_Update.cpp
// FUNCTION: 0x0049B310
void OfferManager::Update()
{
    if (unk98 != 0) {
        return;
    }
    if (unk90 != 0) {
        unk90 = 0;
        SendAddInTelemetry();
    }
    if (unk91 != 0 && g_clientExoApp != 0) {
        if (g_clientExoApp->GetGameMode() == 0) {
            if (g_clientExoApp->GetParty() != 0) {
                CCParty* p = g_clientExoApp->GetParty();
                (&p->notifications)->AddOfferAlert();
                unk91 = 0;
                if (EclipseGame::Get() != 0) {
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x504e4f54, "offer", 0);
                }
            }
        }
    }
}

// From src/Online/0x004A48A0_OfferManager_ReloadOffers.cpp
// FUNCTION: 0x004A48A0
void OfferManager::ReloadOffers()
{
    ClearContentLists();
    ClearAddInItems();
    LoadOffers();
}
