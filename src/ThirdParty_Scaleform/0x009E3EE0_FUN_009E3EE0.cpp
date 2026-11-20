struct Entry { int unk0; int unk4; };
struct State { char pad0[0x18c]; unsigned unk18C; char pad190[8]; Entry** unk198; };
struct Item { int unk0; unsigned unk4, unk8, unkC; };
// Removes the current index and clears its associated entry.
// FUNCTION: 0x009E3EE0
void __fastcall FUN_009E3EE0(State* self, void*, Item* item) {
    if (item->unk4 != 0xffffffff) {
        if (item->unk4 == self->unk18C - 1) { unsigned count = ((volatile unsigned&)self->unk18C); if (count != 0)
            self->unk18C = count - 1; }
        item->unk4 = item->unk8;
        item->unk8 = item->unkC;
        unsigned index = item->unk4;
        item->unkC = 0xffffffff;
        if (index == 0xffffffff) item->unk0 = 0;
        else self->unk198[index >> 10][index & 0x3ff].unk4 = 0;
    }
}


