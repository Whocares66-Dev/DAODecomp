#include "PCH/CorePCH.h"
#include "Gff4/BlockRef.h"
#include "EC/WorldTimer.h"
#include "Gff4/RootedFile.h"
#include "Clock.h"
inline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

namespace Clock
{
}

typedef __int64 i64;

__forceinline float Wrap(float seconds, float perDay)
{
    while (seconds >= perDay)
        seconds -= perDay;
    return seconds;
}

namespace Gff4
{
}

// From src/Core/0x00A358F0_EC_WorldTimer_Update.cpp
// FUNCTION: 0x00A358F0
double EC::WorldTimer::Update()
{
    if (frozen == 1)
    {
        return 0.0;
    }
    unsigned __int64 now = Clock::Microseconds();
    if ((__int64)now >= (__int64)microseconds)
    {
        deltaSeconds = (float)((double)(__int64)(now - microseconds) / 1000000.0);
    }
    float step;
    if ((double)deltaSeconds < (double)0.1f)
    {
        step = deltaSeconds;
    }
    else
    {
        step = 0.1f;
    }
    microseconds = now;
    float dt = timeScale * step;
    deltaSeconds = dt;
    totalSeconds = totalSeconds + (double)dt;
    return totalSeconds;
}

// From src/Core/0x00A35980_EC_WorldTimer_SinceUpdate.cpp
// FUNCTION: 0x00A35980
float EC::WorldTimer::SinceUpdate()
{
    if (frozen)
    {
        return 0.0f;
    }
    unsigned __int64 diff = Clock::Microseconds() - microseconds;
    union {
        unsigned __int64 q;
        struct
        {
            unsigned int lo;
            unsigned int hi;
        } p;
    } u;
    u.p.lo = (unsigned int)diff;
    u.p.hi = (unsigned int)(diff >> 32);
    unsigned int sgnSrc = u.p.hi;
    u.p.hi &= 0x7fffffffu;
    double m = (double)(__int64)u.q;
    u.p.lo = 0;
    u.p.hi = sgnSrc & 0x80000000u;
    double s = (double)(__int64)u.q;
    double v = m + (-s);
    return (float)(v / 1000000.0 * timeScale);
}

// From src/Core/0x00A359E0_EC_WorldTimer_SetFrozen.cpp
// FUNCTION: 0x00A359E0
void EC::WorldTimer::SetFrozen(bool value)
{
    if (value == true)
    {
        frozen = true;
        deltaSeconds = 0.0f;
        return;
    }
    if (frozen == true)
    {
        frozen = false;
        microseconds = Clock::Microseconds();
    }
}

// From src/Core/0x00A35A10_EC_WorldTimer_Advance.cpp
// FUNCTION: 0x00A35A10
void EC::WorldTimer::Advance()
{
    Update();
    previousWorldMicroseconds = worldMicroseconds;
    if (fixedStep == 0)
    {
        worldMicroseconds = (__int64)(GetTotalSeconds() * 1000.0 * 1000.0);
        return;
    }
    int step = 1000000 / fixedStepRate;
    worldMicroseconds += step;
}

// From src/Core/0x00A35A70_EC_WorldTimer_TotalMicroseconds.cpp
// FUNCTION: 0x00A35A70
__int64 EC::WorldTimer::TotalMicroseconds()
{
    return worldMicroseconds;
}

// From src/Core/0x00A35A80_EC_WorldTimer_SetWorldTime.cpp
// FUNCTION: 0x00A35A80
void EC::WorldTimer::SetWorldTime(int day, int ms, bool update)
{
    if (update == true)
    {
        Advance();
    }
    __int64 q = TotalMicroseconds() / 1000;
    int days = (int)(q / millisecondsPerDay);
    int rem = (int)(q % millisecondsPerDay);
    dayOffset = day - days;
    millisecondOffset = ms - rem;
    if (frozen)
    {
        frozenDay = day;
        frozenMilliseconds = ms;
    }
}

// From src/Core/0x00A35AF0_EC_WorldTimer_WorldTime.cpp
// FUNCTION: 0x00A35AF0
void EC::WorldTimer::WorldTime(int *day, unsigned int *ms)
{
    unsigned __int64 now = TotalMicroseconds();
    if (frozen == 1)
    {
        *day = frozenDay;
        *ms = frozenMilliseconds;
        return;
    }
    i64 total = (i64)now / 1000;
    int days = (int)(total / millisecondsPerDay);
    int rem = (int)(total % millisecondsPerDay);
    int d = dayOffset + days;
    unsigned int m = (unsigned int)(millisecondOffset + rem);
    unsigned int upd = (unsigned int)millisecondsPerDay;
    while (m > 0xffffffffu - upd)
    {
        d = d - 1;
        m = m + upd;
    }
    while (m >= upd)
    {
        d = d + 1;
        m = m - upd;
    }
    *day = d;
    *ms = m;
}

// From src/Core/0x00A35B90_EC_WorldTimer_AddTime.cpp
// FUNCTION: 0x00A35B90
int EC::WorldTimer::AddTime(int day1, int ms1, int day2, int ms2, int *outDay, int *outMs)
{
    if (ms1 < millisecondsPerDay)
    {
        if (ms2 < millisecondsPerDay)
        {
            int day = day2 + day1;
            unsigned int ms = (unsigned int)(ms1 + ms2);
            if (ms >= (unsigned int)millisecondsPerDay)
            {
                day = day + 1;
                ms = ms - (unsigned int)millisecondsPerDay;
            }
            *outDay = day;
            *outMs = (int)ms;
            return 0;
        }
    }
    return -2;
}

// From src/Core/0x00A35BE0_EC_WorldTimer_CompareTimes.cpp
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
        return (ms1 >= ms2) - 1;
    }
    return day1 > day2 ? 1 : -1;
}

// From src/Core/0x00A35C40_EC_WorldTimer_DayNumber.cpp
// FUNCTION: 0x00A35C40
int EC::WorldTimer::DayNumber(unsigned int year, unsigned int month, unsigned int day)
{
    unsigned int result;
    if (year <= 0x7d00)
    {
        result = year * 0x150;
    }
    else
    {
        result = 0x6dec0;
    }
    if (month >= 1 && month <= 12)
    {
        month = month - 1;
        result = result + month * 0x1c;
    }
    else
    {
        result += 0x8c;
    }
    if (day - 1 <= 27)
    {
        result += day - 1;
    }
    return (int)result;
}

// From src/Core/0x00A35C90_EC_WorldTimer_MillisecondsOfDay.cpp
// FUNCTION: 0x00A35C90
int EC::WorldTimer::MillisecondsOfDay(unsigned int hour, unsigned int minute, unsigned int second, int ms)
{
    int r;
    if (hour <= 0x17)
    {
        r = minutesPerHour * hour * 60000;
    }
    else
    {
        r = minutesPerHour * 23 * 60000;
    }
    if (minute <= 0x3b)
    {
        r += minute * 60000;
    }
    else
    {
        r += 59 * 60000;
    }
    if (second <= 0x3b)
    {
        r += second * 1000;
    }
    else
    {
        r += 56000;
    }
    return r + ms;
}

// From src/Core/0x00A35CF0_EC_WorldTimer_SecondsToDayMilliseconds.cpp
// FUNCTION: 0x00A35CF0
int EC::WorldTimer::SecondsToDayMilliseconds(float seconds)
{
    if (seconds < 0.0f)
        return 0;
    float perDay = (float)secondsPerDay;
    if (perDay > seconds)
        return (int)(seconds * 1000.0);
    return (int)(Wrap(seconds, perDay) * 1000.0);
}

// From src/Core/0x00A35D80_EC_WorldTimer_SecondsToDays.cpp
// FUNCTION: 0x00A35D80
int EC::WorldTimer::SecondsToDays(float seconds)
{
    float spd = (float)secondsPerDay;
    if (seconds < spd)
    {
        return 0;
    }
    float remaining = seconds;
    int count = 0;
    while (remaining >= spd)
    {
        remaining -= spd;
        ++count;
    }
    return count;
}

// From src/Core/0x00A35DE0_EC_WorldTimer_Freeze.cpp
// FUNCTION: 0x00A35DE0
void EC::WorldTimer::Freeze()
{
    if (frozen == 0)
    {
        int day;
        int ms;
        WorldTime(&day, (unsigned int *)&ms);
        frozenDay = day;
        frozenMilliseconds = ms;
        SetFrozen(true);
    }
}

// From src/Core/0x00A35E20_EC_WorldTimer_Unfreeze.cpp
// FUNCTION: 0x00A35E20
void EC::WorldTimer::Unfreeze()
{
    if (frozen == 1)
    {
        SetWorldTime(frozenDay, frozenMilliseconds, false);
        SetFrozen(false);
    }
}

// From src/Core/0x00A35E50_EC_WorldTimer_SetMinutesPerHour.cpp
// FUNCTION: 0x00A35E50
void EC::WorldTimer::SetMinutesPerHour(unsigned char minutes)
{
    minutesPerHour = minutes;
    if (minutes == 0)
    {
        minutesPerHour = 1;
    }
    int m = minutesPerHour;
    secondsPerDay = m * 0x5a0;
    millisecondsPerDay = m * 0x15f900;
}

// From src/Core/0x00A35E80_EC_WorldTimer_SetDateTime.cpp
// FUNCTION: 0x00A35E80
void EC::WorldTimer::SetDateTime(int year, int month, int day, int hour, int minute, int second, int ms, bool flag)
{
    SetWorldTime(DayNumber(year, month, day), MillisecondsOfDay(hour, minute, second, ms), flag);
}

// From src/Core/0x00A35ED0_EC_WorldTimer_SubtractTimes.cpp
// FUNCTION: 0x00A35ED0
int EC::WorldTimer::SubtractTimes(int day1, int ms1, int day2, int ms2, int *outDay, int *outMs)
{
    unsigned int mpd;
    int d;
    unsigned int m;
    if (CompareTimes(day1, ms1, day2, ms2) == -1)
    {
        return -2;
    }
    mpd = millisecondsPerDay;
    d = day1 - day2;
    m = ms1 - ms2;
    if (m >= mpd)
    {
        d = d - 1;
        m = m + mpd;
    }
    *outDay = d;
    *outMs = m;
    return 0;
}

// From src/Core/0x00A35F30_EC_WorldTimer_WorldTimer.cpp
// FUNCTION: 0x00A35F30
EC::WorldTimer::WorldTimer() : EC::ITimer()
{
    fixedStep = 0;
    SetMinutesPerHour(5);
    previousWorldMicroseconds = worldMicroseconds = microseconds;
    SetDateTime(0x53c, 6, 1, 0x17, 0x3b, 0x38, 0, 0);
    timeScale = 1.0f;
    frozen = 0;
}

// From src/Core/0x00A35FD0_EC_WorldTimer_Save.cpp
// FUNCTION: 0x00A35FD0
void EC::WorldTimer::Save(Gff4::BlockRef *writer)
{
    int local_8;
    int local_4;
    WorldTime(&local_8, (unsigned int *)&local_4);
    writer->SetInt32(0x413d, (unsigned int *)&local_8);
    writer->SetInt32(0x413e, (unsigned int *)&local_4);
}

// From src/Core/0x00A36010_EC_WorldTimer_Load.cpp
// FUNCTION: 0x00A36010
int EC::WorldTimer::Load(Gff4::BlockRef *reader)
{
    Gff4::BlockRef *r = reader;
    unsigned int a = 0;
    int day = r->GetRawDword(0x413d, &a);
    unsigned int b = 0;
    int ms = r->GetRawDword(0x413e, &b);
    SetWorldTime(day, ms, false);
    Advance();
    Advance();
    return 1;
}

// From src/Core/0x00A36080_EC_WorldTimer_DefineSaveStruct.cpp
// FUNCTION: 0x00A36080
int EC::WorldTimer::DefineSaveStruct(Gff4::RootedFile *r)
{
    Gff4::Template local(0x54444c57);
    AddFieldInline(local, 0x413d, 5);
    AddFieldInline(local, 0x413e, 5);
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
