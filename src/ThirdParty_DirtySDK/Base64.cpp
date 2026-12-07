// TOOLCHAIN: rtm
#include "DirtySDK/Util.h"
#include <stddef.h>
#include <stdarg.h>
#include <ctype.h>
#include <string.h>
#include "dao_vc8_intrin.h"
#include <time.h>

namespace DirtySDK
{
extern const signed char g_base64DecodeTable[80] = {
    62, -1, -1, -1, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1, -1, 0,  1,  2,  3,  4,
    5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1, -1,
    26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51};

extern const int g_daysInMonthTable[2][12];
} // namespace DirtySDK

namespace DirtySDK
{
int DirtyMemGroupQuery();

// FUNCTION: 0x00445D20
void Base64Encode(unsigned int length, const unsigned char *input, char *output)
{
    int out = 0, in = 0;
    if ((int)length >= 3)
    {
        unsigned int count = length / 3;
        length %= 3;
        do
        {
            output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(
                ((signed char)input[in] >> 2) & 63)];
            output[out + 1] =
                "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((((signed char)input[in]) & 3)
                                                                                    << 4) |
                                                                                   (input[in + 1] >> 4)];
            output[out + 2] =
                "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in + 1] & 15) << 2 |
                                                                                   input[in + 2] >> 6];
            output[out + 3] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in + 2] & 63];
            out += 4;
            in += 3;
        } while (--count);
    }
    switch (length)
    {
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
        output[out + 1] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((((signed char)input[in]) & 3) << 4) |
                                                                               (input[in + 1] >> 4)];
        output[out + 2] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in + 1] & 15) << 2];
        output[out + 3] = '=';
        out += 4;
        break;
    }
    }
    output[out] = 0;
}

// FUNCTION: 0x00445E80
int Base64Decode(int len, const char *input, char *output)
{
    int pos = 0;
    if (len % 4)
        return false;
    if (len)
    {
        input++;
        do
        {
            char a = input[-1], b = input[0], c = input[1], d = input[2];
            if (a < '+' || b < '+' || c < '+' || d < '+' || a > 'z' || b > 'z' || c > 'z' || d > 'z')
                return false;
            len -= 4;
            a = g_base64DecodeTable[a - '+'];
            b = g_base64DecodeTable[b - '+'];
            c = g_base64DecodeTable[c - '+'];
            d = g_base64DecodeTable[d - '+'];
            if (a < 0 || b < 0)
                return false;
            if (c >= 0 && d >= 0)
            {
                output[pos] = (b >> 4 & 3) | (a << 2);
                output[pos + 1] = (c >> 2 & 63) | (b << 4);
                output[pos + 2] = (c << 6) | d;
                pos += 3;
                input += 4;
            }
            else if (input[1] == '=' && input[2] == '=')
            {
                output[pos] = (b >> 4 & 3) | (a << 2);
                return len == 0;
            }
            else if (c >= 0 && input[2] == '=')
            {
                output[pos] = (b >> 4 & 3) | (a << 2);
                output[pos + 1] = (c >> 2 & 63) | (b << 4);
                return len == 0;
            }
        } while (len);
    }
    return true;
}
} // namespace DirtySDK
