namespace EC {
class WorldTimer {
public:
    virtual ~WorldTimer();
    virtual void Update();
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
    virtual float Update6();
    virtual void SetFrozen(bool frozen);
    virtual bool Load(void* reader);
    virtual void Save(void* writer);

    void Advance();

    char pad0[0x18];
    unsigned char fixedStep;
    char pad2[3];
    int fixedStepRate;
    unsigned __int64 worldMicroseconds;
    unsigned __int64 previousWorldMicroseconds;
    int frozenDay;
    int frozenMilliseconds;
    int pad5[5];
    float timeScale;
    bool frozen;
};
}

// FUNCTION: 0x00A35A10
void EC::WorldTimer::Advance()
{
    Update6();
    previousWorldMicroseconds = worldMicroseconds;
    if (fixedStep == 0) {
        worldMicroseconds = (__int64)(GetTotalSeconds() * 1000.0 * 1000.0);
        return;
    }
    int step = 1000000 / fixedStepRate;
    worldMicroseconds += step;
}
