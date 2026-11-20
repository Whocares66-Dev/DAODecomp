struct FUN_009F22F0_owner {
    unsigned count;
    int unk4;
    int unk8;
    unsigned** entries;
    void FUN_009F22F0(unsigned index);
};

// Shifts paged entries down after an index and reduces the count.
// FUNCTION: 0x009F22F0
void FUN_009F22F0_owner::FUN_009F22F0(unsigned index) {
    if (count != 0) {
        unsigned next = index + 1;
        if (next < count) {
            index = next - 1;
            do {
                entries[index >> 6][index & 0x3f] = entries[next >> 6][next & 0x3f];
                ++next;
                ++index;
            } while (next < count);
        }
        --count;
    }
}
