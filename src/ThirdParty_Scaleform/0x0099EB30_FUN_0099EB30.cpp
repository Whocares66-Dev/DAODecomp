#include <string.h>
struct HashItem { const char* text; unsigned flags; };
class HashTable {
public:
    struct Data { unsigned unk0; unsigned mask; };
    Data* table;
    int FUN_0099EAD0(HashItem* item, unsigned value);
    int FUN_0099EB30(HashItem* item);
};
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
// Looks up a string item using a seeded hash and masked hash value.
// FUNCTION: 0x0099EB30
int HashTable::FUN_0099EB30(HashItem* item) {
    if (table == 0) return -1;
    const char* text = item->text;
    unsigned length = (unsigned)strlen(text);
    unsigned flags = item->flags;
    unsigned hash = FUN_0090F100((const unsigned char*)text, length, 0x1505);
    return FUN_0099EAD0(item, ((flags & 3) ^ hash) & table->mask);
}
