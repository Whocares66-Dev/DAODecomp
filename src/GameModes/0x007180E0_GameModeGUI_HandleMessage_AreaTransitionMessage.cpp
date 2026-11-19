// Candidate for 0x007180E0 GameModeGUI::HandleMessage_AreaTransitionMessage.

class WorldMap {
public:
    void BeginTravelFromAreaTransition(void* a, int b);
};

class CClientExoApp {
public:
    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class GameModeGUI {
public:
    bool HandleMessage_AreaTransitionMessage(char* msg);
};

// FUNCTION: 0x007180E0
bool GameModeGUI::HandleMessage_AreaTransitionMessage(char* msg)
{
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0) {
        wm->BeginTravelFromAreaTransition(msg + 4, *(int*)(msg + 0x20));
    }
    return true;
}
