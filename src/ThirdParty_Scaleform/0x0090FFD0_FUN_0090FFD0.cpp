#include <windows.h>
#include <string.h>
struct FUN_0090EF60 { unsigned unk0, unk4; volatile LONG unk8; char unkC[1]; };

namespace GMemory { void __stdcall Free(void*); }
// Address-based placeholder for the object initialized by FUN_0090F280.
// Its original class name is not established.
struct Unknown_0090F280 {
    FUN_0090EF60* data;
    __forceinline bool IsUnique() const { return data->unk8 == 1; }
    FUN_0090EF60* FUN_0090EFD0(unsigned, unsigned, unsigned, bool);
    void FUN_0090FAB0(int, int);
    void FUN_0090FFD0(int, int);
};
// Copies shared string data when necessary, then removes a character range.
// FUNCTION: 0x0090FFD0
void Unknown_0090F280::FUN_0090FFD0(int a, int b) {
    bool flag = (data->unk0 & 0x80000000) == 0x80000000;
    if (IsUnique()) { FUN_0090FAB0(a,b); return; }
    unsigned length = data->unk0 & 0x7fffffff; unsigned size = data->unk4; FUN_0090EF60* p = FUN_0090EFD0(size, 1, length, flag);
    unsigned count = data->unk0 & 0x7fffffff;
    char* dest = p->unkC;
    memcpy(dest, data->unkC, count);
    dest[count] = 0;
    FUN_0090EF60* old = data;
    if (InterlockedExchangeAdd(&old->unk8, -1) - 1 == 0) GMemory::Free(old);
    data = p;
    FUN_0090FAB0(a,b);
}
