#pragma once

#include <string.h>

#include "EC/ITimer.h"
namespace Gff4 { class BlockRef; }

namespace Gff4
{
class RootedFile;
}

namespace EC
{
class WorldTimer : public EC::ITimer
{
  public:
    WorldTimer();
    virtual ~WorldTimer()
    {
    }
    virtual double Update();
    virtual float SinceUpdate();
    virtual void SetFrozen(bool value);
    virtual int Load(Gff4::BlockRef *reader);
    virtual void Save(Gff4::BlockRef *writer);
    void Advance();
    __int64 TotalMicroseconds();
    void SetWorldTime(int day, int ms, bool update);
    void WorldTime(int *day, unsigned int *ms);
    int AddTime(int day1, int ms1, int day2, int ms2, int *outDay, int *outMs);
    int CompareTimes(int day1, int ms1, int day2, int ms2);
    int DayNumber(unsigned int year, unsigned int month, unsigned int day);
    int MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms);
    int SecondsToDayMilliseconds(float seconds);
    int SecondsToDays(float seconds);
    void Freeze();
    void Unfreeze();
    void SetMinutesPerHour(unsigned char minutes);
    void SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, bool flag);
    int SubtractTimes(int day1, int ms1, int day2, int ms2, int *outDay, int *outMs);
    static int DefineSaveStruct(Gff4::RootedFile *r);
    unsigned char fixedStep;                    // +0x20
    char pad_0021[0x3];                         // +0x21 unproven
    int fixedStepRate;                          // +0x24
    unsigned __int64 worldMicroseconds;         // +0x28
    unsigned __int64 previousWorldMicroseconds; // +0x30
    int frozenDay;                              // +0x38
    int frozenMilliseconds;                     // +0x3C
    int dayOffset;                              // +0x40
    int millisecondOffset;                      // +0x44
    int minutesPerHour;                         // +0x48
    int millisecondsPerDay;                     // +0x4C
    int secondsPerDay;                          // +0x50
    float timeScale;                            // +0x54
    unsigned char frozen;                       // +0x58
    char pad_0059[0x7];                         // +0x59 to the end, unproven
};
} // namespace EC
