struct Entry { int unk0; float unk4; };

__forceinline float GetValue(Entry** pages, unsigned i) { return pages[i >> 10][i & 0x3ff].unk4; }
// Tests a paged value against the next entry and, when applicable, the previous entry.
// FUNCTION: 0x009E3C60
int __fastcall FUN_009E3C60(Entry*** self, void*, unsigned index, int boundary)
{
    Entry** pages = self[15];
    float value = pages[index >> 10][index & 0x3ff].unk4;
    if ((int)index <= boundary) {
        if (pages[(index + 1) >> 10][(index + 1) & 0x3ff].unk4 > value)
            return 1;
    } else {
        if (GetValue(pages, index - 1) >= value &&
            pages[(index + 1) >> 10][(index + 1) & 0x3ff].unk4 > value)
            return 1;
    }
    return 0;
}





