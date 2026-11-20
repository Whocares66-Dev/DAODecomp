#include <windows.h>
#include <string.h>
struct FUN_0090EF60 { unsigned unk0, unk4; volatile LONG unk8; char unkC[1]; };
extern FUN_0090EF60 DAT_00C16D9C;
extern LONG DAT_00C16DA4;
namespace GMemory { void __stdcall Free(void*); }
int __stdcall FUN_0090EE10(int, char*, int);
struct Unknown_0090F280 {
    FUN_0090EF60* data;
    int FUN_0090EEA0();
    void FUN_0090FAB0(int, int);
};
// Removes a character range from the string allocation.
// FUNCTION: 0x0090FAB0
void Unknown_0090F280::FUN_0090FAB0(int start, int count) {
    int length = FUN_0090EEA0();
    if (length - start >= count) {
        if (length == 1) {
            GMemory::Free(data);
            data = &DAT_00C16D9C;
            InterlockedExchangeAdd(&DAT_00C16DA4, 1);
        } else if ((data->unk0 & 0x80000000) != 0) {
            memcpy(data->unkC + start, data->unkC + start + count, (data->unk0 & 0x7fffffff) - start - count + 1);
            data->unk0 -= count;
        } else {
            int a = FUN_0090EE10(start, data->unkC, -1);
            int b = FUN_0090EE10(start + count, data->unkC, -1);
            if (b != a) {
                int n = b - a;
                memcpy(data->unkC + a, data->unkC + a + n, (data->unk0 & 0x7fffffff) - b + 1);
                data->unk0 -= n;
            }
        }
    }
}

