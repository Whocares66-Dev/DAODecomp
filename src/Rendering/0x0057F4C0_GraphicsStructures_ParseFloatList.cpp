#include <string.h>
#include <stdlib.h>
#include <stdio.h>
namespace GraphicsStructures {
// FUNCTION: 0x0057F4C0
int __cdecl ParseFloatList(const wchar_t* text, float* out, int stride)
{
    float* cur = out;
    int count;
    wchar_t buf[128];
    const wchar_t* walk = text;
    const wchar_t* src = text;
    bool inNum = false;
    buf[0] = 0;
    memset(buf + 1, 0, 254);
    wchar_t c = *text;
    count = 0;
    while (c) {
        bool isNum = (c >= L'0' && c <= L'9') || c == L'-' || c == L'+' || c == L'.' || c == L'e' || c == L'E';
        if (isNum) {
            if (!inNum) {
                inNum = true;
                src = walk;
            }
        }
        if ((!isNum && inNum) || (isNum && !walk[1])) {
            int n = walk - src;
            if (n >= 127) n = 127;
            memcpy(buf, src, n * 2);
            buf[n] = 0;
            double d = _wtof(buf);
            *cur = (float)d;
            ++count;
            ++cur;
            inNum = false;
        }
        c = *++walk;
    }
    int rem = count % stride;
    if (rem > 0) { wprintf(L"Incorrect num of floats in input buffer!"); cur -= rem; }
    return (char*)cur - (char*)out;
}
}


