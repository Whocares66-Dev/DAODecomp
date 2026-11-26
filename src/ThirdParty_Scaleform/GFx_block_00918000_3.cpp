#include <windows.h>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

class GFxMovieDataDef {
public:
    ~GFxMovieDataDef();
    GFxMovieDataDef* vfunction1(unsigned char flags);
};

struct Node;
struct GFxMovieDefImpl {
    char pad0[0x1c];
    Node* unk1C;
    float vfunction9();
};
struct Node {
    char pad0[0x10];
    struct Inner* unk10;
};
struct Inner {
    char pad0[0x1c];
    struct Value* unk1C;
};
struct Value {
    char pad0[0x3c];
    float unk3C;
};

typedef struct {
    int unk0;
    LONG unk4;
    LONG unk8;
} RefCounted;

typedef struct {
    int unk0;
    RefCounted* unk4;
    int unk8;
    void* FUN_00918890(const int* other);
} Object;

// Copies three fields and increments the shared object's reference count.

struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct Entry { unsigned next; StringData* value; int unk8, unkC; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
struct FUN_00918960_Class { Table* table; unsigned FUN_00918960(StringData*** key, unsigned original); };
struct HashText { const unsigned char* text; };
unsigned __stdcall FUN_0090F100(HashText, unsigned, unsigned);
int __stdcall FUN_0090F000(const char*, const char*);
// Finds a string in a hash chain.

struct RefHandle { RefHandle* Assign(const RefHandle&); };
struct HashNode { unsigned flags; };
struct HashThing { HashNode* node; unsigned mask; };
struct InputThing { HashNode* thing; };
struct ThisThing {
    HashThing* hash;
    int FUN_00918960(InputThing**, unsigned);
    bool FUN_00919F30(InputThing*, RefHandle*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Finds a key and copies its associated handle when requested.

struct GLock {
    void Lock();
    void Unlock();
};
struct ScaleformObject {
    int pad0[28];
    int unk70;
    int pad74[28];
    GLock lock;
    unsigned char FUN_0091A950(int a, int b, int c);
};
unsigned char FUN_0091A770(void* context, int a, int b, int c);

// Forwards the request to FUN_0091A770, locking around it when the state is below 2.

// From src/ThirdParty_Scaleform/0x00918300_FUN_00918300.cpp
// FUNCTION: 0x00918300
GFxMovieDataDef* GFxMovieDataDef::vfunction1(unsigned char flags)
{
    this->GFxMovieDataDef::~GFxMovieDataDef();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x009184D0_FUN_009184D0.cpp
// FUNCTION: 0x009184D0
float GFxMovieDefImpl::vfunction9() {
    return unk1C->unk10->unk1C->unk3C;
}

// From src/ThirdParty_Scaleform/0x00918890_FUN_00918890.cpp
// FUNCTION: 0x00918890
void* Object::FUN_00918890(const int* other)
{
    unk0 = other[0];
    unk4 = (RefCounted*)other[1];
    InterlockedExchangeAdd(&unk4->unk8, 1);
    unk8 = other[2];
    return this;
}

// From src/ThirdParty_Scaleform/0x00918960_FUN_00918960.cpp
// FUNCTION: 0x00918960
unsigned FUN_00918960_Class::FUN_00918960(StringData*** key, unsigned original) {
    unsigned index = original;
    Table* t = table;
    Entry* entry = &t->entries[index];
    if (entry->next != 0xfffffffe) {
        StringData* value = entry->value;
        unsigned mask = t->mask;
        unsigned length = value->length & 0x7fffffff;
        HashText text = { value->text };
        if ((FUN_0090F100(text, length, 0x1505) & mask) == original) {
            do {
                value = entry->value;
                length = value->length & 0x7fffffff;
                mask = table->mask;
                text.text = value->text;
                if ((FUN_0090F100(text, length, 0x1505) & mask) == original) {
                    const char* rhs = (char*)(**key)->text;
                    const char* lhs = (char*)entry->value->text;
                    if (FUN_0090F000(lhs, rhs) == 0) return index;
                }
                index = entry->next;
                if (index == 0xffffffff) break;
                entry = &table->entries[index];
            } while (true);
        }
    }
    return 0xffffffff;
}

// From src/ThirdParty_Scaleform/0x00919F30_FUN_00919F30.cpp
// FUNCTION: 0x00919F30
bool ThisThing::FUN_00919F30(InputThing* input, RefHandle* out) {
    InputThing* key = input;
    (InputThing* volatile&)input = key;
    if (hash) {
        HashNode* node = key->thing;
        unsigned flags = node->flags;
        const unsigned char* __restrict text = (const unsigned char*)node + 12;
        unsigned value = FUN_0090F100(text, flags & 0x7fffffff, 0x1505);
        unsigned mask = hash->mask;
        int index = FUN_00918960(&input, mask & value);
        if (index >= 0) {
            RefHandle* entry = (RefHandle*)((char*)hash + 12 + index * 16);
            if (entry) {
                if (out) out->Assign(*(RefHandle*)((char*)entry + 4));
                return true;
            }
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0091A950_FUN_0091A950.cpp
// FUNCTION: 0x0091A950
unsigned char ScaleformObject::FUN_0091A950(int a, int b, int c) {
    if (unk70 >= 2)
        return FUN_0091A770((char*)this + 0x114, a, b, c);
    lock.Lock();
    unsigned char result = FUN_0091A770((char*)this + 0x114, a, b, c);
    lock.Unlock();
    return result;
}
