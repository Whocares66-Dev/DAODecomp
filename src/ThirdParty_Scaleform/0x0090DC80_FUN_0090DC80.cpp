#include <string.h>
struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct RCPtr { StringData* p; };
struct Pair { RCPtr* key; void* value; };
struct Entry { int next; StringData* key; int unk8, unkC, unk10; };
struct TableData { int unk0; unsigned mask; Entry entries[1]; };
struct Table { TableData* data; int FUN_0090DC80(const Pair*, unsigned); };
struct HashInput { const unsigned char* text; unsigned len; };
unsigned __stdcall FUN_0090F100(HashInput, unsigned);
__forceinline unsigned Hash(StringData* s) { HashInput h; h.len = s->length & 0x7fffffff; h.text = s->text; return FUN_0090F100(h, 0x1505); }
// Searches a bucket chain for a matching string key.
// FUNCTION: 0x0090DC80
int Table::FUN_0090DC80(const Pair* pair, unsigned bucket) {
    unsigned index = bucket;
    Entry* entry = &data->entries[index];
    unsigned mask;
    if (entry->next == -2 || ((mask = data->mask), (Hash(entry->key) & mask) != bucket)) return -1;
    do {
        mask = data->mask;
        if ((Hash(entry->key) & mask) == bucket && strcmp((const char*)entry->key->text, (const char*)pair->key->p->text) == 0) return index;
        index = entry->next;
        if (index == -1) return -1;
        entry = &data->entries[index];
    } while (true);
}


