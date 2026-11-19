// Candidate for 0x006193B0 GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class OnlineFeatures {
public:
    void BeginAccountCreationFlow();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUILogin {
public:
    bool HandleMessage_BeginAccountCreationFlowMessage(void* message);
};
}

// FUNCTION: 0x006193B0
bool GUI::GUILogin::HandleMessage_BeginAccountCreationFlowMessage(void* message) {
    EclipseGame* game = EclipseGame::Get();
    OnlineFeatures* features = game->GetOnlineFeatures();
    features->BeginAccountCreationFlow();
    return true;
}
