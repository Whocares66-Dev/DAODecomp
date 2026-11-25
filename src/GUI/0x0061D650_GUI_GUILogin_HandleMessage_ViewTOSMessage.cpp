#include <vector>
#include "EclipseGame.h"
#include "CClientExoApp.h"


class OnlineFeatures {
public:
    void RequestTermsOfService();
    char pad0[0x11c];
    std::vector<unsigned int> list11c;
};


extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUILogin {
public:
    void ResetTOSText();
    bool HandleMessage_ViewTOSMessage(void* message);
};
}

// FUNCTION: 0x0061D650
bool GUI::GUILogin::HandleMessage_ViewTOSMessage(void* message) {
    ResetTOSText();
    EclipseGame* game = EclipseGame::Get();
    OnlineFeatures* features = game->GetOnlineFeatures();
    features->RequestTermsOfService();
    void* gui = g_clientExoApp->guiSystem;
    if (EclipseGame::Get() != 0 && gui != 0) {
        unsigned int v = 0x35;
        EclipseGame* g2 = EclipseGame::Get();
        OnlineFeatures* f2 = g2->GetOnlineFeatures();
        f2->list11c.push_back(v);
    }
    return true;
}
