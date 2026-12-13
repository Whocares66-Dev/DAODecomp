#include "PCH/CorePCH.h"
#include "Gff4/BlockRef.h"
#include "EC/WorldTimer.h"
#include "Gff4/RootedFile.h"
#include "Clock.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"

static inline float Wrap(float seconds, float perDay)
{
    while (seconds >= perDay)
        seconds -= perDay;
    return seconds;
}

// FUNCTION: 0x00A358F0
double EC::WorldTimer::Update()
{
    if (frozen == 1)
    {
        return 0.0;
    }
    const __int64 now = Clock::Microseconds();
    if (now >= static_cast<__int64>(microseconds))
    {
        const __int64 elapsed = now - microseconds;
        deltaSeconds = static_cast<float>(elapsed / 1000000.0);
    }
    const float step = deltaSeconds < 0.1f ? deltaSeconds : 0.1f;
    microseconds = now;
    const float dt = timeScale * step;
    deltaSeconds = dt;
    totalSeconds += dt;
    return totalSeconds;
}

// FUNCTION: 0x00A35980
float EC::WorldTimer::SinceUpdate()
{
    if (frozen)
    {
        return 0.0f;
    }
    unsigned __int64 diff = Clock::Microseconds() - microseconds;
    const double seconds = diff / 1000000.0;
    return static_cast<float>(seconds * timeScale);
}

// FUNCTION: 0x00A359E0
void EC::WorldTimer::SetFrozen(bool value)
{
    if (value == true)
    {
        frozen = true;
        deltaSeconds = 0.0f;
        return;
    }
    if (frozen == 1)
    {
        frozen = false;
        microseconds = Clock::Microseconds();
    }
}

// FUNCTION: 0x00A35A10
void EC::WorldTimer::Advance()
{
    Update();
    previousWorldMicroseconds = worldMicroseconds;
    if (fixedStep == 0)
    {
        worldMicroseconds = static_cast<__int64>(GetTotalSeconds() * 1000.0 * 1000.0);
        return;
    }
    int step = 1000000 / fixedStepRate;
    worldMicroseconds += step;
}

// FUNCTION: 0x00A35A70
__int64 EC::WorldTimer::TotalMicroseconds()
{
    return worldMicroseconds;
}

static inline void SplitWorldTime(__int64 microseconds, const int &millisecondsPerDay, int &days, int &remainder)
{
    const __int64 total = microseconds / 1000;
    days = static_cast<int>(total / millisecondsPerDay);
    remainder = static_cast<int>(total % millisecondsPerDay);
}

// FUNCTION: 0x00A35A80
void EC::WorldTimer::SetWorldTime(int day, int ms, bool update)
{
    if (update == true)
    {
        Advance();
    }
    int days, remainder;
    SplitWorldTime(TotalMicroseconds(), millisecondsPerDay, days, remainder);
    dayOffset = day - days;
    millisecondOffset = ms - remainder;
    if (frozen)
    {
        frozenDay = day;
        frozenMilliseconds = ms;
    }
}

// FUNCTION: 0x00A35AF0
void EC::WorldTimer::WorldTime(int *day, int *ms)
{
    const __int64 now = TotalMicroseconds();
    if (frozen == 1)
    {
        *day = frozenDay;
        *ms = frozenMilliseconds;
        return;
    }
    int days, remainder;
    SplitWorldTime(now, millisecondsPerDay, days, remainder);
    int currentDay = dayOffset + days;
    unsigned int elapsed = millisecondOffset + remainder;
    const unsigned int dayLength = millisecondsPerDay;
    // Negative offsets within one day wrap into the top of the unsigned range.
    while (elapsed > 0xffffffffu - dayLength)
    {
        --currentDay;
        elapsed += dayLength;
    }
    while (elapsed >= dayLength)
    {
        ++currentDay;
        elapsed -= dayLength;
    }
    *day = currentDay;
    *ms = elapsed;
}

// FUNCTION: 0x00A35B90
int EC::WorldTimer::AddTime(int day1, int ms1, int day2, int ms2, int *outDay, int *outMs)
{
    if (ms1 >= millisecondsPerDay || ms2 >= millisecondsPerDay)
        return -2;

    int day = day2 + day1;
    const unsigned int dayLength = millisecondsPerDay;
    unsigned int ms = ms1 + ms2;
    if (ms >= dayLength)
    {
        ++day;
        ms -= dayLength;
    }
    *outDay = day;
    *outMs = ms;
    return 0;
}

// FUNCTION: 0x00A35BE0
int EC::WorldTimer::CompareTimes(int day1, int ms1, int day2, int ms2)
{
    if (ms1 < 0 || ms1 >= millisecondsPerDay || ms2 < 0 || ms2 >= millisecondsPerDay)
    {
        return -2;
    }
    if (day1 == day2)
    {
        if (ms1 > ms2)
        {
            return 1;
        }
        return ms1 < ms2 ? -1 : 0;
    }
    return day1 > day2 ? 1 : -1;
}

// FUNCTION: 0x00A35C40
int EC::WorldTimer::DayNumber(unsigned int year, unsigned int month, unsigned int day)
{
    // A year has twelve 28-day months. Invalid components fall back to year 1340, month 6 and day 1.
    const unsigned int daysPerMonth = 28;
    const unsigned int daysPerYear = 12 * daysPerMonth;
    unsigned int result;
    if (year <= 32000)
        result = year * daysPerYear;
    else
        result = 1340 * daysPerYear;
    if (month >= 1 && month <= 12)
        result += (month - 1) * daysPerMonth;
    else
        result += 5 * daysPerMonth;
    if (day - 1 <= daysPerMonth - 1)
        result += day - 1;
    return result;
}

// FUNCTION: 0x00A35C90
int EC::WorldTimer::MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms)
{
    // Out-of-range seconds use 56, the same default as the initial world time.
    int result;
    if (hour <= 23)
        result = minutesPerHour * hour * 60000;
    else
        result = minutesPerHour * 23 * 60000;
    if (minute <= 59)
        result += minute * 60000;
    else
        result += 59 * 60000;
    if (second <= 59)
        result += second * 1000;
    else
        result += 56 * 1000;
    return result + ms;
}

// FUNCTION: 0x00A35CF0
int EC::WorldTimer::SecondsToDayMilliseconds(float seconds)
{
    if (seconds < 0.0f)
        return 0;
    const float perDay = static_cast<float>(secondsPerDay);
    if (perDay > seconds)
        return static_cast<int>(seconds * 1000.0);
    return static_cast<int>(Wrap(seconds, perDay) * 1000.0);
}

// FUNCTION: 0x00A35D80
int EC::WorldTimer::SecondsToDays(float seconds)
{
    const float perDay = static_cast<float>(secondsPerDay);
    if (seconds < perDay)
    {
        return 0;
    }
    float remaining = seconds;
    int count = 0;
    while (remaining >= perDay)
    {
        remaining -= perDay;
        ++count;
    }
    return count;
}

// FUNCTION: 0x00A35DE0
void EC::WorldTimer::Freeze()
{
    if (frozen == 0)
    {
        int day;
        int ms;
        WorldTime(&day, &ms);
        frozenDay = day;
        frozenMilliseconds = ms;
        SetFrozen(true);
    }
}

// FUNCTION: 0x00A35E20
void EC::WorldTimer::Unfreeze()
{
    if (frozen == 1)
    {
        SetWorldTime(frozenDay, frozenMilliseconds, false);
        SetFrozen(false);
    }
}

// FUNCTION: 0x00A35E50
void EC::WorldTimer::SetMinutesPerHour(unsigned char minutes)
{
    minutesPerHour = minutes;
    if (minutes == 0)
    {
        minutesPerHour = 1;
    }
    secondsPerDay = minutesPerHour * 24 * 60;
    millisecondsPerDay = minutesPerHour * 24 * 60 * 1000;
}

// FUNCTION: 0x00A35E80
void EC::WorldTimer::SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, bool flag)
{
    SetWorldTime(DayNumber(year, month, day), MillisecondsOfDay(hour, minute, second, ms), flag);
}

// FUNCTION: 0x00A35ED0
int EC::WorldTimer::SubtractTimes(int day1, int ms1, int day2, int ms2, int *outDay, int *outMs)
{
    if (CompareTimes(day1, ms1, day2, ms2) == -1)
    {
        return -2;
    }
    const unsigned int dayLength = millisecondsPerDay;
    int day = day1 - day2;
    unsigned int ms = ms1 - ms2;
    if (ms >= dayLength)
    {
        --day;
        ms += dayLength;
    }
    *outDay = day;
    *outMs = ms;
    return 0;
}

// FUNCTION: 0x00A35F30
EC::WorldTimer::WorldTimer() : EC::ITimer()
{
    fixedStep = 0;
    SetMinutesPerHour(5);
    previousWorldMicroseconds = worldMicroseconds = microseconds;
    SetDateTime(1340, 6, 1, 23, 59, 56, 0, false);
    timeScale = 1.0f;
    frozen = 0;
}

// FUNCTION: 0x00A35FD0
void EC::WorldTimer::Save(Gff4::BlockRef *writer)
{
    int day;
    int ms;
    WorldTime(&day, &ms);
    writer->SetInt32(Gff4::FieldId::SavegameWorldTimerDay, day);
    writer->SetInt32(Gff4::FieldId::SavegameWorldTimerTime, ms);
}

// FUNCTION: 0x00A36010
int EC::WorldTimer::Load(Gff4::BlockRef *reader)
{
    unsigned int defaultDay = 0;
    int day = reader->GetRawDword(Gff4::FieldId::SavegameWorldTimerDay, defaultDay);
    unsigned int defaultTime = 0;
    int ms = reader->GetRawDword(Gff4::FieldId::SavegameWorldTimerTime, defaultTime);
    SetWorldTime(day, ms, false);
    Advance();
    Advance();
    return 1;
}

// FUNCTION: 0x00A36080
int EC::WorldTimer::DefineSaveStruct(Gff4::RootedFile *r)
{
    Gff4::Template local('TDLW');
    AddField(local, Gff4::FieldId::SavegameWorldTimerDay, Gff4::kFieldTypeSint32);
    AddField(local, Gff4::FieldId::SavegameWorldTimerTime, Gff4::kFieldTypeSint32);
    return r->AddTemplate(&local);
}

// Packet/buffer and calendar constants: the exe has them at 0x00B58BC4..0x00B58C3F, after the last of CNetLayer's
// data (its vftable) and before EC::WorldTimer's vftable, i.e. in the object that follows CNetLayer's (this one,
// 0x00A358F0). No code loads them.

namespace NetLayerConfig
{
extern const int kMinPacketSize = 0;

extern const int kMaxUdpPayloadSize = 1340;

extern const int kMaxMessageSize = 32000;

extern const int kMaxShortValue = 32767;

extern const int kMinChannelCount = 1;

extern const int kChannelCount = 6;

extern const int kPacketHeaderSize = 12;

extern const int kDefaultProtocolVersion = 1;

extern const int kMinPlayerCount = 1;

extern const int kUdpIpHeaderSize = 28;

extern const int kMinHour = 0;

extern const int kMaxHour = 23;

extern const int kHoursMax = 23;

extern const int kMinMinute = 0;

extern const int kMaxMinute = 59;

extern const int kMinutesMax = 59;

extern const int kMinSecond = 0;

extern const int kSecondsWindow = 56;

extern const int kMaxSecond = 59;

extern const int kMinMillisecond = 0;

extern const int kBaseMillisecond = 0;

extern const int kMaxMillisecond = 999;

extern const int kMonthsPerYear = 12;

extern const int kDaysPerMonth = 28;

extern const int kDaysPerYear = 336;

extern const int kHoursPerDay = 24;

extern const int kMinutesPerHour = 60;

extern const int kMillisecondsPerSecond = 1000;

extern const int kMillisecondsPerMinute = 60000;

extern const int kDefaultPingIntervalMs = 1000;

extern const int kInvalidConnectionResult = -2;

} // namespace NetLayerConfig
