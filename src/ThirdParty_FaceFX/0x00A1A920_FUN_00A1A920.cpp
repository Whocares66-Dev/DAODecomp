#include <string.h>
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
struct Entry { unsigned int key[3]; unsigned int value; };
struct Bucket { Entry* entries; unsigned int unk4; unsigned int count; };
struct Table { int unk0[3]; int hits; Bucket buckets[2048]; };
// Looks up a string in a hashed table and returns its stored value.
// FUNCTION: 0x00A1A920
bool __fastcall FUN_00A1A920(Table* self, void*, const char* text, unsigned int* out) {
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i) hash = text[i] + hash * 33;
    Bucket* bucket = &self->buckets[hash & 0x7ff];
    Entry* entry = bucket->entries;
    Entry* end = entry + bucket->count;
    for (; entry != end; ++entry) {
        if (FUN_00A08DE0(entry->key, text)) {
            ++self->hits;
            *out = entry->value;
            return true;
        }
    }
    return false;
}

