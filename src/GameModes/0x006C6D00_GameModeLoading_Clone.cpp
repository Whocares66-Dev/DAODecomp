class GameModeLoading;

struct GameModeLoadingState {
    int pad0;
    bool begun;
};

class GameModeLoading {
public:
    GameModeLoading(const GameModeLoading& other);
    virtual void* Clone();
    int pad0[0x130 / 4 - 1];
    GameModeLoadingState* state;
    int pad1[(0x160 - 0x134) / 4];
};

// FUNCTION: 0x006C6D00
void* GameModeLoading::Clone()
{
    return new GameModeLoading(*this);
}
