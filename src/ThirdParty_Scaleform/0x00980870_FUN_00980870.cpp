struct RefCounted { int pad[3]; int refs; };
struct Owner {
    void** table;
    RefCounted* FUN_00980540(void*, void*, void*, void*);
    RefCounted** FUN_00980870(RefCounted** out, void*** input);
};
// Copies the result of combining the two referenced entries and increments its reference count.
// FUNCTION: 0x00980870
RefCounted** Owner::FUN_00980870(RefCounted** out, void*** input) {
    void** table = this->table;
    Owner* target = (Owner*)table[1];
    RefCounted* value = target->FUN_00980540(table[0], table[5], (*input)[0], (*input)[5]);
    ++value->refs;
    *out = value;
    return out;
}


