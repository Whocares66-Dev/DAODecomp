#include <string.h>
struct Entry { unsigned int value[3]; unsigned int result; };
struct Bucket { Entry* entries; unsigned int unk4; unsigned int count; };
struct Context { int unk0[3]; unsigned int hits; Bucket buckets[4096]; };
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
// Hashes a string and looks up its associated value.
// FUNCTION: 0x00A09060
bool __fastcall FUN_00A09060(Context* self, void*, const char* text, unsigned int* out) {
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i) hash = hash * 33 + text[i];
    Bucket* bucket = &self->buckets[hash & 0xfff];
    Entry* p = bucket->entries;
    Entry* end = p + bucket->count;
    while (p != end) {
        if (FUN_00A08DE0(p->value, text)) {
            ++self->hits;
            *out = p->result;
            return true;
        }
        ++p;
    }
    return false;
}
