// TOOLCHAIN: rtm
#include "DirtySDK/Util.h"
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include "dao_vc8_intrin.h"
#include <time.h>
#include "DirtySDK/Net.h"

namespace DirtySDK
{

extern const int g_daysInMonthTable[2][12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31,
                                              31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

const char *g_dirtySdkDayNames[8] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", 0};

const char *g_dirtySdkMonthNames[13] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul",
                                        "Aug", "Sep", "Oct", "Nov", "Dec", 0};

// FUNCTION: 0x0044B820
int ds_snzprintf(char *buffer, int count, const char *format, ...)
{
    if (--count < 0)
        return 0;
    int max = count;
    va_list args;
    va_start(args, format);
    int result = _vsnprintf(buffer, (size_t)max, format, args);
    va_end(args);
    if (result > max || result < 0)
        result = 0;
    buffer[result] = 0;
    return result;
}

// FUNCTION: 0x0044B860
char *ds_stristr(char *haystack, const char *needle)
{
    if (haystack && *haystack && needle && *needle)
    {
        int first = tolower(static_cast<unsigned char>(*needle));
        while (*haystack)
        {
            const char *p = needle;
            if (tolower(static_cast<unsigned char>(*haystack)) == first)
            {
                int offset = haystack - needle;
                for (++p;; ++p)
                {
                    if (!*p)
                        return haystack;
                    if (!p[offset])
                        break;
                    if (tolower(static_cast<unsigned char>(p[offset])) != tolower(static_cast<unsigned char>(*p)))
                        break;
                }
            }
            ++haystack;
        }
    }
    return 0;
}

// FUNCTION: 0x0044B900
int ds_stricmp(const char *str1, const char *str2)
{
    char c1;
    char c2;
    int diff;
    do
    {
        c1 = *str1++;
        if ((unsigned char)(c1 - 'A') <= 25)
            c1 ^= 0x20;
        c2 = *str2++;
        if ((unsigned char)(c2 - 'A') <= 25)
            c2 ^= 0x20;
        diff = c1 - c2;
    } while (c1 != 0 && diff == 0);
    return diff;
}

// FUNCTION: 0x0044B950
int ds_strnicmp(const char *a, const char *b, unsigned int count)
{
    if (!count)
        return 0;
    unsigned int i = 0;
    int diff;
    char c1, c2;
    do
    {
        c1 = *a++;
        if ((unsigned char)(c1 - 'A') <= 25)
            c1 ^= 0x20;
        c2 = *b++;
        if ((unsigned char)(c2 - 'A') <= 25)
            c2 ^= 0x20;
        diff = c1 - c2;
        ++i;
    } while (c1 && !diff && i < count);
    return diff;
}

// FUNCTION: 0x0044B9B0
char *ds_strnzcpy(char *dst, const char *src, size_t count)
{
    strncpy(dst, src, count);
    dst[count - 1] = '\0';
    return dst;
}

// FUNCTION: 0x0044B9E0
int ds_strsubzcpy(char *destination, int size, const char *source, int count)
{
    char *dst = destination;
    const char *src = source;
    int i = 0;
    --size;
    if (size >= 0)
    {
        for (; i < count; ++i)
        {
            if (i >= size || src[i] == 0)
                break;
            dst[i] = src[i];
        }
        dst[i] = 0;
    }
    return i;
}

// FUNCTION: 0x0044BA30
int ds_strnzcat(char *dest, const char *src, int size)
{
    int index = 0;
    --size;
    if (size >= 0)
    {
        if (size > 0)
            do
            {
                if (!dest[index])
                    break;
                ++index;
            } while (index < size);
        _ReadWriteBarrier();
        if (index < size)
            do
            {
                if (!*src)
                    break;
                dest[index++] = *src++;
            } while (index < size);
        dest[index] = 0;
    }
    return index;
}

// FUNCTION: 0x0044BA80
tm *ds_secstotime(tm *out, unsigned secs)
{
    int days = secs / 86400;
    int rem = secs % 86400;
    out->tm_sec = rem % 60;
    rem /= 60;
    out->tm_min = rem % 60;
    out->tm_hour = rem / 60;
    int year = 1970;
    int yearDays;
    for (;;)
    {
        yearDays = ((year & 3) == 0 && (year % 100 || !(year % 400))) ? 366 : 365;
        if (days < yearDays)
            break;
        int next = year + days / 366;
        if (next == year)
            ++next;
        days += (year - next) * 365 + (year - 1) / 400 - (next - 1) / 400 - (year - 1) / 100 + (next - 1) / 100 +
                (year - 1) / 4 - (next - 1) / 4;
        year = next;
    }
    out->tm_year = year - 1900;
    const int *month = g_daysInMonthTable[yearDays & 1];
    out->tm_yday = days;
    out->tm_mon = 0;
    int monthDays = *month;
    while (days >= monthDays)
    {
        ++out->tm_mon;
        ++month;
        days -= monthDays;
        monthDays = *month;
    }
    out->tm_mday = days + 1;
    out->tm_isdst = 0;
    return out;
}

// FUNCTION: 0x0044BC30
unsigned int ds_timetosecs(const tm *t)
{
    unsigned int low = 0, high = 0xffffffff, mid;
    int diff;
    tm result;
    do
    {
        mid = (high & low & 1) + (high >> 1) + (low >> 1);
        ds_secstotime(&result, mid);
        if ((diff = result.tm_year - t->tm_year) == 0 && (diff = result.tm_mon - t->tm_mon) == 0 &&
            (diff = result.tm_mday - t->tm_mday) == 0 && (diff = result.tm_hour - t->tm_hour) == 0 &&
            (diff = result.tm_min - t->tm_min) == 0 && (diff = result.tm_sec - t->tm_sec) == 0)
            break;
        if (low == high)
            break;
        if (diff > 0)
            high = mid - 1;
        else
            low = mid + 1;
    } while (low <= high);
    return diff == 0 ? mid : 0;
}

// FUNCTION: 0x0044BCC0
unsigned int ds_strtotime(const char *p)
{
    tm t;
    memset(&t, -1, sizeof(t));
    while (*p && *p <= ' ')
        ++p;
    int i;
    for (i = 0; g_dirtySdkDayNames[i]; ++i)
    {
        const char *s = g_dirtySdkDayNames[i];
        if (p[0] == s[0] && p[1] == s[1] && p[2] == s[2])
        {
            t.tm_wday = i;
            while (*p != ',' && *p != ' ' && *p)
                ++p;
            while (*p == ',' || *p == ' ')
                ++p;
            break;
        }
    }
    if (*p < '0' || *p > '9')
    {
        i = 0;
        const char *s = g_dirtySdkMonthNames[0];
        if (g_dirtySdkMonthNames[0])
            do
            {
                if (p[0] == s[0] && p[1] == s[1] && p[2] == s[2])
                {
                    t.tm_mon = i;
                    while (*p && (*p < '0' || *p > '9'))
                        ++p;
                    int n = 0;
                    while (*p >= '0' && *p <= '9')
                    {
                        n = n * 10 + (*p & 15);
                        ++p;
                    }
                    if (n > 0)
                        t.tm_mday = n;
                    break;
                }
            } while ((s = g_dirtySdkMonthNames[++i]) != 0);
    }
    if (t.tm_mon < 0 && *p >= '0' && *p <= '9' && (p[1] > '@' || p[2] > '@' || p[3] > '@'))
    {
        int n = 0;
        while (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        t.tm_mday = n;
        while (*p < '@')
            ++p;
        i = 0;
        const char *s = g_dirtySdkMonthNames[0];
        if (g_dirtySdkMonthNames[0])
            do
            {
                if (p[0] == s[0] && p[1] == s[1] && p[2] == s[2])
                {
                    t.tm_mon = i;
                    while (*p && *p != ' ')
                        ++p;
                    break;
                }
            } while ((s = g_dirtySdkMonthNames[++i]) != 0);
    }
    if (*p >= '0' && *p <= '9' && t.tm_mon < 0)
    {
        int n = 0;
        while (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        t.tm_mon = n - 1;
        if (*p)
            ++p;
        n = 0;
        while (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        t.tm_mday = n;
        if (*p)
            ++p;
    }
    while (*p && (*p < '0' || *p > '9'))
        ++p;
    if (*p >= '0' && *p <= '9' && p[1] != ':' && p[2] != ':')
    {
        int n = 0;
        while (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        if (n <= 999)
        {
            if (n >= 50)
                n += 1900;
            else
                n += 2000;
        }
        t.tm_year = n;
        while (*p && (*p < '0' || *p > '9'))
            ++p;
    }
    if (*p >= '0' && *p <= '9')
    {
        int n = *p++ & 15;
        if (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        t.tm_hour = n;
        if (*p == ':')
            ++p;
    }
    if (*p >= '0' && *p <= '9')
    {
        int n = *p++ & 15;
        if (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        t.tm_min = n;
        if (*p == ':')
            ++p;
    }
    if (*p >= '0' && *p <= '9')
    {
        int n = *p++ & 15;
        if (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        t.tm_sec = n;
    }
    if (t.tm_year < 0)
    {
        while (*p && (*p < '0' || *p > '9'))
            ++p;
        int n = 0;
        while (*p >= '0' && *p <= '9')
        {
            n = n * 10 + (*p & 15);
            ++p;
        }
        if (n > 999)
            t.tm_year = n;
    }
    if (t.tm_year > 1900)
        t.tm_year -= 1900;
    return ds_timetosecs(&t);
}
} // namespace DirtySDK
