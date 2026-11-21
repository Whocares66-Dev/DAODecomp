struct Entry { unsigned flags:31; unsigned small:1; int pad[3]; int value; __forceinline bool IsSmall() const { return small != 0; } };
__forceinline float Read(Entry* e) { return e->IsSmall() ? (float)e->value : (float)e->value; }
struct Data { Entry** entries; unsigned count; int pad[3]; unsigned index; };
// Returns the difference between the selected and first entry values.
// FUNCTION: 0x009AF500
unsigned __fastcall FUN_009AF500(Data* p) {
    float value = 0.0f;
    unsigned index = p->index;
    if (index != 0 && index < p->count && (int)index >= 0 && p->count > 0) {
        Entry* e = p->entries[index];
        float a = Read(e);
        float b = Read(p->entries[0]);
        value = a - b;
    }
    return (unsigned)value;
}
