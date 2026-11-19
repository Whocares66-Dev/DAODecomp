struct GameModeLoadingState {
    int pad0;
    bool begun;
};

class GameModeLoading {
public:
    int pad0[0x130 / 4];
    GameModeLoadingState* state;
    bool IsFinished();
};

// FUNCTION: 0x006C51E0
bool GameModeLoading::IsFinished()
{
    return state->begun == false;
}
