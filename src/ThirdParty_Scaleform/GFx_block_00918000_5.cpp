#include <windows.h>
#include "GFxResource.h"
#include "gfx/GMemory.h"
#include <stdlib.h>

class GFxMovieDefImpl {
public:
    int pad0[7];
    struct {
        int pad0[4];
        struct {
            virtual void vf00();
            virtual void vf04();
            virtual void vf08();
            virtual void vf0C();
            virtual void vf10();
            virtual void vf14();
            virtual void vf18();
            virtual void vf1C();
        } *unk10;
    } *unk1C;
    void FUN_00918570();
};

// Forwards to the virtual function at slot 0x1c.

struct RefData { int pad[2]; LONG refs; };
struct Source { RefData* data; int unk4; GFxResource* unk8; };
typedef struct { int unk0; RefData* unk4; int unk8; GFxResource* unkC; void* FUN_00918840(Source*, int); } Context;
// Copies reference state and increments the appropriate reference counts.

struct Entry {
    unsigned next;
    unsigned key;
    unsigned unk8;
};

struct Data {
    unsigned unk0;
    unsigned mask;
    Entry entries[1];
};

struct Table {
    Data* data;
    unsigned FUN_00918C50(const unsigned* key, unsigned bucket);
};

__forceinline unsigned Hash(const Entry* entry)
{
    unsigned i = 4;
    unsigned h = 0x1505;
    do {
        h *= 0x1003f;
        --i;
        h += reinterpret_cast<const unsigned char*>(entry)[i + 4];
    } while (i > 0);
    return h;
}

// Finds a key in the indexed hash chain.

class Object { public: const char* data; Object* FUN_0090F2A0(const char*); };
class Key;
class HashTable { public: bool FUN_00919FA0(Key*, int*); };
__forceinline bool Lookup(HashTable* table, const char* s, int* out) { Object key; bool result = table->FUN_00919FA0((Key*)key.FUN_0090F2A0(s), out); const char* obj = key.data; if (InterlockedExchangeAdd((LONG*)(obj + 8), -1) - 1 == 0) GMemory::Free((void*)obj); return result; }
// Parses a numeric index or looks up the supplied string.

// From src/ThirdParty_Scaleform/0x00918570_FUN_00918570.cpp
// FUNCTION: 0x00918570
void GFxMovieDefImpl::FUN_00918570()
{
    unk1C->unk10->vf1C();
}

// From src/ThirdParty_Scaleform/0x00918840_FUN_00918840.cpp
// FUNCTION: 0x00918840
void* Context::FUN_00918840(Source* src, int value) {
    unk0 = value;
    unk4 = src->data;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = src->unk4;
    unkC = src->unk8;
    if (!unk8 && unkC) unkC->AddRef();
    return this;
}

// From src/ThirdParty_Scaleform/0x00918C50_FUN_00918C50.cpp
// FUNCTION: 0x00918C50
unsigned Table::FUN_00918C50(const unsigned* key, unsigned bucket)
{
    Data* d = data;
    unsigned result = bucket;
    unsigned mask = d->mask;
    Entry* entry = &d->entries[bucket];
    if (entry->next != -2) {
        if ((Hash(entry) & mask) == bucket) {
            do {
                if ((Hash(entry) & mask) == bucket && entry->key == *key)
                    return result;
                result = entry->next;
                if (result == -1)
                    break;
                entry = &d->entries[result];
            } while (true);
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x0091A770_FUN_0091A770.cpp
// FUNCTION: 0x0091A770
bool FUN_0091A770(HashTable* table, const char* s, int* out, bool numeric) {
 const char* input = s;
 if (!input || !*input) return false;
 if (numeric) {
  bool digit = false;
  const char* p = input;
  do {
   char c = *p;
   if ((unsigned char)(c - '0') <= 9) digit = true;
   else if (((c != '+' && c != '-') || digit) && c != ' ' && c != '\t') break;
   ++p;
   if (!*p) {
    char* end = 0;
    unsigned int v = (unsigned int)strtod(input, &end);
    if (end != input && !*end) { *out = (int)v - 1; return true; }
    return false;
   }
  } while (true);
 }
 return Lookup(table, s, out);
}
