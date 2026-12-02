#include "Fesl/FeslUnknown_0041D1C0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const char DAT_00AE1A84[];

namespace Fesl
{

// FUNCTION: 0x0041D1C0
unsigned FeslUnknown_0041D1C0::FUN_0041D1C0() const
{
    return 128;
}

// FUNCTION: 0x0041D1D0
int FeslUnknown_0041D1C0::FUN_0041D1D0(const char *, const char *)
{
    return -901;
}

// FUNCTION: 0x0041D1E0
int FeslUnknown_0041D1C0::FUN_0041D1E0(int, int, int)
{
    return -901;
}

// FUNCTION: 0x0041D1F0
int FeslUnknown_0041D1C0::FUN_0041D1F0(int)
{
    return -901;
}

// FUNCTION: 0x0041D200
void FeslUnknown_0041D1C0::FUN_0041D200(FeslUnknown_0041F960 *fields, const char *start, const char *finish)
{
    unsigned char *current;
    int buffer[32];
    owner = fields;
    char *dest = prefix;
    if (start == 0)
        *dest = 0;
    else
        strncpy(dest, start, 32);
    dest = suffix;
    if (finish == 0)
        *dest = 0;
    else
        strncpy(dest, finish, 32);
    count = 0;
    current = reinterpret_cast<unsigned char *>(FUN_0041D2B0());
    while (FUN_0041D2C0(&current, reinterpret_cast<char *>(buffer), 128))
        ++count;
}

// FUNCTION: 0x0041D2B0
char *FeslUnknown_0041D1C0::FUN_0041D2B0() const
{
    return owner->GetData();
}

// FUNCTION: 0x0041D2C0
bool FeslUnknown_0041D1C0::FUN_0041D2C0(unsigned char **input, char *volatile output, unsigned size)
{
    int storage[64];
    char *buffer = reinterpret_cast<char *>(storage);
    bool result = false;
    unsigned len = strlen(prefix);
    *input = DirtySDK::TagFieldSplit(*input, reinterpret_cast<unsigned char *>(buffer), 256);

    while (*input)
    {
        char *end = 0;
        if (!len || strstr(buffer, prefix) == buffer)
        {
            if (*suffix)
            {
                end = strstr(buffer + strlen(prefix), suffix);
                if (!end)
                    goto next;
            }
            char *start = buffer + len;
            unsigned count;
            if (!*suffix)
                count = strlen(start);
            else
                count = end - start;
            if (count > 0)
            {
                result = true;
                memset(output, 0, size);
                if (!start)
                    *output = 0;
                else
                {
                    if (size < count)
                        count = size;
                    strncpy(output, start, count);
                }
                break;
            }
        }
    next:
        *input = DirtySDK::TagFieldSplit(*input, reinterpret_cast<unsigned char *>(buffer), 256);
    }
    return result;
}

// FUNCTION: 0x00422500
bool FeslUnknown_0041D1C0::FUN_00422500(const char *key, unsigned char *out, int size, bool raw)
{
    int buffer[32];
    if (!raw)
        _snprintf(reinterpret_cast<char *>(buffer), 128, "%s%s%s", prefix, key, suffix);
    unsigned char *value = owner->FUN_0041FC40(raw ? key : reinterpret_cast<const char *>(buffer));
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, (unsigned char *)"");
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x004225A0
bool FeslUnknown_0041D1C0::FUN_004225A0(const char *key, char fallback, char raw)
{
    int buffer[32];
    if (!raw)
        _snprintf(reinterpret_cast<char *>(buffer), 128, "%s%s%s", prefix, key, suffix);
    const char &first = raw ? *key : *reinterpret_cast<const char *>(buffer);
    FeslUnknown_0041F960 *fields = owner;
    int defaultValue = fallback != 0;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40(&first));
    int result = value ? DirtySDK::TagFieldGetNumber(value, defaultValue) : defaultValue;
    return result != 0;
}

// FUNCTION: 0x00425DA0
void FeslUnknown_0041D1C0::FUN_00425DA0(const char *key, unsigned char *out, int size)
{
    FUN_00422500(key, out, size, false);
}

// FUNCTION: 0x00425DC0
void FeslUnknown_0041D1C0::FUN_00425DC0(const char *key, char fallback)
{
    FUN_004225A0(key, fallback, 0);
}

// FUNCTION: 0x00425DE0
int FeslUnknown_0041D1C0::FUN_00425DE0(const char *key, int fallback)
{
    int buffer[32];
    _snprintf(reinterpret_cast<char *>(buffer), 128, DAT_00AE1A84, prefix, key, suffix);
    FeslUnknown_0041F960 *fields = owner;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40(reinterpret_cast<char *>(buffer)));
    if (value)
        return DirtySDK::TagFieldGetNumber(value, fallback);
    return fallback;
}

// FUNCTION: 0x00425E50
float FeslUnknown_0041D1C0::FUN_00425E50(const char *key, float fallback)
{
    int storage[32];
    char *buffer = reinterpret_cast<char *>(storage);
    _snprintf(buffer, 128, "%s%s%s", prefix, key, suffix);
    FeslUnknown_0041F960 *fields = owner;
    const char *value = reinterpret_cast<const char *>(fields->FUN_0041FC40(buffer));
    if (value)
        return static_cast<float>(atof(value));
    volatile float result = fallback;
    return result;
}

// FUNCTION: 0x0042B920
__int64 FeslUnknown_0041D1C0::vf38(const char *key, __int64 fallback)
{
    int storage[32];
    char *fullKey = reinterpret_cast<char *>(storage);
    _snprintf(fullKey, 0x80, DAT_00AE1A84, prefix, key, suffix);
    return owner->FUN_00424630(fullKey, fallback);
}

} // namespace Fesl

const char DAT_00AE1A84[] = "%s%s%s";
