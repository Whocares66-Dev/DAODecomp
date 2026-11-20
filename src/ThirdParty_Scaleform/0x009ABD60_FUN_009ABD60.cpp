#include <windows.h>

struct GStrBuf { int unk0; int unk4; LONG refCount; };
struct GStrHolder {
    GStrBuf* data;
    void Assign(const unsigned short* s, int len);
};

namespace GMemory { void __stdcall Free(void* ptr); }
int** __fastcall FUN_0090F280(int** p);
int __cdecl FUN_0091F8A0(const unsigned short* s);

struct Owner {
    int FUN_009ABC60(int a, GStrHolder* h);
    int FUN_009ABD60(int a, const unsigned short* s, int len);
};

// Builds a temporary refcounted string from (s, len) (len -1 = measure) and forwards it to FUN_009ABC60.
// FUNCTION: 0x009ABD60
int Owner::FUN_009ABD60(int a, const unsigned short* s, int len)
{
    if (len == -1)
        len = FUN_0091F8A0(s);
    GStrHolder h;
    FUN_0090F280((int**)&h);
    h.Assign(s, len);
    int r = FUN_009ABC60(a, &h);
    GStrBuf* d = h.data;
    if (InterlockedExchangeAdd(&d->refCount, -1) - 1 == 0)
        GMemory::Free(d);
    return r;
}
