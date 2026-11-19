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
    unsigned __int64 microseconds;
    float unk10;
    double unk18;
};
}

// FUNCTION: 0x004CB1D0
float EC::ITimer::SinceUpdate()
{
    unsigned __int64 diff = Clock::Microseconds() - microseconds;
    return (float)((double)diff / 1000000.0);
}
