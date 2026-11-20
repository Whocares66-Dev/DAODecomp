#include <string.h>
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
struct FxEntry { unsigned int value[4]; };
struct FxBucket { FxEntry* entries; unsigned int unk4; unsigned int count; };
struct FxTable { char pad0[12]; unsigned int count; FxBucket buckets[2048]; };
// Searches a hashed bucket for a matching string and increments the match count.
// FUNCTION: 0x00A1A9C0
bool __fastcall FUN_00A1A9C0(FxTable* table, void*, const char* text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxBucket* bucket = &table->buckets[hash & 0x7ff];
    FxEntry* entry = bucket->entries;
    FxEntry* end = entry + bucket->count;
    for (; entry != end; ++entry) {
        if (FUN_00A08DE0(entry->value, text)) {
            ++table->count;
            return true;
        }
    }
    return false;
}


