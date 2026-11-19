// Candidate for 0x00611780 GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage.

class CClientExoApp {
public:
    void SetGameMode(int mode, int force, void* data);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
    class DragonAgeGUISystem {
    public:
        char pad0[0x1d0];
        int lastRingFullScreen;
        void ShowOnlyFullScreen(unsigned int sceneId);
        bool HandleMessage_DisplayLastFullScreenGUIMessage(int message);
    };
}

// FUNCTION: 0x00611780
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage(int message)
{
    g_clientExoApp->SetGameMode(3, 0, 0);
    ShowOnlyFullScreen(lastRingFullScreen);
    return true;
}
