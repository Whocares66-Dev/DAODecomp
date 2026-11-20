struct Key { char* value; };
struct FUN_0090DA20_Type { char* value; bool Compare(const Key& other) const; };
struct Cmp {
    int pad0[4];
    FUN_0090DA20_Type k;
    int a14, a18, a1c, a20, a24;
    int FUN_00917A20(const Cmp& o) const;
};
// Equality of two records: fields 0x14,0x20,0x18,0x1c, the key at 0x10, then 0x24.
// FUNCTION: 0x00917A20
int Cmp::FUN_00917A20(const Cmp& o) const {
    if (a14 == o.a14 && a20 == o.a20 && a18 == o.a18 && a1c == o.a1c) {
        if (k.Compare(*(const Key*)&o.k) && a24 == o.a24)
            return 1;
    }
    return 0;
}
