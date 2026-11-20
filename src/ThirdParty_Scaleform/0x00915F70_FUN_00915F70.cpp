struct FUN_00916630_Stream {
    char pad0[0x14]; unsigned char unk14, unk15; char pad16[0x12]; int unk28, unk2C, unk30; unsigned char* unk34;
    void FUN_00915D20();
    unsigned FUN_00915F70(int count);
};
// Reads a requested number of bits from the stream.
// FUNCTION: 0x00915F70
unsigned FUN_00916630_Stream::FUN_00915F70(int count) {
    unsigned result = 0;
    while (count > 0) {
        if (unk15) {
            if (count < unk15) {
                unsigned char bits = unk14;
                int remaining = unk15 - count;
                result |= bits >> remaining;
                unk15 = remaining;
                unk14 = ((1 << remaining) - 1) & bits;
                break;
            }
            int shift = count - unk15;
            result |= (unsigned)unk14 << shift;
            count = shift;
            unk15 = 0;
        } else {
            int available = unk2C - unk28;
            unk15 = 0;
            if (available < 1) FUN_00915D20();
            int pos = unk28;
            unsigned char c = unk34[pos];
            unk28 = pos + 1;
            unk14 = c;
            unk15 = 8;
        }
    }
    return result;
}

