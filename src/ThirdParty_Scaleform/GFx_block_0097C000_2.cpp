
namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned size) { return GMemory::Alloc(size); }
struct CopyTarget {
    unsigned a, b;
    double c, d, e;
    float f, g, h, i, j, k;
    CopyTarget(const CopyTarget& other) throw();
    CopyTarget& operator=(const CopyTarget& o) { a=o.a; b=o.b; c=o.c; d=o.d; e=o.e; f=o.f; g=o.g; h=o.h; i=o.i; j=o.j; k=o.k; return *this; }
};
struct FUN_0097C210_Class {
    char pad0[0x84];
    CopyTarget* unk84;
    void FUN_0097C210(const CopyTarget& other);
};
// Copies the supplied values into the existing or newly allocated object.

class GFxCharacter {
public:
    char* vfunction3();
};

class GFxASCharacter : public GFxCharacter {
public:
    char* FUN_0097DC20();
    char* vfunction3();
};

// Forwards to the character implementation when the specialized lookup fails.

struct Key { unsigned type, value; union { unsigned packed; struct { short part; unsigned char b, a; }; }; unsigned tail; };
struct Table { int unk0; unsigned mask; };
struct Lookup { Table* table; int FUN_0097C010(Key*, unsigned); };
typedef struct {
    char pad0[0x88];
    Lookup lookup;
    char* Find(Key* key);
    bool FUN_0097DF70(Key* key);
} Object;
// Looks up a key and reports whether its entry exists.
    __forceinline char* Object::Find(Key* key) {
        Key local;
        unsigned type = key->type;
        if (type == 0x40 || type == 0x80) {
            local.value = 0;
            local.part = 0;
            local.b = 0;
            local.a = 255;
            ((unsigned char*)&local.tail)[0] = 0;
            ((unsigned char*)&local.tail)[1] = 0;
        } else {
            local.packed = key->packed;
            local.value = key->value;
            local.tail = key->tail;
        }
        Table* table = lookup.table;
        local.type = type;

        if (table) {
            unsigned hash = local.value;
            if (type & 0x20000) hash ^= local.part;
            int index = lookup.FUN_0097C010(&local, table->mask & hash);
            if (index >= 0) {
                char* entry = (char*)table + index * 32 + 12;
                if (entry) return entry + 16;
            }
        }
        return 0;
    }

struct Tail {
    int a, b, c;
    void FUN_00924FF0(const void* p);
};
struct FUN_0097ECC0_Type {
    int value;
    int words[4];
    Tail tail;
    FUN_0097ECC0_Type(const int* p, int v);
};

namespace GMemory { void __stdcall Free(void* ptr); }

struct HStr {
    void* data;
    void FUN_00924320(int a);
};

struct HEntry {
    int hash;
    int pad[4];
    HStr str;
    int pad2[2];
};

struct HTable {
    int size;
    unsigned mask;
    HEntry entries[1];
};

struct HashSet {
    HTable* table;
    // Clears the hash table: destroys every used entry, frees the table.
    void FUN_0097F2A0();
};

unsigned FUN_0097B6A0(unsigned);
struct Data { unsigned mask, unk4, unk8, unkC; };
typedef struct {
public:
    void FUN_0097FB10(Data*, int);
    void FUN_0097FC40(Data*, int);
} UnknownObject;
// Calls the handler for each set bit in the mask.

struct ScaleformStringNode { const char* data; int unk4[3]; unsigned flags; int length; };
struct ScaleformStringRef { ScaleformStringNode* node; int GetLengthCached(); void SetValid() { node->flags |= 0x08000000; } };
class GUTF8Util { public: static int __stdcall GetLength(const char* utf8, int bytes); };
// Returns the cached byte length, computing it and marking it valid when needed.

struct CompareRecord { int pad[4]; unsigned hash; };
struct CompareData;
bool FUN_0097FEA0(const CompareRecord*, const CompareData*);
// Searches a chained hash bucket for a matching record.

struct FreeListBlock {
    void* block;
    int unk04;
    FreeListBlock* next;
    int unk0C;
    unsigned flags;
    unsigned size;
};

class FreeListOwner {
public:
    int unk00;
    FreeListBlock* head;
    void FUN_0097FE50(void* block, unsigned size);

    void FUN_0097FF40(FreeListBlock* entry);
};

// From src/ThirdParty_Scaleform/0x0097C210_FUN_0097C210.cpp
// FUNCTION: 0x0097C210
void FUN_0097C210_Class::FUN_0097C210(const CopyTarget& other) {
    if (unk84) *unk84 = other;
    else unk84 = new CopyTarget(other);
}

// From src/ThirdParty_Scaleform/0x0097DF50_FUN_0097DF50.cpp
// FUNCTION: 0x0097DF50
char* GFxASCharacter::vfunction3()
{
    char* result = FUN_0097DC20();
    if (result)
        return result + 8;
    return GFxCharacter::vfunction3();
}

// From src/ThirdParty_Scaleform/0x0097DF70_FUN_0097DF70.cpp
// FUNCTION: 0x0097DF70
bool Object::FUN_0097DF70(Key* key) { return Find(key) != 0; }

// From src/ThirdParty_Scaleform/0x0097ECC0_FUN_0097ECC0.cpp
// FUNCTION: 0x0097ECC0
FUN_0097ECC0_Type::FUN_0097ECC0_Type(const int* p, int v) : value(v) {
    words[0] = p[0]; words[1] = p[1]; words[2] = p[2]; words[3] = p[3];
    Tail* t = &tail;
    t->a = 0; t->b = 0; t->c = 0;
    t->FUN_00924FF0(p + 4);
}

// From src/ThirdParty_Scaleform/0x0097F2A0_FUN_0097F2A0.cpp
// FUNCTION: 0x0097F2A0
void HashSet::FUN_0097F2A0()
{
    if (table) {
        unsigned n = table->mask;
        for (unsigned i = 0; i <= n; i++) {
            HEntry* p = (HEntry*)((char*)table + 8 + i * 0x20);
            if (p->hash != -2) {
                p->str.FUN_00924320(0);
                if (p->str.data)
                    GMemory::Free(p->str.data);
                p->hash = -2;
            }
        }
        GMemory::Free(table);
        table = 0;
    }
}

// From src/ThirdParty_Scaleform/0x0097FC40_FUN_0097FC40.cpp
// FUNCTION: 0x0097FC40
void UnknownObject::FUN_0097FC40(Data* data, int arg)
{
    unsigned count = (unsigned char)FUN_0097B6A0(data->mask);
    if (count == 1) {
        FUN_0097FB10(data, arg);
        return;
    }
    unsigned i = 0;
    unsigned bit = 1;
    while (i < count) {
        if (data->mask & bit) {
            ++i;
            Data copy = *data;
            copy.mask = bit;
            FUN_0097FB10(&copy, arg);
        }
        bit *= 2;
    }
}

// From src/ThirdParty_Scaleform/0x0097FCF0_FUN_0097FCF0.cpp
// FUNCTION: 0x0097FCF0
int ScaleformStringRef::GetLengthCached()
{
    int bytes = node->length;
    if ((node->flags & 0x08000000) != 0)
        return bytes;
    int length = GUTF8Util::GetLength(node->data, bytes);
    if (length != bytes)
        return length;
    SetValid();
    return length;
}

// From src/ThirdParty_Scaleform/0x0097FED0_FUN_0097FED0.cpp
// FUNCTION: 0x0097FED0
unsigned __fastcall FUN_0097FED0(unsigned** self, void*, const CompareData* key, unsigned bucket)
{
    unsigned* table = *self;
    unsigned* entry = table + 2 + bucket * 2;
    unsigned index = bucket;
    if (*entry != (unsigned)-2 && (((CompareRecord*)entry[1])->hash & table[1]) == bucket) {
        for (;;) {
            if ((((CompareRecord*)entry[1])->hash & table[1]) == bucket && FUN_0097FEA0((CompareRecord*)entry[1], key))
                return index;
            index = *entry;
            if (index == (unsigned)-1) break;
            table = *self;
            entry = table + 2 + index * 2;
        }
    }
    return (unsigned)-1;
}

// From src/ThirdParty_Scaleform/0x0097FF40_FUN_0097FF40.cpp
// FUNCTION: 0x0097FF40
void FreeListOwner::FUN_0097FF40(FreeListBlock* entry) {
    if (entry->block != 0) {
        if ((entry->flags & 0x40000000) == 0) {
            FUN_0097FE50(entry->block, entry->size);
        }
        entry->block = 0;
    }
    entry->next = head;
    head = entry;
}
