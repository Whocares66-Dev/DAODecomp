#include <windows.h>
#include <math.h>

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int unk0, unk4; LONG count; };
struct Value { Ref* ref; int a,b,c,d; };
struct Handler { virtual void f0(); virtual void f1(); virtual void f2(Value*); };
struct Data { int pad[7]; Handler* handler; };
struct Object { int pad[6]; Data* data; void FUN_00918270(Ref**, int*); };
// Copies a reference and four values into a temporary and forwards it to the handler.

float FUN_00915B20(float);
class GFxMovieDefImpl {
public:
    char pad0[0x1c];
    struct { char pad0[0x10]; struct { char pad0[0x1c]; struct { char pad0[0x2c]; float unk2C; char pad30[4]; float unk34; } *unk1C; } *unk10; } *unk1C;
    float FUN_009184E0();
};
__forceinline float difference(const float* p) { return p[2] - p[0]; }
// Returns the rounded-up transformed difference of two stored values.

struct RefData { int unk0; int unk4; LONG unk8; };
struct Object009188C0 {
    int unk0;
    RefData* unk4;
    char unk8;
    Object009188C0(const Object009188C0& other);
};
// Copies the fields and increments the shared reference count.

struct Entry { unsigned next, key, unk8, unkC; };
struct Table { unsigned unk0, mask; Entry entries[1]; };
typedef struct { Table* table; unsigned FUN_009188F0(unsigned* key, unsigned index); } HashTable;
// Searches the indexed chain for a matching key.

class GLock { public: int opaque; void Lock(); void Unlock(); };
class Item { public: int opaque[3]; void FUN_004172D0(int value); };
class Waiter { public: int pad0[0x10]; int value40; char pad44[0xa0]; GLock lock; char padE8[0x10]; Item first; Item second; int value110; void FUN_00917260(int first, int second); void FUN_00918CF0(); };

struct HashNode { unsigned flags; };
struct HashThing { HashNode* node; unsigned mask; };
struct InputThing { HashThing* thing; };
struct ResultThing { void* owner; int index; };
struct ThisThing {
    HashThing* hash;
    int FUN_00918960(InputThing*, unsigned);
    ResultThing* FUN_00918F60(ResultThing*, InputThing*);
};
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
// Hashes the input key and returns its matching index and owner, or an empty result.

class GFxResourceData {
public:
    void FUN_0091A950(int a, int b, int c);
};

class GFxMovieDataDef {
public:
    int pad0[7];
    GFxResourceData* resourceData;
    void vfunction13(int a, int b, int c);
};

// From src/ThirdParty_Scaleform/0x00918270_FUN_00918270.cpp
// FUNCTION: 0x00918270
void Object::FUN_00918270(Ref** ref, int* values) {
    if (data->handler) {
        Handler* h = data->handler;
        int d=values[3], c=values[2], b=values[1], a=values[0];
        Value v; v.ref=*ref; InterlockedExchangeAdd(&v.ref->count, 1);
        v.a=a; v.b=b; v.c=c; v.d=d;
        h->f2(&v);
        Ref* r = v.ref; if (InterlockedExchangeAdd(&r->count, -1) - 1 == 0) GMemory::Free(r);
    }
}

// From src/ThirdParty_Scaleform/0x009184E0_FUN_009184E0.cpp
// FUNCTION: 0x009184E0
float GFxMovieDefImpl::FUN_009184E0() {
    float v = FUN_00915B20(difference(&unk1C->unk10->unk1C->unk2C));
    return (float)ceil((double)v);
}

// From src/ThirdParty_Scaleform/0x009188C0_FUN_009188C0.cpp
// FUNCTION: 0x009188C0
Object009188C0::Object009188C0(const Object009188C0& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->unk8, 1);
    unk8 = other.unk8;
}

// From src/ThirdParty_Scaleform/0x009188F0_FUN_009188F0.cpp
// FUNCTION: 0x009188F0
unsigned HashTable::FUN_009188F0(unsigned* key, unsigned index) {
    unsigned current = index;
    Table* t = table;
    Entry* e = &t->entries[current];
    if (e->next != (unsigned)-2 && ((e->key >> 8 ^ e->key) & t->mask) == index) {
        do {
            if (((e->key >> 8 ^ e->key) & t->mask) == index && e->key == *key) return current;
            current = e->next;
            if (current == (unsigned)-1) break;
            e = &t->entries[current];
        } while (true);
    }
    return (unsigned)-1;
}

// From src/ThirdParty_Scaleform/0x00918CF0_FUN_00918CF0.cpp
// FUNCTION: 0x00918CF0
void Waiter::FUN_00918CF0() { lock.Lock(); first.FUN_004172D0(value40); second.FUN_004172D0(value40); value110 = 0; lock.Unlock(); FUN_00917260(value40, 2); }

// From src/ThirdParty_Scaleform/0x00918F60_FUN_00918F60.cpp
// FUNCTION: 0x00918F60
ResultThing* ThisThing::FUN_00918F60(ResultThing* out, InputThing* input) {
    if (hash != 0) {
        HashNode* node = input->thing->node;
        unsigned flags = node->flags;
        const unsigned char* __restrict text = (const unsigned char*)node + 12;
        unsigned hashValue = FUN_0090F100(text, flags & 0x7fffffff, 0x1505);
        unsigned mask = hash->mask;
        int index = FUN_00918960(input, mask & hashValue);
        if (index >= 0) {
            out->owner = this;
            out->index = index;
            return out;
        }
    }
    out->owner = 0;
    out->index = 0;
    return out;
}

// From src/ThirdParty_Scaleform/0x0091B6A0_FUN_0091B6A0.cpp
// FUNCTION: 0x0091B6A0
void GFxMovieDataDef::vfunction13(int a, int b, int c) {
    resourceData->FUN_0091A950(a, b, c);
}
