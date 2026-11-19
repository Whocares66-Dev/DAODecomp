// Candidate for 0x0070BE30 GameModeExplore::HandleMessage_SetQuickslotMessage.

class CCCreature {
public:
    void HandleMessage_SetQuickslotMessage(void* message);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    bool HandleMessage_SetQuickslotMessage(void* message);
};

// FUNCTION: 0x0070BE30
bool GameModeExplore::HandleMessage_SetQuickslotMessage(void* message)
{
    int* msg = (int*)message;
    CCCreature* creature = g_clientExoApp->GetCreatureById(msg[1]);
    if (creature != 0) {
        creature->HandleMessage_SetQuickslotMessage(message);
    }
    return true;
}
