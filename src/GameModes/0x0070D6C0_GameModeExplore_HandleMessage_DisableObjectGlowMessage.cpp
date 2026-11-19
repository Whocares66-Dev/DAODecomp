// Candidate for 0x0070D6C0 GameModeExplore::HandleMessage_DisableObjectGlowMessage.

extern unsigned char g_objectGlowEnabled;

// keeps its own GameModeExplore: C3861 'RefreshObjectGlow': identifier not found
class GameModeExplore {
public:
    void RefreshObjectGlow();
    bool HandleMessage_DisableObjectGlowMessage(void* message);
};

// FUNCTION: 0x0070D6C0
bool GameModeExplore::HandleMessage_DisableObjectGlowMessage(void* message)
{
    g_objectGlowEnabled = 0;
    RefreshObjectGlow();
    return true;
}
