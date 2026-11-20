#include <string.h>
struct Entry {
    char pad[12];
    int refs;
    void FUN_009808A0();
    void FUN_009802B0();
};
struct Table {
    Entry* FUN_00980310(const char*, unsigned, unsigned);
};
extern const char* DAT_00C1A930[139];
// Replaces each string in the table with a reference-counted entry.
// FUNCTION: 0x009B5C80
void __fastcall FUN_009B5C80(Entry** entries) {
    ptrdiff_t offset = (char*)entries - (char*)DAT_00C1A930;
    Table* table = (Table*)(entries + 139);
    unsigned i = 0;
    do {
        const char* s = *(const char**)((char*)DAT_00C1A930 + i);
        Entry* e = table->FUN_00980310(s, strlen(s), 0x80000000);
        ++e->refs;
        *(Entry**)((char*)DAT_00C1A930 + i + offset) = e;
        ++e->refs;
        e->FUN_009808A0();
        if (--e->refs == 0) e->FUN_009802B0();
        i += 4;
    } while (i < 0x22c);
}


