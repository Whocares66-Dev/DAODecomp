struct FUN_009E5F10 {
    unsigned count, capacity, unk08;
    unsigned char** blocks;
    void Add(const unsigned* value);
};
struct FUN_009D5FB0 {
    char pad0[8];
    unsigned unk08;
    char pad0C[16];
    FUN_009E5F10 unk1C;
    int unk2C;
    unsigned char* unk30;
    int unk34, unk38;
    void Run(int a, int b, unsigned c);
};
// Appends a six-word record and updates the nonnegative index range.
// FUNCTION: 0x009D5FB0
void FUN_009D5FB0::Run(int a, int b, unsigned c) {
    int first = a;
    unsigned record[6];
    record[0] = (unsigned)this;
    record[1] = 0;
    record[2] = unk08;
    record[3] = first;
    record[4] = b;
    record[5] = c;
    FUN_009E5F10* list = &unk1C;
    list->Add(record);
    unsigned index = list->count - 1;
    unk30 = list->blocks[index >> 6] + (index & 63) * 24;
    if (first >= 0) {
        if (first < unk34) unk34 = first;
        if (first > unk38) unk38 = first;
    }
    if (b >= 0) {
        if (b < unk34) unk34 = b;
        if (b > unk38) unk38 = b;
    }
}



