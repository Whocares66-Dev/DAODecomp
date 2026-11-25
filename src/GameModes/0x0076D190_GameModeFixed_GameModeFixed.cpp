#include "GameMode.h"

class GameModeFixed : public GameMode {
public:
    GameModeFixed(int a, int b);
    virtual ~GameModeFixed();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void vf28();
    virtual void vf48_GameMode();
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
};

// FUNCTION: 0x0076D190
GameModeFixed::GameModeFixed(int a, int b) : GameMode(a, (void*)b)
{
    this->modeNumber = 7;
}


