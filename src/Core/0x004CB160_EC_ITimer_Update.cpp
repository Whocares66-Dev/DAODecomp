class Clock {
public:
    static unsigned __int64 Microseconds();
};

namespace EC {
class ITimer {
public:
    virtual ~ITimer();
    virtual void Update();
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
    double Update(float param_1);
    unsigned __int64 microseconds;
    float unk10;
    double unk18;
};
}

// FUNCTION: 0x004CB160
double EC::ITimer::Update(float param_1)
{
    unsigned __int64 now = Clock::Microseconds();
    if ((__int64)now >= (__int64)microseconds) {
        unk10 = (float)((double)(__int64)(now - microseconds) / 1000000.0);
    }
    if (param_1 > 0.0f) {
        unk10 = 1.0f / param_1;
    }
    microseconds = now;
    unk18 += unk10;
    return unk18;
}
