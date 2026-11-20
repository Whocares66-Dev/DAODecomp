#include <string.h>
struct Owner { int* unk10; };
int* FUN_009803E0();
typedef int* (__thiscall *CreateFn)(void*, const char*, int);
// Returns a retained string object, allocating it when the requested length is positive.
// FUNCTION: 0x009B4810
int* FUN_009B4810(int** out, Owner* owner, char* text, char* end)
{
    int n;
    if (!end) n = strlen(text); else n = end - text;
    if (n > 0) {
        char* base = (char*)*(int*)owner + 0x10;
        int* result = ((CreateFn)FUN_009803E0)(base + 0x22c, text, n);
        ++result[3];
        *out = result;
        return (int*)out;
    }
    int* result = (int*)*(int*)((char*)*(int*)owner + 0x10);
    ++result[3];
    *out = result;
    return (int*)out;
}
