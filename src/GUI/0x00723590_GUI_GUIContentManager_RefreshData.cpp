// Candidate for 0x00723590 GUI::GUIContentManager::RefreshData.

class ContentManager {
public:
    void Refresh(char refresh_wallet, char refresh_content);
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUIContentManager {
public:
    void RefreshData();
};
}

// FUNCTION: 0x00723590
void GUI::GUIContentManager::RefreshData()
{
    if (EclipseGame::Get() != 0) {
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* online = game->GetOnlineFeatures();
        ContentManager* cm = online->contentManager;
        if (cm != 0) {
            cm->Refresh(1, 1);
        }
    }
}
