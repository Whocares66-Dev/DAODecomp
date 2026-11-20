#include <string.h>
struct Entry { unsigned int value[3]; unsigned short id; unsigned short pad; };
struct Bucket { Entry* entries; unsigned int unk4; unsigned int count; };
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
// Looks up a string in a hash bucket and returns its identifier.
// FUNCTION: 0x00A0EA20
bool __fastcall FUN_00A0EA20(void* self, void*, const char* text, unsigned short* out) {
    unsigned int hash = 0x1505;
    unsigned int len = strlen(text);
    for (unsigned int i = 0; i < len; ++i) hash = hash * 33 + text[i];
    Bucket* bucket = (Bucket*)((char*)self + 0x10) + (hash & 0x7f);
    Entry* p = bucket->entries;
    Entry* end = p + bucket->count;
    while (p != end) {
        if (FUN_00A08DE0(p->value, text)) {
            ++*(unsigned int*)((char*)self + 0xc);
            *out = p->id;
            return true;
        }
        ++p;
    }
    return false;
}
