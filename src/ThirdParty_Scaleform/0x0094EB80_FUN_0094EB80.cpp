#include <windows.h>
#include <stdlib.h>
#include <stddef.h>
unsigned __int64 FUN_0041A9D0();
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
int **__fastcall FUN_0090F280(int **);
namespace GMemory
{
void __stdcall Free(void *);
}
typedef void *(__thiscall *GetFn)(void *, int);
typedef void(__fastcall *ResetFn)(void *, int);
typedef void(__thiscall *ReadFn)(void *, const char *, int **);
typedef void(__thiscall *WriteFn)(void *, const char *, const char *);
// Reads or records an elapsed timer value.
// FUNCTION: 0x0094EB80
unsigned __int64 __fastcall FUN_0094EB80(char *self)
{
    unsigned __int64 result;
    char buf[64];
    void *p = (*(GetFn **)(self + 0x10))[3](self + 0x10, 0x20);
    if (p)
    {
        (*(ResetFn **)((char *)p + 8))[1](p, 0);
        if (!*(int *)((char *)p + 0x14))
        {
            result = FUN_0041A9D0() / 1000 - *(unsigned __int64 *)(self + 0xa98);
            FUN_0090B0D0(buf, 64, "%lld", result);
            (*(WriteFn **)p)[2](p, "timer", buf);
        }
        else
        {
            int *s;
            FUN_0090F280(&s);
            (*(ReadFn **)p)[1](p, "timer", &s);
            result = _strtoui64((char *)s + 12, 0, 10);
            int *data = s;
            if (InterlockedExchangeAdd((LONG *)data + 2, -1) - 1 == 0)
                GMemory::Free(data);
        }
    }
    else
    {
        result = FUN_0041A9D0() / 1000 - *(unsigned __int64 *)(self + 0xa98);
    }
    return result;
}
