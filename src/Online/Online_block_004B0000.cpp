#include "ContentManager.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"

class OnlineFeatures {
public:
    void RequestWalletBalance();
};

// Keep the legacy Observer/vector declarations separate from the STL-based observer.


class PRCGUIShared : public SmartData::SmartObject { public: virtual Messages::ClassInfo* GetClassInfo(); virtual SmartData::SmartObject* Clone(); virtual int RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~PRCGUIShared(); };

// ECString supplies the VC2005 ECBase::ECString used by PopupData.
class CClientExoApp {
public:
    int pad0[0x158 / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;
extern wchar_t DAT_00AEE7CC[];
extern wchar_t DAT_00AEB32C[];

class DADM {
public:
    void ShowDownloadFailedPopup();
};

// From src/Online/0x004B0660_ContentManager_Refresh.cpp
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

// From src/Online/0x004B28F0_PRCGUIShared_PRCGUIShared.cpp
// FUNCTION: 0x004B28F0
PRCGUIShared::~PRCGUIShared() {}

// From src/Online/0x004B2DF0_DADM_ShowDownloadFailedPopup.cpp
// FUNCTION: 0x004B2DF0
void DADM::ShowDownloadFailedPopup()
{
    PopupData popup;

    popup.first.SetStringId(0x61484);
    *(volatile char*)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString&)popup.slots[0]).Assign(DAT_00AEE7CC);
    popup.locs28[1].SetStringId(0x4f76c);
    ((ECBase::ECString&)popup.slots[1]).Assign(DAT_00AEB32C);
    if (g_clientExoApp != 0) {
        GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->ShowPopup(&popup);
        }
    }
}
