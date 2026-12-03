// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>

static const char s_base64EncodeTable[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static const signed char s_base64DecodeTable[80] = {
    62, -1, -1, -1, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, -1, -1, -1, -1, -1, -1, -1, 0,  1,  2,  3,  4,
    5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -1, -1, -1, -1, -1, -1,
    26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51};

namespace Fesl
{
// Decodes trailing padded base64 block (1 or 2 bytes) into out.

// FUNCTION: 0x00420400
static int Base64Decode(int len, const char *str, unsigned char *out)
{
    if ((len % 4) != 0 || len < 4)
        return 0;
    if (len != 0)
    {
        char c0 = str[len - 4];
        char c1 = str[len - 3];
        char c2 = str[len - 2];
        char c3 = str[len - 1];
        if (c0 >= '+' && c1 >= '+' && c2 >= '+' && c3 >= '+' && c0 <= 'z' && c1 <= 'z' && c2 <= 'z' && c3 <= 'z')
        {
            signed char v0 = s_base64DecodeTable[c0 - '+'];
            signed char v1 = s_base64DecodeTable[c1 - '+'];
            signed char v2 = s_base64DecodeTable[c2 - '+'];
            if (v0 >= 0 && v1 >= 0)
            {
                if (v2 >= 0 && s_base64DecodeTable[c3 - '+'] >= 0)
                {
                    out[0] = 0;
                    out[1] = 0;
                    return 0;
                }
                if (c2 == '=' && c3 == '=')
                {
                    out[0] = (unsigned char)((v0 << 2) | ((v1 >> 4) & 3));
                    out[1] = 0;
                    return 1;
                }
                if (v2 >= 0 && c3 == '=')
                {
                    out[0] = (unsigned char)((v0 << 2) | ((v1 >> 4) & 3));
                    out[1] = (unsigned char)((v1 << 4) | ((v2 >> 2) & 0x3f));
                    return 1;
                }
            }
        }
    }
    return 0;
}
} // namespace Fesl

// Appends the base64 encoding of the input to the output string.
// FUNCTION: 0x00420510
void FUN_00420510(int count, const char *input, char *output)
{
    // HACK(0x00420510): read the input pointer once through a volatile lvalue so it is loaded into ebx at entry
    // (the exe keeps it live across the Base64Decode call; a plain parameter is loaded only after the call).
    const char *volatile *ps = &input;
    // HACK(0x00420510): phantom identical-arm test on `output` puts the output home load before the volatile
    // access (output home dead there, so temp/i get the exe's slots); tail merging removes the branch.
    const char *in = output ? *ps : *ps;
    input = in; // HACK(0x00420510): named intermediate; its symbol number sets the operand order at the branch-1 `|`
    int len = (int)strlen(output);
    char temp[2];
    temp[0] = 0;
    temp[1] = 0;
    int i = 0;
    if (Fesl::Base64Decode(len, output, (unsigned char *)temp))
    {
        if (!temp[1])
        {
            output[len - 4] = s_base64EncodeTable[(temp[0] & 0xff) >> 2];
            output[len - 3] = s_base64EncodeTable[(((temp[0] & 0xff) & 3) << 4) | ((unsigned char)input[0] >> 4)];
            output[len - 2] =
                s_base64EncodeTable[((input[0] & 0xf) << 2) | ((unsigned)(unsigned char)input[1] >>
                                                               6)]; // HACK(0x00420510): (unsigned) shifts temp
                                                                    // numbering so this `|` puts the shift first
            output[len - 1] = s_base64EncodeTable[input[1] & 0x3f];
            i = 2;
            count -= 2;
        }
        else
        {
            output[len - 4] = s_base64EncodeTable[(temp[0] & 0xff) >> 2];
            output[len - 3] = s_base64EncodeTable[(((temp[0] & 0xff) & 3) << 4) | ((temp[1] & 0xff) >> 4)];
            output[len - 2] = s_base64EncodeTable[(((temp[1] & 0xff) & 0xf) << 2) | ((unsigned char)input[0] >> 6)];
            output[len - 1] = s_base64EncodeTable[input[0] & 0x3f];
            count -= 1;
            i = 1;
        }
    }
    while (count >= 3)
    {
        output[len] = s_base64EncodeTable[(input[i] & 0xff) >>
                                          2]; // HACK(0x00420510): spelling shifts temp numbering (tail-2 `|` order)
        output[len + 1] =
            s_base64EncodeTable[(((unsigned char)input[i] & 3) << 4) | ((unsigned char)input[i + 1] >> 4)];
        output[len + 2] =
            s_base64EncodeTable[(((unsigned char)input[i + 1] & 0xf) << 2) | ((unsigned char)input[i + 2] >> 6)];
        output[len + 3] =
            s_base64EncodeTable[(unsigned char)input[i + 2] &
                                0x3f]; // HACK(0x00420510): redundant cast shifts temp numbering (tail-2 `|` order)
        len += 4;
        i += 3;
        count -= 3;
    }
    switch (count)
    {
    case 1:
        output[len] = s_base64EncodeTable[(unsigned char)input[i] >> 2];
        output[len + 1] = s_base64EncodeTable[(input[i] & 3) << 4];
        output[len + 2] = '=';
        output[len + 3] = '=';
        len += 4;
        break;
    case 2:
        output[len] = s_base64EncodeTable[(unsigned char)input[i] >> 2];
        output[len + 1] = s_base64EncodeTable[((unsigned char)input[i + 1] >> 4) | ((input[i] & 3) << 4)];
        output[len + 2] = s_base64EncodeTable[(input[i + 1] & 0xf) << 2];
        output[len + 3] = '=';
        len += 4;
        break;
    }
    output[len] = 0;
}
