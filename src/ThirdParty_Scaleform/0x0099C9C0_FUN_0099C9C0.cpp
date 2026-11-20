class RefObj { public: int pad[3]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value { char data[16]; void FUN_00983480(const Value*); };
struct Entry { int next; RefObj* node; Value value; };
struct Table {
    struct Data { int unk0; unsigned mask; Entry entries[1]; };
    Data* data;
    int FUN_0099B870(RefObj***, unsigned);
    void FUN_0099C2F0(RefObj***, unsigned);
    void FUN_0099C9C0(RefObj***);
};
// Replaces an existing hash entry's value or inserts a new entry.
// FUNCTION: 0x0099C9C0
void Table::FUN_0099C9C0(RefObj*** key) {
    RefObj* node = **key;
    unsigned hash = node->hash;
    Data* table = data;
    if (table) {
        int index = FUN_0099B870(key, table->mask & hash);
        if (index >= 0) {
            ++node->refs;
            RefObj** slot = &table->entries[index].node;
            RefObj* old = *slot;
            if (--old->refs == 0) old->FUN_009802B0();
            *slot = node;
            Value* value = (Value*)key[1];
            Value* target = (Value*)(slot + 1);
            target->FUN_00983480(value);
            target->data[1] = value->data[1];
            return;
        }
    }
    FUN_0099C2F0(key, hash);
}
