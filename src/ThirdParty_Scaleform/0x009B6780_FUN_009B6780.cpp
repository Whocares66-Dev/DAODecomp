struct Part {
    int unk0, unk4, unk8;
    void FUN_00980E50(const Part&);
};
struct Entry {
    int unk0, unk4;
    Part unk8;
    int unk14, unk18;
};
struct Collection {
    Entry* unk0;
    unsigned unk4;
    void FUN_009B6690(unsigned);
    void FUN_009B6780(const Collection&);
};
// Copies the entries from another collection after resizing.
// FUNCTION: 0x009B6780
void Collection::FUN_009B6780(const Collection& other) {
    FUN_009B6690(other.unk4);
    for (unsigned i = 0; i < unk4; ++i) {
        Entry& src = other.unk0[i];
        Entry& dst = unk0[i];
        dst.unk0 = src.unk0;
        dst.unk4 = src.unk4;
        dst.unk8.FUN_00980E50(src.unk8);
        dst.unk14 = src.unk14;
        dst.unk18 = src.unk18;
    }
}

