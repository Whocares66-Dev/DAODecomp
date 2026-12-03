// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00431350.h"
#include "Fesl/ConnectionManagerImpl.h"
#include <time.h>
#include <string.h>
__int64 FUN_00420D40();
struct FeslTarget
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void Forward(int arg);
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    void FUN_00432510(int arg);
};

typedef void(__thiscall *Callback)(void *);
struct List;
struct FeslRegisteredService
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int GetKind();
    virtual void v10();
    virtual int Run();
};
struct Registry
{
    int unk00;
    FeslRegisteredService **items;
    void FUN_00433210(Callback callback);
};
struct FeslCompletionSink
{
    virtual void v0();
    virtual void Done(int a, int b);
};
struct Provider
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual List *GetList();
};
struct Globals
{
    char pad[0x48];
    Registry reg;
};
extern Provider *DAT_00C1DA08;
extern Globals *DAT_00C1DA20;

void __fastcall FUN_0041F5C0(List *list);
unsigned __fastcall FUN_00433250(Registry *self);
void __fastcall FUN_00442700(void *);

struct Sub
{
    void FUN_00433800();
    void FUN_00433890();
};
struct FeslSessionData
{
    Sub *a;
    Sub *b;
    Sub *c;
    Fesl::FeslUnknown_00431350 *d;
    char pad[0x92c - 0x10];
    void *buf;
    void FUN_00433A90();
};
struct FeslSessionOwner
{
    char pad[0x7c];
    FeslSessionData *holder;
};
struct FeslSessionClient
{
    void *unk0;
    FeslSessionOwner *owner;
    void FUN_00436800(int);
    void FUN_004362D0();
};
struct Obj1
{
    void FUN_00433800();
};
struct Obj2
{
    void FUN_00433890();
};

static __forceinline void CopyText(char *destination, const char *source, size_t size)
{
    if (!source)
        *destination = 0;
    else
        strncpy(destination, source, size);
}

// FUNCTION: 0x00431350
Fesl::FeslUnknown_00431350::FeslUnknown_00431350()
{
    flag33C = 0;
    flag33D = 0;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    unk338 = 1;
}

// FUNCTION: 0x004313C0
Fesl::FeslUnknown_00431350::FeslUnknown_00431350(const char *newName, const char *newPassword,
                                                 const FeslDate *newBirthDate, const char *newText128,
                                                 const char *newCountry, const char *newTextA0, char newFlag33C,
                                                 char newFlag33D)
{
    flag33C = newFlag33C;
    flag33D = newFlag33D;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    if (newName)
        strncpy(name, newName, sizeof(name));
    if (newPassword)
        strncpy(password, newPassword, sizeof(password));
    if (newTextA0)
        strncpy(textA0, newTextA0, sizeof(textA0));
    if (newCountry)
        strncpy(country, newCountry, sizeof(country));
    if (newBirthDate)
        birthDate = *newBirthDate;
    if (newText128)
        strncpy(text128, newText128, sizeof(text128));
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    unk338 = 1;
}

// FUNCTION: 0x004314E0
Fesl::FeslUnknown_00431350::~FeslUnknown_00431350()
{
}

// FUNCTION: 0x004314F0
Fesl::FeslUnknown_00431350 &Fesl::FeslUnknown_00431350::operator=(const FeslUnknown_00431350 &other)
{
    CopyText(name, other.name, sizeof(name));
    CopyText(password, other.password, sizeof(password));
    CopyText(textA0, other.textA0, sizeof(textA0));
    CopyText(country, other.country, sizeof(country));
    CopyText(language, other.language, sizeof(language));
    birthDate.SetDate(other.birthDate.month, other.birthDate.day, other.birthDate.year);
    CopyText(text128, other.text128, sizeof(text128));
    flag33C = other.flag33C;
    flag33D = other.flag33D;
    CopyText(text150, other.text150, sizeof(text150));
    CopyText(text183, other.text183, sizeof(text183));
    CopyText(text1B6, other.text1B6, sizeof(text1B6));
    CopyText(text236, other.text236, sizeof(text236));
    CopyText(text2B6, other.text2B6, sizeof(text2B6));
    CopyText(text2F6, other.text2F6, sizeof(text2F6));
    unk338 = other.unk338;
    return *this;
}

// FUNCTION: 0x004316E0
void Fesl::FeslUnknown_00431350::SetLanguage(const char *text)
{
    CopyText(language, text, sizeof(language));
}

// FUNCTION: 0x00431880
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetServerTime()
{
    __int64 now = FUN_00420D40();
    serverTime.FUN_0041DB20(serverTimeOffset + now);
    return &serverTime;
}

// FUNCTION: 0x004318B0
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetLocalServerTime()
{
    __time64_t now = _time64(0);
    tm utc = *_gmtime64(&now);
    __time64_t local = _mktime64(&utc);
    int offset = (int)_difftime64(local, now);
    __int64 result = serverTimeOffset - offset + now;
    if (utc.tm_isdst)
        result += 3600;
    localServerTime.FUN_0041DB20(result);
    return &localServerTime;
}

// FUNCTION: 0x00431950
void Fesl::ConnectionManagerImpl::SetServerTime(FeslDateTime *time)
{
    FeslDateTime now;
    now.FUN_0041DB20(FUN_00420D40());
    serverTimeOffset = time->ToTime64() - now.ToTime64();
}

// FUNCTION: 0x004319A0
void Fesl::ConnectionManagerImpl::SetServerTimeFields(int month, int day, int year, int hour, int minute, int second)
{
    FeslDateTime date;
    date.FUN_0041D9F0(month, (signed char)day, (short)year, (unsigned char)hour, (unsigned char)minute,
                      (unsigned char)second);
    serverTimeOffset = date.ToTime64() - FUN_00420D40();
}

// From src/ThirdParty_Fesl/0x00432510_FUN_00432510.cpp
// Forwards the argument to virtual slot 15 of the inner object's target, if
// any.
// FUNCTION: 0x00432510
void FeslHolder::FUN_00432510(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}

// From src/ThirdParty_Fesl/0x00433370_FUN_00433370.cpp
// FUNCTION: 0x00433370
int __fastcall FUN_00433370(FeslCompletionSink *self)
{
    FUN_0041F5C0(DAT_00C1DA08->GetList());
    Registry *reg = &DAT_00C1DA20->reg;
    reg->FUN_00433210((Callback)FUN_00442700);
    for (unsigned i = 0; i < FUN_00433250(reg); ++i)
    {
        FeslRegisteredService *it = reg->items[i];
        if (it->GetKind() == 5)
            return it->Run();
    }
    self->Done(0, 0);
    return 0;
}

// From src/ThirdParty_Fesl/0x00433A90_FUN_00433A90.cpp
// FUNCTION: 0x00433A90
void FeslSessionData::FUN_00433A90()
{
    *d = Fesl::FeslUnknown_00431350();
    ((Obj1 *)((char *)a + 4))->FUN_00433800();
    ((Obj2 *)((char *)b + 4))->FUN_00433890();
    ((Obj2 *)((char *)c + 4))->FUN_00433890();
    if (buf != 0)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(buf, 0);
        buf = 0;
    }
    ((char *)this)[0x46c] = 0;
    ((char *)this)[0x86c] = 0;
}

// FUNCTION: 0x00436800
void FeslSessionClient::FUN_00436800(int)
{
    FeslSessionData *target = owner->holder;
    *target->d = Fesl::FeslUnknown_00431350();
    FUN_004362D0();
}
