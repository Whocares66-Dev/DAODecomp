struct FUN_009966E0_owner {
    char pad0[0x24];
    int unk24;
    int* FUN_009966E0();
    unsigned FUN_009968D0(float x, float y);
    void FUN_00994170(int, unsigned position);
};

struct GFxTextEditorKit {
    char pad0[0x10];
    FUN_009966E0_owner* unk10;
    char pad14[0x38];
    float unk4C, unk50;
    char pad54[0x10];
    unsigned short flags;

    __forceinline bool IsDragging() const { return (flags & 0x20) ? true : false; }
    __forceinline bool IsSelecting() const { return (flags & 0x02) ? true : false; }
    void FUN_00999880(unsigned position, bool selecting);
    void FUN_0099A240(float, float);
};

// Updates text-relative mouse coordinates and extends the selection while dragging.
// FUNCTION: 0x0099A240
void GFxTextEditorKit::FUN_0099A240(float x, float y) {
    if (IsDragging()) {
        const float* origin = reinterpret_cast<const float*>(unk10->FUN_009966E0());
        x -= origin[0];
        y -= origin[1];
        unk4C = x;
        unk50 = y;

        unsigned position = unk10->FUN_009968D0(x, y);
        if (position != static_cast<unsigned>(-1)) {
            FUN_00999880(position, IsSelecting());
            if (IsSelecting()) {
                unk10->FUN_00994170(unk10->unk24, position);
            }
        }
    }
}
