// Candidate for 0x004CB240 EC::ITimer::GetDeltaMilliseconds.

namespace EC {
class ITimer {
public:
    virtual ~ITimer();
    virtual void Update();
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
    int unk4;
    int unk8;
    int unkC;
    float unk10;
};
}

// FUNCTION: 0x004CB240
int EC::ITimer::GetDeltaMilliseconds()
{
    return (int)(unk10 * 1000.0);
}
