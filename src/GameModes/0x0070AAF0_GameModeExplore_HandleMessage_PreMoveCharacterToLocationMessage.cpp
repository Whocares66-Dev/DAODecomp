// Candidate for 0x0070AAF0 GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeExplore {
public:
    static bool s_movePressed;
    bool HandleMessage_PreMoveCharacterToLocationMessage(void* message);
};

bool GameModeExplore::s_movePressed;

// FUNCTION: 0x0070AAF0
bool GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage(void* message)
{
    return s_movePressed = true;
}
