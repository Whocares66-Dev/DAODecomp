struct Entry94DB90 { int a; float b, c; short d; char unkE, unkF, unk10; char pad[3]; };
struct Owner94DB90 {
    Entry94DB90 entries[100];
    int unk7D0, unk7D4;
    float unk7D8[8];
    unsigned unk7F8;
};
Entry94DB90* __fastcall FUN_0094DB90(Owner94DB90* self) {
    if (self->unk7D4 == 100) { ++self->unk7D0; self->unk7D4 = 99; if (self->unk7D0 == 100) self->unk7D0 = 0; }
    unsigned index = self->unk7D0 + self->unk7D4;
    if (index >= 100) index -= 100;
    ++self->unk7D4;
    return &self->entries[index];
}
// Drains pending updates into the circular queue and returns the next entry.
// FUNCTION: 0x0094DD30
Entry94DB90* __fastcall FUN_0094DD30(Owner94DB90* self) {
    if (!self->unk7D4) {
        unsigned i = 0;
        unsigned mask = 1;
        float* pos = &self->unk7D8[1];
        for (; i < 4; ++i, mask *= 2) {
            if (self->unk7F8 & mask) {
                Entry94DB90* e = FUN_0094DB90(self);
                e->a = 0;
                e->unk10 = (char)i;
                e->b = pos[-1];
                e->c = pos[0];
                e->d = 0;
                e->unkF = 0x40;
                self->unk7F8 &= ~mask;
                pos += 2;
            } else {
                pos += 2;
            }
        }
        if (!self->unk7D4) return 0;
    }
    int index = self->unk7D0++;
    --self->unk7D4;
    if (self->unk7D0 == 100) self->unk7D0 = 0;
    return &self->entries[index];
}


