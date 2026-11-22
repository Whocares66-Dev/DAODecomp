struct Value {
    unsigned key;
    int unk4;
    int unk8;
    void FUN_00980C30(unsigned char value);
};
struct Variant { char type; char pad1[3]; Value value; };
struct Entry { int status; int unk4; Variant value; };
struct Data { int unk0; unsigned mask; Entry entries[1]; };
struct TableData { int unk0; unsigned mask; };
struct Table { TableData* data; unsigned FUN_00918C50(const unsigned*, unsigned); };
struct Context { int pad0[4]; Data* data; int unk14; int unk18; Table table; };
struct Iterator {
    Data** owner; unsigned index;
    __forceinline bool AtEnd() const {
        return owner == 0 || *owner == 0 || index > (*owner)->mask;
    }
};
__forceinline Iterator Begin(Data** p) {
    Iterator it;
    it.owner = p;
    if (!*p) { it.owner = 0; it.index = 0; }
    else {
        unsigned n = (*p)->mask;
        it.index = 0;
        Entry* e = (*p)->entries;
        do { if (e->status != -2) break; ++it.index; ++e; } while (it.index <= n);
    }
    return it;
}
// Traverses live entries and sets referenced values when their keys occur in the table.
// FUNCTION: 0x00938D10
void __fastcall FUN_00938D10(Context* self) {
    Iterator it = Begin(&self->data);
    for (;;) {
        if (it.AtEnd()) { self->unk18 = 0; return; }
        Variant* e = &(*it.owner)->entries[it.index].value;
        if (e->type == 8 || e->type == 11) {
            unsigned key = e->value.key;
            TableData* t = self->table.data;
            if (t) {
                unsigned hash = 0x1505;
                unsigned j = 4;
                do {
                    hash *= 0x1003f;
                    --j;
                    hash += ((unsigned char*)&key)[j];
                } while (j > 0);
                int index = self->table.FUN_00918C50(&key, t->mask & hash);
                if (index >= 0) {
                    int* found = (int*)((char*)t + (index * 3 + 3) * 4);
                    if (found && found + 1) e->value.FUN_00980C30(1);
                }
            }
        }
        unsigned n = (*it.owner)->mask;
        if (it.index <= n && ++it.index <= n) {
            do { if ((*it.owner)->entries[it.index].status != -2) break; ++it.index; } while (it.index <= n);
        }
    }
}
