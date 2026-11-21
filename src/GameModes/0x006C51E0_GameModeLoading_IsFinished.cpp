#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)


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
