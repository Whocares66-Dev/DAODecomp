struct UnknownRange {
    int start, count;
    int unk8, unkC, unk10;
    int FUN_0091FB10(int) const;
};
class UnknownRangeArray {
public:
    UnknownRange* ranges;
    unsigned count;
    unsigned FUN_00922E00(int value);
};
// Searches ranges for a value and returns its index or insertion position.
// FUNCTION: 0x00922E00
unsigned UnknownRangeArray::FUN_00922E00(int value) {
    if (!count) return 0;
    unsigned low = 0, previous = 0;
    unsigned high = count - 1;
    while (low < high && high != (unsigned)-1) {
        unsigned mid = (low + high) >> 1;
        UnknownRange* r = &ranges[mid];
        int cmp;
        if (value >= r->start && value <= r->start + r->count - 1) return mid;
        if (value < r->start) cmp = r->start - value;
        else cmp = r->count - value + r->start;
        if (!cmp) return mid;
        if (cmp < 0) { previous = low; low = mid + 1; }
        else high = mid - 1;
    }
    if (low == high && ranges[low].FUN_0091FB10(value) == 0) return low;
    while (previous < high) {
        UnknownRange* r = &ranges[previous + 1];
        int cmp;
        if (value >= r->start && value <= r->start + r->count - 1) return previous;
        if (value < r->start) cmp = r->start - value;
        else cmp = r->count - value + r->start;
        if (cmp >= 0) break;
        ++previous;
    }
    return previous;
}

