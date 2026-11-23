// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxDate.h"

#ifndef GFC_NO_FXPLAYER_AS_DATE

#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
#include <sys/timeb.h>
# if defined(GFC_OS_WIN32)
#include <windows.h>
# endif
#elif defined(GFC_OS_WINCE)
#include <windows.h>
#elif defined(GFC_OS_PS3)
#include <cell/rtc.h>
#elif defined(GFC_OS_PS2)
#include <sifdev.h>
#elif defined(GFC_OS_PSP)
#include <rtcsvc.h>
#elif defined(GFC_OS_WII)
#include <revolution/os.h>
#elif defined(GFC_CC_RENESAS) && defined(DMP_SDK)
#include <dk_time.h>
#else
#include <sys/time.h>
#endif

GASDate::GASDate(GASEnvironment* envArg)
{
    commonInit(envArg);
}

GASDate::GASDate(GASEnvironment* envArg, SInt64 valArg)
{
    SetDate(valArg);
    commonInit(envArg);
}

void GASDate::commonInit (GASEnvironment* envArg)
{
    Set__proto__(envArg->GetSC(), envArg->GetPrototype(GASBuiltin_Date));
}

const char* GASDate::GetTextValue(GASEnvironment*) const
{
    return "Date";
}

// FUNCTION: 0x009C0C00
static inline bool IsLeapYear(SInt yArg)
{
    return 0 == (yArg % 4) && ((yArg % 100) || 0 == (yArg % 400));
}

// FUNCTION: 0x009C0C50
static inline SInt StartOfYear (SInt yArg)
{
    yArg -= 1970;
    return 365 * yArg + ((yArg+1) / 4) - ((yArg+69) / 100) + ((yArg+369) / 400);
}

// FUNCTION: 0x009C0CA0
void GASDate::UpdateLocal()
{
    LTime = Time + LocalOffset;
    LDate = Date + LocalOffset;
    LJDate = JDate;
    LYear = Year;
    if (LTime >= 86400000 || LTime < 0)
    {
        SInt ddVar = ((LTime + 864000000) / 86400000) - 10;
        LJDate += ddVar;
        LTime -= ddVar * 86400000;
        if (LJDate >= (IsLeapYear(LYear) ? 366 : 365))
        {
            LJDate -= IsLeapYear(LYear) ? 366 : 365;
            LYear++;
        }
        else if (LJDate < 0)
        {
            LYear--;
            LJDate += IsLeapYear(LYear) ? 366 : 365;
        }
    }
}

// FUNCTION: 0x009C0D50
void GASDate::UpdateGMT()
{
    Time = LTime - LocalOffset;
    Date = LDate - LocalOffset;
    JDate = LJDate;
    Year = LYear;
    if (Time >= 86400000 || Time < 0)
    {
        SInt ddVar = ((Time + 864000000) / 86400000) - 10;
        JDate += ddVar;
        Time -= ddVar * 86400000;
        if (JDate >= (IsLeapYear(Year) ? 366 : 365))
        {
            JDate -= IsLeapYear(Year) ? 366 : 365;
            Year++;
        }
        else if (JDate < 0)
        {
            Year--;
            JDate += IsLeapYear(Year);
        }
    }
}

// FUNCTION: 0x009C0E00
void GASDate::SetDate(SInt64 valArg)
{
    SInt64 daysVar = valArg / 86400000;
    Time = SInt32(valArg % 86400000);
    SInt64 qcentsVar = daysVar / (400 * 365 + 97);
    SInt64 qcdaysVar = daysVar % (400 * 365 + 97);
    Year = 1970 + SInt32(qcentsVar * 400);
    while (qcdaysVar >= (IsLeapYear(Year) ? 366 : 365))
    {
        qcdaysVar -= IsLeapYear(Year) ? 366 : 365;
        Year++;
    }
    JDate = SInt(qcdaysVar);
    Date = valArg;
    UpdateLocal();
}

void GASDateProto::DateGetTimezoneOffset(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber(-pThisVar->LocalOffset / 60000) );
}

static const int months[2][12] = {{31,59,90,120,151,181,212,243,273,304,334,365},
    {31,60,91,121,152,182,213,244,274,305,335,366}};

void GASDateProto::DateGetMonth(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->LJDate < months[IsLeapYear(pThisVar->LYear)][iVar])
    {
        fnArg.Result->SetNumber( GASNumber(iVar) );
        return;
    }
    fnArg.Result->SetNumber(-1);
}

void GASDateProto::DateGetDate(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (pThisVar->LJDate < months[IsLeapYear(pThisVar->LYear)][0])
    {
        fnArg.Result->SetNumber( GASNumber(1 + pThisVar->LJDate) );
        return;
    }

    for (int iVar = 1; iVar < 12; iVar++)
    if (pThisVar->LJDate < months[IsLeapYear(pThisVar->LYear)][iVar])
    {
        fnArg.Result->SetNumber( GASNumber(1 + pThisVar->LJDate - months[IsLeapYear(pThisVar->LYear)][iVar-1]) );
        return;
    }
    fnArg.Result->SetNumber(-1);
}

void GASDateProto::DateGetDay(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber((4 + SInt(pThisVar->LDate / 86400000)) % 7) );
}

void GASDateProto::DateGetTime(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber((GASNumber)pThisVar->Date);
}

void GASDateProto::DateGetHours(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber(pThisVar->LTime / 3600000) );
}

void GASDateProto::DateGetMinutes(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber((pThisVar->LTime % 3600000) / 60000) );
}

void GASDateProto::DateGetSeconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber((pThisVar->LTime % 60000) / 1000) );
}

void GASDateProto::DateGetMilliseconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber(pThisVar->LTime % 1000) );
}

void GASDateProto::DateGetYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber(pThisVar->LYear - 1900) );
}

void GASDateProto::DateGetFullYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber( GASNumber(pThisVar->LYear) );
}

void GASDateProto::DateSetYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    if (newValVar < 100 && newValVar >= 0)
    newValVar += 1900;
    if (pThisVar->LJDate >= 60)
    pThisVar->LJDate += IsLeapYear(newValVar) - IsLeapYear(pThisVar->LYear);
    pThisVar->LDate = SInt64(pThisVar->LTime) + SInt64(StartOfYear(newValVar) + pThisVar->LJDate) * SInt64(86400000);
    pThisVar->LYear = newValVar;
    pThisVar->UpdateGMT();
}

void GASDateProto::DateSetFullYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    if (pThisVar->LJDate >= 60)
    pThisVar->LJDate += IsLeapYear(newValVar) - IsLeapYear(pThisVar->LYear);
    pThisVar->LDate = SInt64(pThisVar->LTime) + SInt64(StartOfYear(newValVar) + pThisVar->LJDate) * SInt64(86400000);
    pThisVar->LYear = newValVar;
    pThisVar->UpdateGMT();
}

void GASDateProto::DateSetMonth(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->LJDate < months[IsLeapYear(pThisVar->LYear)][iVar])
    {
        int dVar = months[IsLeapYear(pThisVar->LYear)][newValVar] - months[IsLeapYear(pThisVar->LYear)][iVar];
        pThisVar->LJDate += dVar;
        pThisVar->LDate += SInt64(dVar) * SInt64(86400000);
        pThisVar->UpdateGMT();
        return;
    }
}

void GASDateProto::DateSetDate(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->LJDate < months[IsLeapYear(pThisVar->LYear)][iVar])
    {
        int dVar = newValVar - (pThisVar->LJDate - (iVar ? months[IsLeapYear(pThisVar->LYear)][iVar-1] : 0)) - 1;
        pThisVar->LJDate += dVar;
        pThisVar->LDate += SInt64(dVar) * SInt64(86400000);
        pThisVar->UpdateGMT();
        return;
    }
}

void GASDateProto::DateSetTime(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    pThisVar->SetDate((SInt64) fnArg.Arg(0).ToNumber(fnArg.Env));
}

void GASDateProto::DateSetHours(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = (newValVar - pThisVar->LTime / 3600000) * 3600000;
    pThisVar->LDate += dVar;
    pThisVar->LTime += dVar;
    pThisVar->UpdateGMT();
}

void GASDateProto::DateSetMinutes(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = (newValVar - ((pThisVar->LTime % 3600000) / 60000)) * 60000;
    pThisVar->LDate += dVar;
    pThisVar->LTime += dVar;
    pThisVar->UpdateGMT();
}

void GASDateProto::DateSetSeconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = (newValVar - ((pThisVar->LTime % 60000) / 1000)) * 1000;
    pThisVar->LDate += dVar;
    pThisVar->LTime += dVar;
    pThisVar->UpdateGMT();
}

void GASDateProto::DateSetMilliseconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = newValVar - (pThisVar->LTime % 1000);
    pThisVar->LDate += dVar;
    pThisVar->LTime += dVar;
    pThisVar->UpdateGMT();
}

void GASDateProto::DateGetUTCMonth(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->JDate < months[IsLeapYear(pThisVar->Year)][iVar])
    {
        fnArg.Result->SetNumber(GASNumber(iVar));
        return;
    }
    fnArg.Result->SetNumber(-1);
}

void GASDateProto::DateGetUTCDate(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (pThisVar->JDate < months[IsLeapYear(pThisVar->Year)][0])
    {
        fnArg.Result->SetNumber(GASNumber(1 + pThisVar->JDate));
        return;
    }

    for (int iVar = 1; iVar < 12; iVar++)
    if (pThisVar->JDate < months[IsLeapYear(pThisVar->Year)][iVar])
    {
        fnArg.Result->SetNumber(GASNumber(1 + pThisVar->JDate - months[IsLeapYear(pThisVar->Year)][iVar-1]));
        return;
    }
    fnArg.Result->SetNumber(-1);
}

void GASDateProto::DateGetUTCDay(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber((4 + SInt(pThisVar->Date / 86400000)) % 7));
}

void GASDateProto::DateGetUTCHours(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber(pThisVar->Time / 3600000));
}

void GASDateProto::DateGetUTCMinutes(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber((pThisVar->Time % 3600000) / 60000));
}

void GASDateProto::DateGetUTCSeconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber((pThisVar->Time % 60000) / 1000));
}

void GASDateProto::DateGetUTCMilliseconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber(pThisVar->Time % 1000));
}

void GASDateProto::DateGetUTCYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber(pThisVar->Year - 1900));
}

void GASDateProto::DateGetUTCFullYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber(GASNumber(pThisVar->Year));
}

void GASDateProto::DateSetUTCYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    if (newValVar < 100 && newValVar >= 0)
    newValVar += 1900;
    if (pThisVar->JDate >= 60)
    pThisVar->JDate += IsLeapYear(newValVar) - IsLeapYear(pThisVar->Year);
    pThisVar->Date = SInt64(pThisVar->Time) + SInt64(StartOfYear(newValVar) + pThisVar->JDate) * SInt64(86400000);
    pThisVar->Year = newValVar;
    pThisVar->UpdateLocal();
}

void GASDateProto::DateSetUTCFullYear(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    if (pThisVar->JDate >= 60)
    pThisVar->JDate += IsLeapYear(newValVar) - IsLeapYear(pThisVar->Year);
    pThisVar->Date = SInt64(pThisVar->Time) + SInt64(StartOfYear(newValVar) + pThisVar->JDate) * SInt64(86400000);
    pThisVar->Year = newValVar;
    pThisVar->UpdateLocal();
}

void GASDateProto::DateSetUTCMonth(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->JDate < months[IsLeapYear(pThisVar->Year)][iVar])
    {
        int dVar = months[IsLeapYear(pThisVar->Year)][newValVar] - months[IsLeapYear(pThisVar->Year)][iVar];
        pThisVar->JDate += dVar;
        pThisVar->Date += SInt64(dVar) * SInt64(86400000);
        pThisVar->UpdateLocal();
        return;
    }
}

void GASDateProto::DateSetUTCDate(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->JDate < months[IsLeapYear(pThisVar->Year)][iVar])
    {
        int dVar = newValVar - (pThisVar->JDate - (iVar ? months[IsLeapYear(pThisVar->Year)][iVar-1] : 0)) - 1;
        pThisVar->JDate += dVar;
        pThisVar->Date += SInt64(dVar) * SInt64(86400000);
        pThisVar->UpdateLocal();
        return;
    }
}
void GASDateProto::DateSetUTCHours(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = (newValVar - pThisVar->Time / 3600000) * 3600000;
    pThisVar->Date += dVar;
    pThisVar->Time += dVar;
    pThisVar->UpdateLocal();
}

void GASDateProto::DateSetUTCMinutes(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = (newValVar - ((pThisVar->Time % 3600000) / 60000)) * 60000;
    pThisVar->Date += dVar;
    pThisVar->Time += dVar;
    pThisVar->UpdateLocal();
}

void GASDateProto::DateSetUTCSeconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = (newValVar - ((pThisVar->Time % 60000) / 1000)) * 1000;
    pThisVar->Date += dVar;
    pThisVar->Time += dVar;
    pThisVar->UpdateLocal();
}

void GASDateProto::DateSetUTCMilliseconds(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    if (fnArg.NArgs < 1)
    return;
    int newValVar = (int) fnArg.Arg(0).ToNumber(fnArg.Env);
    int dVar = newValVar - (pThisVar->Time % 1000);
    pThisVar->Date += dVar;
    pThisVar->Time += dVar;
    pThisVar->UpdateLocal();
}

static const char *daynames[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
static const char *monthnames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

void GASDateProto::DateToString(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);
    SInt monthVar=0, dayVar=0;

    for (int iVar = 0; iVar < 12; iVar++)
    if (pThisVar->LJDate < months[IsLeapYear(pThisVar->LYear)][iVar])
    {
        monthVar = iVar;
        dayVar = 1 + pThisVar->LJDate - (iVar ? months[IsLeapYear(pThisVar->LYear)][iVar-1] : 0);
        break;
    }

    char outVar[128];
    gfc_sprintf(outVar, sizeof(outVar),
    "%s %s %2d %02d:%02d:%02d GMT%+03d%02d %d", daynames[(4 + pThisVar->LDate / 86400000) % 7], monthnames[monthVar], dayVar,
    pThisVar->LTime / 3600000, (pThisVar->LTime % 3600000) / 60000, (pThisVar->LTime % 60000) / 1000,
    pThisVar->LocalOffset / 3600000, (pThisVar->LocalOffset % 3600000) / 60000, pThisVar->LYear);

    fnArg.Result->SetString(fnArg.Env->CreateString(outVar));
}

void GASDateProto::DateValueOf(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Date, "Date");
    GASDate* pThisVar = (GASDate*) fnArg.ThisPtr;
    GASSERT(pThisVar);

    fnArg.Result->SetNumber((GASNumber)pThisVar->Date);
}

static const GASNameFunction GAS_DateFunctionTable[] =
{
    { "getDate", &GASDateProto::DateGetDate },
    { "getDay", &GASDateProto::DateGetDay },
    { "getFullYear", &GASDateProto::DateGetFullYear },
    { "getHours", &GASDateProto::DateGetHours },
    { "getMilliseconds", &GASDateProto::DateGetMilliseconds },
    { "getMinutes", &GASDateProto::DateGetMinutes },
    { "getMonth", &GASDateProto::DateGetMonth },
    { "getSeconds", &GASDateProto::DateGetSeconds },
    { "getTime", &GASDateProto::DateGetTime },
    { "getTimezoneOffset", &GASDateProto::DateGetTimezoneOffset },
    { "getYear", &GASDateProto::DateGetYear },
    { "getUTCDate", &GASDateProto::DateGetUTCDate },
    { "getUTCDay", &GASDateProto::DateGetUTCDay },
    { "getUTCFullYear", &GASDateProto::DateGetUTCFullYear },
    { "getUTCHours", &GASDateProto::DateGetUTCHours },
    { "getUTCMilliseconds", &GASDateProto::DateGetUTCMilliseconds },
    { "getUTCMinutes", &GASDateProto::DateGetUTCMinutes },
    { "getUTCMonth", &GASDateProto::DateGetUTCMonth },
    { "getUTCSeconds", &GASDateProto::DateGetUTCSeconds },
    { "getUTCYear", &GASDateProto::DateGetUTCYear },

    { "setDate", &GASDateProto::DateSetDate },
    { "setFullYear", &GASDateProto::DateSetFullYear },
    { "setHours", &GASDateProto::DateSetHours },
    { "setMilliseconds", &GASDateProto::DateSetMilliseconds },
    { "setMinutes", &GASDateProto::DateSetMinutes },
    { "setMonth", &GASDateProto::DateSetMonth },
    { "setSeconds", &GASDateProto::DateSetSeconds },
    { "setTime", &GASDateProto::DateSetTime },
    { "setYear", &GASDateProto::DateSetYear },
    { "setUTCDate", &GASDateProto::DateSetUTCDate },
    { "setUTCFullYear", &GASDateProto::DateSetUTCFullYear },
    { "setUTCHours", &GASDateProto::DateSetUTCHours },
    { "setUTCMilliseconds", &GASDateProto::DateSetUTCMilliseconds },
    { "setUTCMinutes", &GASDateProto::DateSetUTCMinutes },
    { "setUTCSeconds", &GASDateProto::DateSetUTCSeconds },
    { "setUTCMonth", &GASDateProto::DateSetUTCMonth },
    { "setUTCYear", &GASDateProto::DateSetUTCYear },

    { "toString", &GASDateProto::DateToString },
    { "valueOf", &GASDateProto::DateValueOf },
    { 0, 0 }
};

GASDateProto::GASDateProto(GASStringContext *scArg, GASObject* prototypeArg, const GASFunctionRef& constructorArg)
: GASPrototype<GASDate>(scArg, prototypeArg, constructorArg)
{
    InitFunctionMembers(scArg, GAS_DateFunctionTable, prototypeArg);
}

const GASNameFunction GASDateCtorFunction::StaticFunctionTable[] =
{
    { "UTC", &GASDateCtorFunction::DateUTC },
    { 0, 0 }
};

GASDateCtorFunction::GASDateCtorFunction(GASStringContext *scArg) : GASFunctionObject(GlobalCtor)
{
    for(int iVar = 0; StaticFunctionTable[iVar].Name; iVar++)
    {
        SetConstMemberRaw(scArg, StaticFunctionTable[iVar].Name, GASValue (StaticFunctionTable[iVar].Function),
        GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum);
    }
}

// FUNCTION: 0x009C2A70
void GASDateCtorFunction::DateUTC (const GASFnCall& fnArg)
{
    if (fnArg.NArgs >= 2)
    {
        SInt iVar = (SInt)fnArg.Arg(0).ToNumber(fnArg.Env);
        SInt yVar = iVar > 99 || iVar < 0 ? iVar : 1900 + iVar;
        GASNumber daysVar = GASNumber(StartOfYear(yVar));
        GASNumber msVar = 0;
        iVar = (SInt)fnArg.Arg(1).ToNumber(fnArg.Env);
        if (iVar)
        daysVar += months[IsLeapYear(yVar)][iVar-1];
        if (fnArg.NArgs >= 3)
        daysVar += (SInt)fnArg.Arg(2).ToNumber(fnArg.Env)-1;

        if (fnArg.NArgs >= 4)
        msVar += fnArg.Arg(3).ToNumber(fnArg.Env) * 3600000;
        if (fnArg.NArgs >= 5)
        msVar += fnArg.Arg(4).ToNumber(fnArg.Env) * 60000;
        if (fnArg.NArgs >= 6)
        msVar += fnArg.Arg(5).ToNumber(fnArg.Env) * 1000;
        if (fnArg.NArgs >= 7)
        msVar += fnArg.Arg(6).ToNumber(fnArg.Env);

        fnArg.Result->SetNumber(msVar + daysVar * 86400000);
    }
    else
    fnArg.Result->SetNumber(0);
}

void GASDateCtorFunction::GlobalCtor(const GASFnCall& fnArg)
{
    GPtr<GASDate> dateObjVar = *new GASDate(fnArg.Env);
    fnArg.Result->SetAsObject(dateObjVar.GetPtr());

    if (fnArg.NArgs == 1)
    dateObjVar->SetDate((SInt64)fnArg.Arg(0).ToNumber(fnArg.Env));
    else if (fnArg.NArgs >= 2)
    {
        SInt iVar = (SInt)fnArg.Arg(0).ToNumber(fnArg.Env);
        SInt yVar = iVar > 99 || iVar < 0 ? iVar : 1900 + iVar;
        SInt32 daysVar = StartOfYear(yVar), msVar = 0;
        iVar = (SInt)fnArg.Arg(1).ToNumber(fnArg.Env);
        if (iVar)
        daysVar += months[IsLeapYear(yVar)][iVar-1];
        if (fnArg.NArgs >= 3)
        daysVar += (SInt)fnArg.Arg(2).ToNumber(fnArg.Env)-1;

        if (fnArg.NArgs >= 4)
        msVar += (SInt)fnArg.Arg(3).ToNumber(fnArg.Env) * 3600000;
        if (fnArg.NArgs >= 5)
        msVar += (SInt)fnArg.Arg(4).ToNumber(fnArg.Env) * 60000;
        if (fnArg.NArgs >= 6)
        msVar += (SInt)fnArg.Arg(5).ToNumber(fnArg.Env) * 1000;
        if (fnArg.NArgs >= 7)
        msVar += (SInt)fnArg.Arg(6).ToNumber(fnArg.Env);

        dateObjVar->LJDate = daysVar - StartOfYear(yVar);
        dateObjVar->LYear = yVar;
        dateObjVar->LTime = msVar;
        dateObjVar->LDate = SInt64(daysVar) * SInt64(86400000) + msVar;
        dateObjVar->UpdateGMT();
        dateObjVar->SetDate(dateObjVar->Date);
    }
    else
    {
#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
        struct timeb tVar;
        ftime(&tVar);
        TIME_ZONE_INFORMATION tzVar;
        DWORD rVar = GetTimeZoneInformation(&tzVar);
        long biasVar = tzVar.Bias;
        if( rVar == TIME_ZONE_ID_STANDARD )
        {
            biasVar += tzVar.StandardBias;
        }
        else if( rVar == TIME_ZONE_ID_DAYLIGHT)
        {
            biasVar += tzVar.DaylightBias;
        }

        dateObjVar->LocalOffset = -60000 * biasVar;
        dateObjVar->SetDate(SInt64(tVar.time) * 1000 + tVar.millitm);
#elif defined(GFC_OS_WINCE)
        TIME_ZONE_INFORMATION tzVar;
        GetTimeZoneInformation(&tzVar);
        dateObjVar->LocalOffset = -60000 * tzVar.Bias;
        dateObjVar->SetDate(time(0));

#elif defined(GFC_OS_PS3)
        CellRtcTick tVar, localt;
        cellRtcGetCurrentTick(&tVar);
        cellRtcConvertUtcToLocalTime(&tVar, &localt);
        dateObjVar->LocalOffset = ((localt.tick/1000)-(tVar.tick/1000));
        dateObjVar->SetDate(SInt64(tVar.tick/1000 - 62135596800000ull));

#elif defined(GFC_OS_PS2)
        unsigned char tVar[8];
        sceDevctl("cdrom0:", CDIOC_READCLOCK, NULL, 0, tVar, 8);

        SInt yVar = 2000 + (tVar[7]&0xf) + 10*((tVar[7]>>4)&0xf);
        SInt32 daysVar = StartOfYear(yVar), msVar = 0;
        SInt iVar = (tVar[6]&0xf) + 10*((tVar[6]>>4)&0xf);
        if (iVar > 1)
        daysVar += months[IsLeapYear(yVar)][iVar-2];

        daysVar += (tVar[5]&0xf) + 10*((tVar[5]>>4)&0xf) - 1;
        msVar += ((tVar[3]&0xf) + 10*((tVar[3]>>4)&0xf)) * 3600000;
        msVar += ((tVar[2]&0xf) + 10*((tVar[2]>>4)&0xf)) * 60000;
        msVar += ((tVar[1]&0xf) + 10*((tVar[1]>>4)&0xf)) * 1000;

        dateObjVar->LocalOffset = 0;
        dateObjVar->LJDate = daysVar - StartOfYear(yVar);
        dateObjVar->LYear = yVar;
        dateObjVar->LTime = msVar;
        dateObjVar->LDate = SInt64(daysVar) * SInt64(86400000) + msVar;
        dateObjVar->UpdateGMT();
        dateObjVar->SetDate(dateObjVar->Date);

#elif defined(GFC_OS_PSP)
        SceRtcTick tVar, localt;
        sceRtcGetCurrentTick(&tVar);
        sceRtcConvertUtcToLocalTime(&tVar, &localt);
        dateObjVar->LocalOffset = ((localt.tick/1000)-(tVar.tick/1000));
        dateObjVar->SetDate(SInt64(tVar.tick/1000 - 62135596800000ull));

#elif defined(GFC_OS_WII)
        SInt64 tVar = OSTicksToMilliseconds(OSGetTime());
        dateObjVar->LocalOffset = 0;
        dateObjVar->SetDate(tVar + 946684800000LL);

#elif defined(GFC_CC_RENESAS) && defined(DMP_SDK)
        dateObjVar->LocalOffset = 0;
        dateObjVar->SetDate(1000 * SInt64(dk_tm_getCurrentTime()));
#else
        struct timeval tv;
        struct timezone tzVar;
        gettimeofday(&tv, &tzVar);
        long biasVar = tzVar.tz_minuteswest - (tzVar.tz_dsttime ? 60 : 0);
        dateObjVar->LocalOffset = -60000 * biasVar;
        dateObjVar->SetDate(SInt64(tv.tv_sec) * 1000 + SInt64(tv.tv_usec/1000));
#endif
    }
}

#else

void GASDate_DummyFunction() {}

#endif
