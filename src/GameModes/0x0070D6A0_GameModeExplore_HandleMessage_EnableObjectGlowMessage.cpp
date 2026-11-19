// Candidate for 0x0070D6A0 GameModeExplore::HandleMessage_EnableObjectGlowMessage.

extern unsigned char g_objectGlowEnabled;

class GameModeExplore {
public:
    static void RefreshObjectGlow();
    bool HandleMessage_EnableObjectGlowMessage(void* message);
};

// FUNCTION: 0x0070D6A0
bool GameModeExplore::HandleMessage_EnableObjectGlowMessage(void* message)
{
    g_objectGlowEnabled = 1;
    RefreshObjectGlow();
    return true;
}
