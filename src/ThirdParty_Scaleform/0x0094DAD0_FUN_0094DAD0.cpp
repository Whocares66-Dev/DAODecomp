struct Stream { char pad0[0x15]; unsigned char unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34; void FUN_00915C40(int); };
struct Input { char pad0[0x30]; Stream unk30; char pad68[0x2a8]; Stream* unk310; };
struct Result { int unk0, unk4, unk8; };

__forceinline unsigned short ReadWord(Stream* s) {
    s->unk15 = 0;
    if (s->unk2C - s->unk28 < 2) s->FUN_00915C40(2);
    int pos = s->unk28;
    unsigned short v = (s->unk34[pos+1] << 8) | s->unk34[pos];
    s->unk28 = pos + 2;
    return v;
}
// Reads one or two little-endian words from the input stream.
// FUNCTION: 0x0094DAD0
void __fastcall FUN_0094DAD0(Result* self, void*, Input* input, int type) {
    if (type == 5) {
        Stream* s = input->unk310;
        if (!s) s = &input->unk30;
        self->unk8 = ReadWord(s);
    }
    Stream* s = input->unk310;
    if (!s) s = &input->unk30;
    self->unk4 = ReadWord(s);
}

