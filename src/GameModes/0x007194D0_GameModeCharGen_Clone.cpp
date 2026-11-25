// Candidate for 0x007194D0 GameModeCharGen::Clone.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

class MessageObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* message);
};

class AttrBase {
public:
    virtual void* GetOwner();
};

class AttrBase2 {
public:
    virtual void* GetOwner2();
};

class GameMode : public Messages::MessageReceiver, public MessageObserver, public AttrBase, public AttrBase2 {
public:
    GameMode(int arg1, void* camera);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf48();
    int pad0[(0x5c - 0x24) / 4];
    int modeNumber;
    int pad1[(0x84 - 0x60) / 4];
};

class GameModeCharGen : public GameMode {
public:
    GameModeCharGen(int a, int b);
    GameModeCharGen(const GameModeCharGen& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageReceiver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual int IsInterruptible();

    bool levelUp;
    bool wasPaused;
    bool finished;
};

// FUNCTION: 0x007194D0
Messages::MessageReceiver* GameModeCharGen::Clone()
{
    return new GameModeCharGen(*this);
}
