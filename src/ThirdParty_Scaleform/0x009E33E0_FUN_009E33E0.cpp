#include <string.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Descriptor { int unk0; unsigned unk4; };
struct ArrayData { unsigned unk0, unk4; void* unk8; Descriptor* unkC; };
// Resizes a buffer, preserving its previous contents when it grows.
// FUNCTION: 0x009E33E0
void __fastcall FUN_009E33E0(ArrayData* self, void*, unsigned size) {
    if (size != self->unk0 && self->unkC->unk0) {
        if (size <= self->unk4) {
            self->unk0 = size;
            return;
        }
        if (size <= self->unk0) { self->unk0 = size; return; }
        {
            void* data = GMemory::Alloc(self->unkC->unk4 * size);
            if (data) {
                if (self->unk8) {
                    memcpy(data, self->unk8, self->unkC->unk4 * self->unk0);
                    GMemory::Free(self->unk8);
                }
                self->unk4 = size;
                self->unk0 = size;
                self->unk8 = data;
            }
        }
    }
}

