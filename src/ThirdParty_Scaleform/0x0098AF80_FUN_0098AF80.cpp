// Candidate for 0x0098AF80 FUN_0098AF80. Check: python tools/daocheck.py <this file>

struct Sub {
    int unk00, unk04, unk08, unk0C;
    void FUN_0098A980(unsigned index, unsigned amount);
};

struct Unknown {
    int pad0[4];
    Sub sub;
    int pad1;
    short counter;
    void FUN_00985040(unsigned index, unsigned amount);
    void FUN_0098AF20();
    void FUN_0098AF80(unsigned begin, int end);
};

// Trims the range [begin, end) (end -1 = to the end), then bumps the counter.
// FUNCTION: 0x0098AF80
void Unknown::FUN_0098AF80(unsigned begin, int end)
{
    unsigned amount;
    if (end == -1) {
        amount = 0xffffffff;
    } else {
        amount = end - begin;
        if (amount == 0) return;
    }
    FUN_00985040(begin, amount);
    sub.FUN_0098A980(begin, amount);
    FUN_0098AF20();
    counter++;
}
