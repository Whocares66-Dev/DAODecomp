#pragma once

namespace EC
{
class ITimer
{
  public:
    virtual inline ~ITimer();                    // slot 0, 0x004CB260
    virtual double Update(float param_1); // slot 1, 0x004CB160
    virtual float GetDeltaSeconds();      // new slot 2, matched, 0x004CB230
    virtual int GetDeltaMilliseconds();   // new slot 3, matched, 0x004CB240
    virtual float SinceUpdate();          // new slot 4, matched, 0x004CB1D0
    virtual double GetTotalSeconds();     // new slot 5, matched, 0x004CB250
    ITimer();
    unsigned __int64 microseconds; // +0x08
    float deltaSeconds;            // +0x10
    double totalSeconds;           // +0x18
};
} // namespace EC

inline EC::ITimer::~ITimer()
{
}
