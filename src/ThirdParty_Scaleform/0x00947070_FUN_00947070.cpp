#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
typedef struct { int unk0; unsigned unk4; unsigned unk8; void** unkC; unsigned unk10; } ArrayData;
// Allocates an indexed block, growing the pointer array when needed.
// FUNCTION: 0x00947070
void __fastcall FUN_00947070(ArrayData* self, void*, unsigned index) {
    if (index >= self->unk8) {
        unsigned n = self->unk10 + self->unk8;
        void** p = (void**)GMemory::Alloc(n * sizeof(void*));
        if (self->unkC) {
            memcpy(p, self->unkC, self->unk4 * 4);
            if (self->unkC) GMemory::Free(self->unkC);
        }
        self->unk8 += self->unk10;
        self->unkC = p;
    }
    self->unkC[index] = GMemory::Alloc(0x800);
    ++self->unk4;
}

