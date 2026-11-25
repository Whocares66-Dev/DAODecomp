#include "GameMode.h"

class GameModeFlyCam : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam() {}
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf28();
};

// FUNCTION: 0x0076DD20
SmartData::SmartObject* GameModeFlyCam::Clone()
{
    return new GameModeFlyCam(*this);
}
