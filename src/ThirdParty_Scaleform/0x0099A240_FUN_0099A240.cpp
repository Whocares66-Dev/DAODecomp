#include "GFxTextEditorKit.h"

struct FUN_009966E0_owner {
    char pad0[0x24];
    int unk24;
    int* FUN_009966E0();
    unsigned FUN_009968D0(float x, float y);
    void FUN_00994170(int, unsigned position);
};

// Updates text-relative mouse coordinates and extends the selection while dragging.
// FUNCTION: 0x0099A240
void __fastcall FUN_0099A240(GFxTextEditorKit* self, void*, float x, float y) {
    if ((self->unk64 & 0x20) ? true : false) {
        const float* origin = reinterpret_cast<const float*>(reinterpret_cast<FUN_009966E0_owner*>(self->unk10.p)->FUN_009966E0());
        x -= origin[0];
        y -= origin[1];
        *reinterpret_cast<float*>(const_cast<int*>(&self->unk4C)) = x;
        *reinterpret_cast<float*>(const_cast<int*>(&self->unk50)) = y;

        unsigned position = reinterpret_cast<FUN_009966E0_owner*>(self->unk10.p)->FUN_009968D0(x, y);
        if (position != static_cast<unsigned>(-1)) {
            self->FUN_00999880(position, (self->unk64 & 0x02) ? true : false);
            if ((self->unk64 & 0x02) ? true : false) {
                reinterpret_cast<FUN_009966E0_owner*>(self->unk10.p)->FUN_00994170(reinterpret_cast<FUN_009966E0_owner*>(self->unk10.p)->unk24, position);
            }
        }
    }
}
