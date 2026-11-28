#include <windows.h>
#include <sys/timeb.h>
#include <new>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GASObject;
class GASDate;
class GASEnvironment;

struct RefObj
{
    int unk0, unk4, unk8;
    int refs;
    void FUN_009802B0();
};

class GASValue
{
  public:
    unsigned char type;
    RefObj *value;
    int unk8, unkC;
    void FUN_00983360();
    void FUN_00984200(GASObject *);
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int) const;
    double FUN_00983A20(GASEnvironment *);
};

class GASObjectInterface
{
  public:
    virtual ~GASObjectInterface();
    virtual void vf1();
    virtual int vf2();
    void *unk4;
};

class GASFnCall
{
  public:
    virtual ~GASFnCall();
    GASValue *result;
    GASObjectInterface *object;
    int unk0C[3];
    GASEnvironment *env;
    int count;
    GASValue *FUN_00983430(unsigned);
};

class GMemory
{
  public:
    static void *__stdcall Alloc(unsigned);
};

struct DateVtable
{
    void(__thiscall *addref)(GASDate *);
    void(__fastcall *release)(GASDate *, unsigned);
};

template <class T> class GRefCountBase
{
  public:
    virtual ~GRefCountBase() throw();
    int unk4;
    DateVtable *vtable;
    int unkC;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
};

class GASDate : public GASObject
{
  public:
    char pad18[0x18];
    __int64 utcTime;
    int unk38, unk3C, unk40, unk44;
    __int64 localTime;
    int millisecondsOfDay, year, dayOfYear, timezoneOffset;
    GASDate(GASEnvironment *) throw();
    void FUN_009C0D50();
    void FUN_009C0E00(__int64);
};

bool __fastcall FUN_009C0C00(int year);
extern int DAT_00B53614[2][12];

// Days from the Unix epoch to the start of the given year.
int __fastcall FUN_009C0C50(int t)
{
    t -= 1970;
    return (t + 369) / 400 - (t + 69) / 100 + (t + 1) / 4 + t * 365;
}

__forceinline GASDate *Retain(GASDate *date)
{
    if (date)
    {
        date->vtable->addref(date);
        _ReadWriteBarrier();
    }
    return date;
}

__forceinline int AdjustYear(int year)
{
    if ((unsigned)year <= 99)
        return year + 1900;
    return year;
}

// Initializes the ActionScript Date receiver and returns its string
// representation.
// FUNCTION: 0x009C2D20
void FUN_009C2D20(GASFnCall *args)
{
    GASDate *date;
    if (args->object && args->object->vf2() == 0x22)
    {
        date = Retain(static_cast<GASDate *>(args->object));
    }
    else
    {
        void *storage = GMemory::Alloc(sizeof(GASDate));
        GASDate *fresh;
        if (storage)
        {
            static_cast<unsigned *>(storage)[1] = 0x56471e89;
            static_cast<unsigned *>(storage)[2] = 0x9fe1234a;
            fresh = new (storage) GASDate(args->env);
        }
        else
        {
            fresh = 0;
        }
        _ReadWriteBarrier();
        date = fresh;
    }

    if (args->count == 1)
    {
        date->FUN_009C0E00((__int64)args->FUN_00983430(0)->FUN_00983A20(args->env));
    }
    else if (args->count >= 2)
    {
        int year = AdjustYear((int)args->FUN_00983430(0)->FUN_00983A20(args->env));
        int milliseconds;
        int days = FUN_009C0C50(year);
        milliseconds = 0;
        int month = (int)args->FUN_00983430(1)->FUN_00983A20(args->env);
        if (month == 0)
            milliseconds = month;
        else
            days += DAT_00B53614[FUN_009C0C00(year)][month];

        if (args->count >= 3)
            days += (int)args->FUN_00983430(2)->FUN_00983A20(args->env) - 1;
        if (args->count >= 4)
            milliseconds = (int)args->FUN_00983430(3)->FUN_00983A20(args->env) * 3600000;
        if (args->count >= 5)
            milliseconds += (int)args->FUN_00983430(4)->FUN_00983A20(args->env) * 60000;
        if (args->count >= 6)
            milliseconds += (int)args->FUN_00983430(5)->FUN_00983A20(args->env) * 1000;
        if (args->count >= 7)
            milliseconds += (int)args->FUN_00983430(6)->FUN_00983A20(args->env);

        date->dayOfYear = days - FUN_009C0C50(year);
        date->year = year;
        date->millisecondsOfDay = milliseconds;
        date->localTime = (__int64)days * 86400000 + milliseconds;
        date->FUN_009C0D50();
        date->FUN_009C0E00(date->utcTime);
    }
    else
    {
        __timeb64 now;
        _ftime64_s(&now);
        TIME_ZONE_INFORMATION zone;
        DWORD zoneId = GetTimeZoneInformation(&zone);
        LONG bias = zone.Bias;
        if (zoneId == TIME_ZONE_ID_STANDARD)
            bias += zone.StandardBias;
        else if (zoneId == TIME_ZONE_ID_DAYLIGHT)
            bias += zone.DaylightBias;
        date->timezoneOffset = bias * -60000;
        date->FUN_009C0E00(now.time * 1000 + now.millitm);
    }

    args->result->FUN_00984200(date);
    RefObj *temporary;
    RefObj **string = args->result->FUN_00983980(&temporary, args->env, -1);
    GASValue *result = args->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 5;
    result->value = *string;
    ++result->value->refs;

    RefObj *ref = temporary;
    int *refs = &ref->refs;
    --*refs;
    _ReadWriteBarrier();
    if (*refs == 0)
        ref->FUN_009802B0();
    if (date)
        date->vtable->release(date, 0);
}
