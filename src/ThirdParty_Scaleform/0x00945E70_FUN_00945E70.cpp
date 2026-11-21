#include <intrin.h>
struct BufferLike {
    int unk0;
    unsigned char* current;
    unsigned char* end;
    int unkC;
    int unk10;
    unsigned short offset14;
};

// Moves the cursor to the next chunk when it reaches the end of the current chunk.
// FUNCTION: 0x00945E70
void __fastcall FUN_00945E70(BufferLike* self) {
    unsigned char* page = self->end - self->offset14;
    if (self->current - page - 8 >= *(int*)(page + 4)) {
        unsigned char* next = *(unsigned char**)page;
        if (next) {
            self->current = next + 8;
            self->end = next + 8;
            self->offset14 = (unsigned short)(self->current - next);
        } else {
            self->current = 0;
            return;
        }
    }
    _ReadWriteBarrier();
}
