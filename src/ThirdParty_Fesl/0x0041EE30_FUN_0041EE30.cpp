#include <string.h>
extern "C" int __cdecl printf(const char *, ...);
struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* alloc(unsigned, int); virtual void release(void*, int); };
extern Allocator* DAT_00C1D9E0;
struct FeslData { char pad[12]; char** unkC; unsigned unk10; };
// Copies an array of strings into a contiguous allocated buffer.
// FUNCTION: 0x0041EE30
void __fastcall FUN_0041EE30(FeslData* self, void*, const char** src, unsigned count) {
    unsigned i = 0;
    if (self->unkC && count != self->unk10) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->release(self->unkC, 0);
        self->unkC = 0;
    }
    if (src && count > 0) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        self->unkC = (char**)DAT_00C1D9E0->alloc(count * 68, 0);
        if (i < count) {
        unsigned offset = count * 4;
        while (i < count) {
            self->unkC[i] = (char*)self->unkC + offset;
            const char* s = src[i];
            char* d = self->unkC[i];
            if (!s) *d = 0;
            else strncpy(d, s, 64);
            ++i; offset += 64;
        }
        }
    } else self->unkC = 0;
    self->unk10 = count;
}


