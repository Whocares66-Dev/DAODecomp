namespace EC {
class WorldTimer {
public:
    virtual ~WorldTimer();
    virtual void Update();
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
    virtual void Update6();
    virtual void SetFrozen(bool frozen);
    virtual bool Load(void* reader);
    virtual void Save(void* writer);

    void SetWorldTime(int day, int ms, bool update);
    void Unfreeze();

    int pad0[7];
    unsigned char fixedStep;
    char pad2[3];
    int fixedStepRate;
    int pad3[4];
    int frozenDay;
    int frozenMilliseconds;
    int pad5[5];
    float timeScale;
    unsigned char frozen;
};
}

// FUNCTION: 0x00A35E20
void EC::WorldTimer::Unfreeze()
{
    if (frozen == 1) {
        SetWorldTime(frozenDay, frozenMilliseconds, false);
        SetFrozen(false);
    }
}
