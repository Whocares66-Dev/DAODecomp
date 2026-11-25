// Candidate for 0x00723590 GUI::GUIContentManager::RefreshData.

#include "ContentManager.h"

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

#include "EclipseGame.h"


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
