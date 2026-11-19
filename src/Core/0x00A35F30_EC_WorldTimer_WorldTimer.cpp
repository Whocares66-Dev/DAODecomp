namespace EC {
class ITimer {
public:
    ITimer();
    virtual ~ITimer();
    virtual void Update();
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
    unsigned __int64 unk8;
    char pad0[0x10];
};

class WorldTimer : public ITimer {
public:
    WorldTimer();
    virtual ~WorldTimer();
    virtual float SinceUpdate();
    virtual void Update(int dt);
    virtual void SetFrozen(bool frozen);
    virtual bool Load(void* reader);
    virtual void Save(void* writer);

    void SetMinutesPerHour(unsigned char minutes);
    void SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, int flag);

    unsigned char fixedStep;
    char pad2[3];
    int fixedStepRate;
    unsigned __int64 worldMicroseconds;
    unsigned __int64 previousWorldMicroseconds;
    int frozenDay;
    int frozenMilliseconds;
    int pad5[5];
    float timeScale;
    unsigned char frozen;
};
}

// FUNCTION: 0x00A35F30
EC::WorldTimer::WorldTimer() : EC::ITimer()
{
    fixedStep = 0;
    SetMinutesPerHour(5);
    previousWorldMicroseconds = worldMicroseconds = unk8;
    SetDateTime(0x53c, 6, 1, 0x17, 0x3b, 0x38, 0, 0);
    timeScale = 1.0f;
    frozen = 0;
}
