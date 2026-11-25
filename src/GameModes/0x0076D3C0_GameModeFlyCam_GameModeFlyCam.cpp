#include "GameMode.h"

class GameModeFlyCam : public GameMode {
public:
    GameModeFlyCam(int a, void* b);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf28();
};

// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(int a, void* b)
    : GameMode(a, b)
{
    modeNumber = 6;
}
