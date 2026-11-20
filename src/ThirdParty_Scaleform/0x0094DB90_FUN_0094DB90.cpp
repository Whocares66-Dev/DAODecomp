struct Entry94DB90 { int a, b, c, d, e; };

struct Owner94DB90 {
    int pad0[0x7d0 / 4];
    int unk7D0;
    int unk7D4;
};

// Advances a 100-entry cursor and returns the selected 20-byte entry.
// FUNCTION: 0x0094DB90
Entry94DB90* __fastcall FUN_0094DB90(Owner94DB90* self) {
    if (self->unk7D4 == 100) {
        ++self->unk7D0;
        self->unk7D4 = 99;
        if (self->unk7D0 == 100)
            self->unk7D0 = 0;
    }
    unsigned index = self->unk7D0 + self->unk7D4;
    if (index >= 100)
        index -= 100;
    ++self->unk7D4;
    return (Entry94DB90*)((char*)self + index * 20);
}
