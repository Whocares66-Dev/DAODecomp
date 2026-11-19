// Candidate for 0x00719260 GameModeCharGen::IsInterruptible. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeCharGen {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeCharGen();
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual unsigned char IsFinished();
    virtual int IsInterruptible();

    int pad0[0x80 / 4];
    bool levelUp;
    bool wasPaused;
    bool finished;
};

// FUNCTION: 0x00719260
int GameModeCharGen::IsInterruptible()
{
    return finished == false;
}
