struct Entry { int unk0; float unk4; };

struct FUN_009E3D10_Holder {
    char pad0[0x3c];
    Entry** entries;
    int FUN_009E3D10(unsigned index, int limit);
};

// Tests whether an entry's value is below its neighboring values.
// FUNCTION: 0x009E3D10
int FUN_009E3D10_Holder::FUN_009E3D10(unsigned index, int limit)
{
    float value = entries[index >> 10][index & 0x3ff].unk4;
    unsigned prev = index - 1;
    if ((int)index >= limit) {
        if (entries[prev >> 10][prev & 0x3ff].unk4 > value) return 1;
    } else {
        if (entries[prev >> 10][prev & 0x3ff].unk4 > value &&
            value <= entries[(index + 1) >> 10][(index + 1) & 0x3ff].unk4)
            return 1;
    }
    return 0;
}
