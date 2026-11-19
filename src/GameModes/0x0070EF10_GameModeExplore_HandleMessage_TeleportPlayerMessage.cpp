// Candidate for 0x0070EF10 GameModeExplore::HandleMessage_TeleportPlayerMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeExplore {
public:
    void TeleportPlayerToCursor();
    bool HandleMessage_TeleportPlayerMessage(void* message);
};

// FUNCTION: 0x0070EF10
bool GameModeExplore::HandleMessage_TeleportPlayerMessage(void* message)
{
    TeleportPlayerToCursor();
    return true;
}
