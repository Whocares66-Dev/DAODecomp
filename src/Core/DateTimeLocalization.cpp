#include "PCH/CorePCH.h"
#include "DateTimeLocalization.h"

#include "CClientOptions.h"
#include "CRules.h"
#include "LocString.h"
#include <stdlib.h>
#include <time.h>
#include <windows.h>

extern CClientOptions *g_ClientOptions;
extern CRules *g_rules;

using ECBase::ECString;

static __forceinline void ReplaceAll(ECString &text, const ECString &from, const ECString &to)
{
    text.ReplaceAll(const_cast<ECString *>(&from), const_cast<ECString *>(&to));
}

// FUNCTION: 0x0061FBA0
bool __cdecl DateTimeLocalization::ReadColumnForTag(const ECString &tag, unsigned int columnHash, void *outString)
{
    bool found = false;
    GdaStore *store = 0;
    if (g_rules != 0)
    {
        store = g_rules->gdaStore;
    }
    if (store != 0)
    {
        C2DASource *table = store->FindTable(0xa2);
        if (table != 0)
        {
            int count = table->vf14();
            int row = 0;
            if (count > 0)
            {
                do
                {
                    {
                        ECString s;
                        table->GetStringByRowIndex(row, 0x2496775e, &s);
                        if (s == tag)
                        {
                            table->GetStringByRowIndex(row, columnHash, outString);
                            found = true;
                            break;
                        }
                    }
                    ++row;
                } while (row < count);
            }
        }
    }
    return found;
}

// FUNCTION: 0x0061FCC0
bool __cdecl DateTimeLocalization::ReadColumn(unsigned int columnHash, void *outString)
{
    ECString tag(L"");
    if (g_ClientOptions != 0)
    {
        tag = *g_ClientOptions->attr118.GetValueAddress();
    }
    bool ok = ReadColumnForTag(tag, columnHash, outString);
    if (!ok)
    {
        ok = ReadColumnForTag(L"en-us", columnHash, outString);
    }
    return ok;
}

// FUNCTION: 0x0061FDB0
void __cdecl DateTimeLocalization::FormatElapsedTime(int seconds, ECString *outString)
{
    int minutes = 0;
    int hours = 0;
    int secs = 0;
    if (seconds > 0)
    {
        minutes = seconds / 60;
        secs = seconds - minutes * 60;
        hours = minutes / 60;
        minutes += hours * -60;
    }
    DateTimeLocalization::ReadColumn(0x9c75fe7c, outString);
    ReplaceAll(*outString, L"[hh]", L"%d");
    ECString::Format(outString, outString->c_str(), hours);
    ReplaceAll(*outString, L"[mm]", L"%02d");
    ECString::Format(outString, outString->c_str(), minutes);
    ReplaceAll(*outString, L"[ss]", L"%02d");
    ECString::Format(outString, outString->c_str(), secs);
}

// FUNCTION: 0x0061FFE0
void __cdecl DateTimeLocalization::ApplyDateTimeFormat(unsigned long long time, ECString *formatInOut)
{
    const tm *t = _localtime64(reinterpret_cast<const __time64_t *>(&time));
    int year = t->tm_year + 1900;
    int hour = t->tm_hour;
    int day = t->tm_mday;
    int month = t->tm_mon;
    int minute = t->tm_min;
    ECString locale(L"");
    if (g_ClientOptions)
    {
        locale = *g_ClientOptions->attr118.GetValueAddress();
    }
    if (day == 1 && locale.EqualsNoCase(L"fr-fr"))
    {
        ReplaceAll(*formatInOut, L"[d]", L"%der");
    }
    ReplaceAll(*formatInOut, L"[d]", L"%d");
    ECString::Format(formatInOut, formatInOut->c_str(), day);
    ReplaceAll(*formatInOut, L"[dd]", L"%02d");
    ECString::Format(formatInOut, formatInOut->c_str(), day);
    ReplaceAll(*formatInOut, L"[mon]", L"%ls");
    {
        static const unsigned s_monthNameStringIds[] = {0x52433, 0x52434, 0x52435, 0x52436, 0x52437, 0x52438,
                                                        0x52439, 0x5243a, 0x5243b, 0x5243c, 0x5243d, 0x5243e};
        ECString::Format(formatInOut, formatInOut->c_str(), LocString(s_monthNameStringIds[month]).GetText()->c_str());
    }
    ReplaceAll(*formatInOut, L"[M]", L"%d");
    int monthNumber = month;
    ECString::Format(formatInOut, formatInOut->c_str(), monthNumber + 1);
    ReplaceAll(*formatInOut, L"[MM]", L"%02d");
    ECString::Format(formatInOut, formatInOut->c_str(), monthNumber + 1);
    ReplaceAll(*formatInOut, L"[yyyy]", L"%d");
    ECString::Format(formatInOut, formatInOut->c_str(), year);
    ReplaceAll(*formatInOut, L"[12h]", L"%d");
    int hour12;
    if (hour >= 13)
        hour12 = hour - 12;
    else if (hour == 0)
        hour12 = 12;
    else
        hour12 = hour;
    ECString::Format(formatInOut, formatInOut->c_str(), hour12);
    ReplaceAll(*formatInOut, L"[24h]", L"%d");
    ECString::Format(formatInOut, formatInOut->c_str(), hour);
    ReplaceAll(*formatInOut, L"[AM/PM]", L"%ls");
    {
        ECString::Format(formatInOut, formatInOut->c_str(),
                         LocString(hour >= 12 ? 0x52440 : 0x5243f).GetText()->c_str());
    }
    ReplaceAll(*formatInOut, L"[mm]", L"%02d");
    ECString::Format(formatInOut, formatInOut->c_str(), minute);
}

// FUNCTION: 0x00620680
bool __cdecl DateTimeLocalization::FormatNumber(ECString *number, ECString *out, int decimals)
{
    bool ok = true;
    struct
    {
        wchar_t a, b, c, d;
    } sep;
    ECString *outp = out;
    ECString localeIdText;
    unsigned long locale = 0;
    if (ReadColumn(0xa906972, &localeIdText))
    {
        locale = wcstoul(localeIdText.c_str(), 0, 0);
    }
    if (locale == 0)
    {
        locale = 0x400;
    }
    ECString thou;
    ECString dec;
    ReadColumn(0x2fca2941, &thou);
    ReadColumn(0xc10b603e, &dec);

    sep.a = 0;
    sep.b = 0;
    sep.c = 0;
    sep.d = 0;
    sep.a = *thou.c_str();
    sep.c = *dec.c_str();

    NUMBERFMTW fmt;
    memset(&fmt.LeadingZero, 0, sizeof(fmt) - sizeof(fmt.NumDigits));
    fmt.NumDigits = decimals;
    fmt.LeadingZero = 1;
    fmt.Grouping = 3;
    fmt.NegativeOrder = 1;
    fmt.lpThousandSep = &sep.a;
    fmt.lpDecimalSep = &sep.c;

    const wchar_t *lpValue = number->c_str();
    wchar_t buf[256];
    int n = GetNumberFormatW(locale, 0, lpValue, &fmt, buf, 0xff);
    if (n > 0)
    {
        outp->Assign(buf);
    }
    else
    {
        ok = false;
    }
    return ok;
}

// From src/Core/0x006208A0_DateTimeLocalization_FormatDate.cpp
// FUNCTION: 0x006208A0
void __cdecl DateTimeLocalization::FormatDate(unsigned long long time, void *outString)
{
    if (DateTimeLocalization::ReadColumn(0x10d9d04a, outString))
    {
        DateTimeLocalization::ApplyDateTimeFormat(time, static_cast<ECString *>(outString));
    }
}

// FUNCTION: 0x006208D0
void __cdecl DateTimeLocalization::FormatDateAndTime(unsigned long long time, void *outString)
{
    if (ReadColumn(0x658dcbbf, outString))
    {
        ApplyDateTimeFormat(time, static_cast<ECString *>(outString));
    }
}
