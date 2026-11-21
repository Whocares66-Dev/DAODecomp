struct GASValue {
    int unk0, unk4, unk8;
    void FUN_00980BA0(void*, unsigned char);
    void FUN_00980E00(const GASValue*, unsigned char);
    void FUN_00980E50(const GASValue&);
};
void __fastcall FUN_00980BF0(GASValue*);

struct Entry {
    int unk0, unk4;
    GASValue value;
    int unk14, unk18;
    __forceinline void init(int x, int y, GASValue* v) {
        unk0 = x;
        unk4 = y;
        value.FUN_00980E00(v, 0);
    }
};
struct Input { int* data; unsigned count; };
struct Array {
    Entry* data;
    unsigned count, capacity;
    void FUN_009B6690(unsigned);
    __forceinline void init() { data = 0; count = 0; capacity = 0; }
};
struct FUN_009B7790_owner {
    int unk0, unk4, unk8, unkC;
    Array entries;
    FUN_009B7790_owner* FUN_009B7790(int, int, Input*, int, int);
};

// Builds entries from the input array and supplied values.
// FUNCTION: 0x009B7790
FUN_009B7790_owner* FUN_009B7790_owner::FUN_009B7790(int p1, int p2, Input* p3, int p4, int p5) {
    unk0 = p1; unk4 = p2; unk8 = p4; unkC = p5;
    entries.init();
    entries.FUN_009B6690(p3->count);
    if (entries.count > 0) {
        p2 = 0;
        unsigned i = 0;
        do {
            GASValue temp;
            temp.FUN_00980BA0(0, 0);
            Entry item;
            item.init(p1, p3->data[i], &temp);
            Entry* dest = (Entry*)((char*)entries.data + p2);
            item.unk14 = p4;
            item.unk18 = p5;
            dest->unk0 = item.unk0;
            dest->unk4 = item.unk4;
            dest->value.FUN_00980E50(item.value);
            dest->unk14 = item.unk14;
            dest->unk18 = item.unk18;
            FUN_00980BF0(&item.value);
            FUN_00980BF0(&temp);
            p2 += 28;
            ++i;
        } while (i < entries.count);
    }
    return this;
}
