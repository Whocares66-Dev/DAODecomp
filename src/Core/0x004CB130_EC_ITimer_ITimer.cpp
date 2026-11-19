// Candidate for 0x004CB130 EC::ITimer::ITimer.

class Clock {
public:
    static __int64 Microseconds();
};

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
    __int64 microseconds;
    float unk10;
    double unk18;
};
}

// FUNCTION: 0x004CB130
EC::ITimer::ITimer()
{
    unk10 = 0.0f;
    unk18 = 0.0;
    microseconds = Clock::Microseconds();
}
