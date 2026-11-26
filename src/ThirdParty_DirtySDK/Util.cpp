#include <stddef.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include <intrin.h>
#include <time.h>

// From src/ThirdParty_DirtySDK/0x00445D20_DirtySDK_Base64Encode.cpp
namespace DirtySDK
{
// FUNCTION: 0x00445D20
void Base64Encode(unsigned int length, const unsigned char* input, char* output)
{
    int out = 0, in = 0;
    if ((int)length >= 3) {
        unsigned int count = length / 3;
        length %= 3;
        do {
            output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(
                ((signed char)input[in] >> 2) & 63)];
            output[out + 1]
                = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((((signed char)input[in]) & 3)
                                                                                         << 4)
                    | (input[in + 1] >> 4)];
            output[out + 2]
                = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in + 1] & 15) << 2
                    | input[in + 2] >> 6];
            output[out + 3] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in + 2] & 63];
            out += 4;
            in += 3;
        } while (--count);
    }
    switch (length) {
    case 1: {
        output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in] >> 2];
        output[out + 1] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in] & 3) << 4];
        output[out + 2] = '=';
        output[out + 3] = '=';
        out += 4;
        break;
    }
    case 2: {
        output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in] >> 2];
        output[out + 1]
            = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((((signed char)input[in]) & 3) << 4)
                | (input[in + 1] >> 4)];
        output[out + 2] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in + 1] & 15) << 2];
        output[out + 3] = '=';
        out += 4;
        break;
    }
    }
    output[out] = 0;
}
}

// From src/ThirdParty_DirtySDK/0x00445E80_DirtySDK_Base64Decode.cpp
namespace DirtySDK
{
extern char DAT_00AE5EE5[];
// FUNCTION: 0x00445E80
int Base64Decode(int len, const char* input, char* output)
{
    int pos = 0;
    if (len % 4)
        return false;
    if (len) {
        input++;
        do {
            char a = input[-1], b = input[0], c = input[1], d = input[2];
            if (a < '+' || b < '+' || c < '+' || d < '+' || a > 'z' || b > 'z' || c > 'z' || d > 'z')
                return false;
            len -= 4;
            a = DAT_00AE5EE5[a];
            b = DAT_00AE5EE5[b];
            c = DAT_00AE5EE5[c];
            d = DAT_00AE5EE5[d];
            if (a < 0 || b < 0)
                return false;
            if (c >= 0 && d >= 0) {
                output[pos] = (b >> 4 & 3) | (a << 2);
                output[pos + 1] = (c >> 2 & 63) | (b << 4);
                output[pos + 2] = (c << 6) | d;
                pos += 3;
                input += 4;
            } else if (input[1] == '=' && input[2] == '=') {
                output[pos] = (b >> 4 & 3) | (a << 2);
                return len == 0;
            } else if (c >= 0 && input[2] == '=') {
                output[pos] = (b >> 4 & 3) | (a << 2);
                output[pos + 1] = (c >> 2 & 63) | (b << 4);
                return len == 0;
            }
        } while (len);
    }
    return true;
}
}

// From src/ThirdParty_DirtySDK/0x0044B820_DirtySDK_ds_snzprintf.cpp
namespace DirtySDK
{
int __cdecl FUN_008E5E6E(char* buffer, size_t count, const char* format, va_list args);
// FUNCTION: 0x0044B820
int ds_snzprintf(char* buffer, int count, const char* format, ...)
{
    if (--count < 0)
        return 0;
    int max = count;
    va_list args;
    va_start(args, format);
    int result = FUN_008E5E6E(buffer, (size_t)max, format, args);
    va_end(args);
    if (result > max || result < 0)
        result = 0;
    buffer[result] = 0;
    return result;
}
}

// From src/ThirdParty_DirtySDK/0x0044B860_DirtySDK_ds_stristr.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044B860
unsigned char* ds_stristr(unsigned char* haystack, unsigned char* needle)
{
    if (haystack && *haystack && needle && *needle) {
        int first = tolower(*needle);
        while (*haystack) {
            unsigned char* p = needle;
            if (tolower(*haystack) == first) {
                int offset = haystack - needle;
                for (++p;; ++p) {
                    if (!*p)
                        return haystack;
                    if (!p[offset])
                        break;
                    if (tolower(p[offset]) != tolower(*p))
                        break;
                }
            }
            ++haystack;
        }
    }
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x0044B900_DirtySDK_ds_stricmp.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044B900
int ds_stricmp(const char* str1, const char* str2)
{
    char c1;
    char c2;
    int diff;
    do {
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
}

// From src/ThirdParty_DirtySDK/0x0044B950_DirtySDK_ds_strnicmp.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044B950
int ds_strnicmp(const char* a, const char* b, unsigned int count)
{
    if (!count)
        return 0;
    unsigned int i = 0;
    int diff;
    char c1, c2;
    do {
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
}

// From src/ThirdParty_DirtySDK/0x0044B9B0_DirtySDK_ds_strnzcpy.cpp
namespace DirtySDK
{

// FUNCTION: 0x0044B9B0
char* ds_strnzcpy(char* dst, const char* src, size_t count)
{
    strncpy(dst, src, count);
    dst[count - 1] = '\0';
    return dst;
}

}

// From src/ThirdParty_DirtySDK/0x0044B9E0_DirtySDK_ds_strsubzcpy.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044B9E0
int ds_strsubzcpy(char* destination, int size, char* source, int count)
{
    char* dst = destination;
    char* src = source;
    int i = 0;
    --size;
    if (size >= 0) {
        for (; i < count; ++i) {
            if (i >= size || src[i] == 0)
                break;
            dst[i] = src[i];
        }
        dst[i] = 0;
    }
    return i;
}
}

// From src/ThirdParty_DirtySDK/0x0044BA30_DirtySDK_ds_strnzcat.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044BA30
void ds_strnzcat(char* dest, const char* src, int size)
{
    int index = 0;
    --size;
    if (size >= 0) {
        if (size > 0)
            do {
                if (!dest[index])
                    break;
                ++index;
            } while (index < size);
        _ReadWriteBarrier();
        if (index < size)
            do {
                if (!*src)
                    break;
                dest[index++] = *src++;
            } while (index < size);
        dest[index] = 0;
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044BA80_DirtySDK_ds_secstotime.cpp
namespace DirtySDK
{
extern int DAT_00ae6858[2][12];
// FUNCTION: 0x0044BA80
tm* ds_secstotime(tm* out, unsigned secs)
{
    int days = secs / 86400;
    int rem = secs % 86400;
    out->tm_sec = rem % 60;
    rem /= 60;
    out->tm_min = rem % 60;
    out->tm_hour = rem / 60;
    int year = 1970;
    int yearDays;
    for (;;) {
        yearDays = ((year & 3) == 0 && (year % 100 || !(year % 400))) ? 366 : 365;
        if (days < yearDays)
            break;
        int next = year + days / 366;
        if (next == year)
            ++next;
        days += (year - next) * 365 + (year - 1) / 400 - (next - 1) / 400 - (year - 1) / 100 + (next - 1) / 100
            + (year - 1) / 4 - (next - 1) / 4;
        year = next;
    }
    out->tm_year = year - 1900;
    int* month = DAT_00ae6858[yearDays & 1];
    out->tm_yday = days;
    out->tm_mon = 0;
    int monthDays = *month;
    while (days >= monthDays) {
        ++out->tm_mon;
        ++month;
        days -= monthDays;
        monthDays = *month;
    }
    out->tm_mday = days + 1;
    out->tm_isdst = 0;
    return out;
}
}

// From src/ThirdParty_DirtySDK/0x0044BC30_DirtySDK_ds_timetosecs.cpp
namespace DirtySDK
{
struct tm {
    int sec, min, hour, mday, mon, year, wday, yday, isdst;
};
void ds_secstotime(tm*, unsigned int);
// FUNCTION: 0x0044BC30
unsigned int ds_timetosecs(const tm* t)
{
    unsigned int low = 0, high = 0xffffffff, mid;
    int diff;
    tm result;
    do {
        mid = (high & low & 1) + (high >> 1) + (low >> 1);
        ds_secstotime(&result, mid);
        if ((diff = result.year - t->year) == 0 && (diff = result.mon - t->mon) == 0
            && (diff = result.mday - t->mday) == 0 && (diff = result.hour - t->hour) == 0
            && (diff = result.min - t->min) == 0 && (diff = result.sec - t->sec) == 0)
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
}

// From src/ThirdParty_DirtySDK/0x0044F160_DirtySDK_MergeSort.cpp
namespace FESL
{
void* Alloc(unsigned, unsigned, unsigned);
void Free(void*, unsigned, unsigned);
}
namespace DirtySDK
{
int DirtyMemGroupQuery();
// FUNCTION: 0x0044F160
void MergeSort(void* context, char* base, int count, int size, int (*compare)(void*, const void*, const void*))
{
    struct {
        int bufferLocal[256];
        int runsLocal[512];
        char* listLocal1[512];
        char* listLocal2[512];
    } storage;
    int* runs;
    char** lists[2];
    void* buffer;
    if (count < 2)
        return;
    if (count < 512) {
        runs = storage.runsLocal;
        lists[0] = storage.listLocal1;
        lists[1] = storage.listLocal2;
    } else {
        int bytes = count * 4;
        runs = (int*)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
        lists[0] = (char**)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
        lists[1] = (char**)FESL::Alloc(bytes, 'lsor', DirtyMemGroupQuery());
    }
    if (size <= 1024)
        buffer = storage.bufferLocal;
    else
        buffer = FESL::Alloc(size, 'lsor', DirtyMemGroupQuery());
    char* cur = (char*)base;
    char* end = cur + count * size;
    char** p = lists[0];
    *p = cur;
    cur += size;
    int* run = runs;
    *run = 1;
    while (cur != end) {
        if (compare(context, *p, cur) <= 0)
            ++*run;
        else
            *++run = 1;
        *++p = cur;
        cur += size;
    }
    *++run = 0;
    run[1] = 0;
    unsigned pass = 0;
    while (runs[1]) {
        int* r = runs;
        struct {
            int* outRun;
            char** leftEnd;
        } merge;
        merge.outRun = runs;
        int a = *r++;
        char** out = lists[~pass & 1];
        char** left = lists[pass & 1];
        merge.leftEnd = left + a;
        char** right = merge.leftEnd;
        int b = *r++;
        char** rightEnd = right + b;
        while (a) {
            while (left != merge.leftEnd || right != rightEnd) {
                if (left == merge.leftEnd)
                    *out++ = *right++;
                else if (right == rightEnd)
                    *out++ = *left++;
                else if (compare(context, *left, *right) <= 0)
                    *out++ = *left++;
                else
                    *out++ = *right++;
            }
            *merge.outRun++ = a + b;
            a = *r++;
            b = *r++;
            left = rightEnd;
            merge.leftEnd = left + a;
            right = merge.leftEnd;
            rightEnd = right + b;
        }
        *merge.outRun++ = 0;
        *merge.outRun++ = 0;
        ++pass;
    }
    if (pass) {
        char** order = lists[pass & 1];
        for (int i = 0; i < count; ++i) {
            if (order[i]) {
                memcpy(buffer, order[i], size);
                int j = i;
                int next = (order[j] - base) / size;
                while (next != i) {
                    memcpy(order[j], order[next], size);
                    order[j] = 0;
                    j = next;
                    next = (order[j] - base) / size;
                }
                memcpy(order[j], buffer, size);
                order[j] = 0;
            }
        }
    }
    if (runs != storage.runsLocal) {
        FESL::Free(runs, 'lsor', DirtyMemGroupQuery());
        FESL::Free(lists[0], 'lsor', DirtyMemGroupQuery());
        FESL::Free(lists[1], 'lsor', DirtyMemGroupQuery());
    }
    if (buffer != storage.bufferLocal)
        FESL::Free(buffer, 'lsor', DirtyMemGroupQuery());
}
}
