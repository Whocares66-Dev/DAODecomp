struct ScaleformContainer {
    struct Item { char pad[20]; int unk14; int unk18; };
    struct Entry { int unk0; Item* unk4; };
    Entry* entries;
    int count;
    unsigned FUN_009DABB0(int);
    void FUN_009DB440(int);
    void FUN_009DB6B0(int, int);
};
// Removes the first matching entry with the requested key and type.
// FUNCTION: 0x009DB6B0
void ScaleformContainer::FUN_009DB6B0(int key, int type) {
    unsigned count0 = count;
    unsigned i = FUN_009DABB0(key);
    if (i < count0 && entries[i].unk4->unk18 == key) {
        if (type != 0x40000) {
            const int limit = count;
            const Entry* scan = entries;
            while (scan[i].unk4->unk14 != type) {
                if ((int)(i + 1) >= limit || scan[i + 1].unk4->unk18 != key) return;
                ++i;
            }
        }
        FUN_009DB440(i);
    }
}
