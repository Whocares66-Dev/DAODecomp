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

struct GFxObject
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    int unk04[8];
    int unk24;
};
struct Entry
{
    int unk00;
    GFxObject *unk04;
};
struct Values
{
    Entry *unk00;
    unsigned unk04;
    void FUN_0096A4B0(int);
    void FUN_009DB3F0();
};
// Releases each object and clears its link, then resets the array.
// From src/ThirdParty_Scaleform/0x009DB3F0_FUN_009DB3F0.cpp
// FUNCTION: 0x009DB3F0
void Values::FUN_009DB3F0()
{
    unsigned count = unk04;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *entry = &unk00[i];
        GFxObject *object = entry->unk04;
        if (object)
            object->v74();
        entry->unk04->unk24 = 0;
    }
    FUN_0096A4B0(0);
}
