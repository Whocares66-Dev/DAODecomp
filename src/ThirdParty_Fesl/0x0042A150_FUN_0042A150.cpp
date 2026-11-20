#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
extern void*** DAT_00C1D9E0;
typedef void (__thiscall *FeslRelease)(void***, void*, int);

typedef struct {
    unsigned unk0;
    void* unk4;
    unsigned unk8;
    unsigned unkC;
    void FUN_00421420(void*, unsigned);
    void FUN_0042A150();
} FeslState;

// Clears the contents and releases the allocated buffer when needed.
// FUNCTION: 0x0042A150
void FeslState::FUN_0042A150() {
    FUN_00421420(unk4, unk8);
    void* buffer = unk4;
    unkC = 0;
    if (unk8 > 1) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) ((FeslRelease)(*DAT_00C1D9E0)[8])(DAT_00C1D9E0, buffer, 0);
        else free(buffer);
    }
}
