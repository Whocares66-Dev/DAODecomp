namespace GUI {
class GUIContentManager {
public:
    bool HandleMessage_GoToRedeemCodeMessage(int param_1);
    bool OpenRedeemCodePage();
};
}

class OnlineFeatures {
public:
    char pad0[0x6d20];
    GUI::GUIContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

// FUNCTION: 0x00723AF0
bool GUI::GUIContentManager::HandleMessage_GoToRedeemCodeMessage(int param_1)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        GUI::GUIContentManager* cm = f->contentManager;
        if (cm != 0) {
            cm->OpenRedeemCodePage();
        }
    }
    return true;
}
