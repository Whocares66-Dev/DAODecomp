struct ScaleformEntry { unsigned unk0 : 1; unsigned unk1 : 1; unsigned rest : 30; unsigned unk4; };
struct ScaleformContainer {
    ScaleformEntry* entries;
    unsigned count;
    void FUN_009DB440(int index);
    void FUN_009DB720();
};
// Removes entries whose second flag is set.
// FUNCTION: 0x009DB720
void ScaleformContainer::FUN_009DB720() {
    unsigned index = 0;
    while (index < count) {
        if (entries[index].unk1 ? true : false) {
            FUN_009DB440(index);
            --index;
        }
        ++index;
    }
}
