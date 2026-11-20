struct Entry { int unk0; unsigned length; int pad08[5]; unsigned start; };
struct RangeArray {
    Entry** data; int size;
    __forceinline Entry* At(const int& i) const { return data[i]; }
};
__forceinline int Compare(Entry* const& entry, const unsigned& value) {
    unsigned start = entry->start;
    return (value < start || !(value < entry->length + start)) ? (int)(start - value) : 0;
}
// Finds the insertion index using interval containment and signed start-distance comparison.
// FUNCTION: 0x00985290
int __cdecl FUN_00985290(RangeArray* ranges, unsigned* point)
{
    int index = 0;
    int remaining = ranges->size;
    if (remaining > 0) {
        Entry** data = ranges->data;
        unsigned value = *point;
        do {
            int half = remaining >> 1;
            int at = half + index;
            Entry* entry = data[at];
            unsigned start = entry->start;
            if (Compare(entry, value) < 0) {
                index = half + index + 1;
                remaining = remaining + (-1 - half);
            } else {
                remaining = half;
            }
        } while (remaining > 0);
    }
    return index;
}



