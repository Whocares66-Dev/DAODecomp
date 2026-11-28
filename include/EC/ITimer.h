#pragma once

namespace EC
{
class ITimer
{
  public:
    virtual ~ITimer();                    // slot 0, 0x004CB260
    virtual double Update(float param_1); // slot 1, 0x004CB160
    virtual float GetDeltaSeconds();      // new slot 2, matched, 0x004CB230
    virtual int GetDeltaMilliseconds();   // new slot 3, matched, 0x004CB240
    virtual float SinceUpdate();          // new slot 4, matched, 0x004CB1D0
    virtual double GetTotalSeconds();     // new slot 5, matched, 0x004CB250
    ITimer();
    unsigned __int64 microseconds; // +0x8 own, 2 files; also: __int64 microseconds (own, 1
                                   // files), int unk8 (own, 1 files), unsigned __int64 unk8
                                   // (base-of-matched, 1 files); overlapped by weaker: int
                                   // unkC +0xC
    float unk10;                   // +0x10 own, 5 files
    double unk18;                  // +0x18 own, 4 files
};
} // namespace EC
