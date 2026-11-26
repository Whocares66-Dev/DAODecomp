#include <intrin.h>

namespace GMemory { void __stdcall Free(void* ptr); }
struct Target;
struct Ops {
    void (__fastcall *f0)(Target* self);
    void (__fastcall *f1)(Target* self, int arg);
};
struct Target {
    char pad0[8];
    Ops* ops;
    char pad1[0x4c];
    unsigned char FUN_009B3C90(unsigned offset);
};
struct Counted { int refs; char flag; };
struct Holder {
    char pad0[0x54];
    Counted* counted;
    Target* target;
    unsigned char Run(unsigned offset);
};

// Runs a query on the target with its ops bracketed; 0 if no target.

struct State { int pad[6]; int* args; int argCount;  };
void __cdecl FUN_009333D0(int*, const char*);
struct FUN_00934200Class { bool FUN_00934200(unsigned); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
typedef char* (__thiscall *Lookup)(State*, unsigned);
struct Reader { int FUN_00983C00(int*); };
struct Output { void FUN_00983360(); };

// Checks a key code and stores the resulting boolean.

struct Ref { int unk0, unk4, unk8, unkC; unsigned hash; };
struct RefHolder { int state; Ref* target; int rest[3]; void Release(); };
struct FUN_00933D40_T { FUN_00933D40_T* FUN_00933D40(const int*); };
void __fastcall FUN_009808A0(int*);
struct Table { int count; unsigned mask; RefHolder entries[1]; };
struct Key { Ref* ref; };
__forceinline bool Equal(Ref* const& r, Key* k) { if (!r->unk8) FUN_009808A0((int*)r); return k->ref->unk8 == r->unk8; }
// Removes a matching entry from the hash table and repairs its chain.

struct RefObj {
    int pad[3];
    int refs;
    void FUN_009802B0();
};

struct Elem {
    int value;
    RefObj* p;
};

struct ElemArray {
    Elem* data;
    int size;
    void FUN_00934CD0(int n);
    __forceinline Elem* AppendSlot(int count) {
        FUN_00934CD0(count);
        return &data[size - 1];
    }
};

struct GASAsFunctionObject {
    char pad[0x54];
    ElemArray arr;
    Elem* FUN_00935CC0(int value, RefObj** source);
};

// Appends an (int, ref-counted pointer) element to the array at +0x54.

struct Entry { int a, b, c; };
struct ScaleformEntryList {
    int pad0[0x2d];
    struct Container { int* entries; int FUN_00934B50(int last); } container;
    int count;
    int* FUN_00936190(int* __restrict out);
};

// Copies the current 12-byte entry, then removes it from the entry list.

struct GArrayDataBase {
    unsigned int* data;
    unsigned int size;
    unsigned int capacity;
    void Resize(unsigned int newSize);
    GArrayDataBase* CopyFrom(const GArrayDataBase* other);
};

struct Cursor {
    unsigned char* current;
    int unk4;
    unsigned char* end;
    void FUN_00925520();
};
struct Object936F50 {
    int pad0[2];
    Cursor cursor;
    void FUN_00936F50(const double* value);
};

struct CursorRef { unsigned current; unsigned capacity; void FUN_00925520(); };
struct Item { unsigned char type; int unk04; int pad08; int refCount; };
struct ItemHandle { Item* ptr; };
struct FUN_00936F80_this {
    int pad0[2]; unsigned current; int pad0c; unsigned capacity;
    void FUN_00936F80(ItemHandle* item);
};

class GASAsFunctionObject;

// Caller 0x0093DF70 supplies both fields by reference.
struct HashPair {
    GASAsFunctionObject* const& key;
    const unsigned& value;
};

__forceinline void* operator new(unsigned, void* address) throw() {
    return address;
}

struct HashObject {
    int next;
    GASAsFunctionObject* key;
    unsigned value;

    __forceinline HashObject(const HashObject& other) throw()
        : next(other.next), key(other.key), value(other.value) {}

    unsigned FUN_00961670(unsigned mask);
};

struct HashData {
    unsigned count;
    unsigned mask;
    HashObject entries[1];
};

struct HashTable {
    HashData* data;
    void FUN_00935940(unsigned capacity);
    void FUN_00937030(const HashPair& pair, unsigned hash);
};

// Inserts a pair into the hash table, relocating an occupied entry when necessary.

// From src/ThirdParty_Scaleform/0x00934280_FUN_00934280.cpp
// FUNCTION: 0x00934280
unsigned char Holder::Run(unsigned offset) {
    if (target && !counted->flag) {
        Counted* c = counted;
        if (c) {
            if (--c->refs == 0)
                GMemory::Free(c);
        }
        counted = 0;
        target = 0;
    }
    Target* t = target;
    if (t) {
        t->ops->f0(t);
        t->ops->f0(t);
        t->ops->f1(t, 0);
        unsigned char r = t->FUN_009B3C90(offset);
        t->ops->f1(t, 0);
        return r;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00934320_FUN_00934320.cpp
// FUNCTION: 0x00934320
void FUN_00934320(State* self) {
 if (self->argCount < 1) { FUN_009333D0(self->args, "Error: KeyIsDown needs one Argument (the key code)\n"); return; }
 int result = ((Reader*)((Lookup)FUN_00983430)(self, 0))->FUN_00983C00(self->args);
 FUN_00934200Class* state = self->pad[2] ? (FUN_00934200Class*)(self->pad[2] - 0x10) : 0;
 bool down = state->FUN_00934200(result);
 Output* output = (Output*)self->pad[1];
 output->FUN_00983360();
 ((char*)output)[4] = down;
 ((char*)output)[0] = 2;
}

// From src/ThirdParty_Scaleform/0x00934E40_FUN_00934E40.cpp
// FUNCTION: 0x00934E40
void __fastcall FUN_00934E40(Table** self, void*, Key** key) {
 Table* t = *self;
 if (!t) return;
 unsigned current = (*key)->ref->hash & t->mask;
 RefHolder* e = &t->entries[current];
 if (e->state == -2 || (e->target->hash & t->mask) != current) return;
 unsigned bucket = current, prev = -1;
 do {
  if ((e->target->hash & t->mask) == bucket) {
   if (Equal(e->target, *key)) {
    if (bucket == current) {
     if (e->state != -1) {
      RefHolder* n = &(*self)->entries[e->state];
      e->Release();
      ((FUN_00933D40_T*)e)->FUN_00933D40((const int*)n);
      e = n;
     }
    } else {
     (*self)->entries[prev].state = e->state;
    }
    e->Release();
    --(*self)->count;
    return;
   }
  }
  prev = current;
  current = e->state;
  if (current == -1) return;
  t = *self;
  e = &t->entries[current];
 } while (true);
}

// From src/ThirdParty_Scaleform/0x00935CC0_FUN_00935CC0.cpp
// FUNCTION: 0x00935CC0
Elem* GASAsFunctionObject::FUN_00935CC0(int value, RefObj** source) {
    Elem* e = arr.AppendSlot(arr.size + 1);
    e->value = value;
    RefObj* n = *source;
    n->refs++;
    RefObj* o = e->p;
    if (--o->refs == 0)
        o->FUN_009802B0();
    e->p = n;
    return e;
}

// From src/ThirdParty_Scaleform/0x00936190_FUN_00936190.cpp
// FUNCTION: 0x00936190
int* ScaleformEntryList::FUN_00936190(int* __restrict out) {
    int index = count;
    Entry* entry = (Entry*)(container.entries + index * 3 - 3);
    *(Entry*)out = *entry;
    container.FUN_00934B50(index - 1);
    return out;
}

// From src/ThirdParty_Scaleform/0x009362A0_FUN_009362A0.cpp
// FUNCTION: 0x009362A0
GArrayDataBase* GArrayDataBase::CopyFrom(const GArrayDataBase* other) {
    data = 0;
    size = 0;
    capacity = 0;
    Resize(other->size);
    for (unsigned int i = 0; i < size; ++i)
        data[i] = other->data[i];
    return this;
}

// From src/ThirdParty_Scaleform/0x00936F50_FUN_00936F50.cpp
// FUNCTION: 0x00936F50
void Object936F50::FUN_00936F50(const double* value)
{
    cursor.current += 0x10;
    if (cursor.current >= cursor.end)
        cursor.FUN_00925520();
    unsigned char* item = cursor.current;
    if (item) {
        *(double*)(item + 4) = *value;
        *item = 3;
    }
}

// From src/ThirdParty_Scaleform/0x00936F80_FUN_00936F80.cpp
// FUNCTION: 0x00936F80
void FUN_00936F80_this::FUN_00936F80(ItemHandle* item)
{
    current += 0x10;
    if (current >= capacity)
        ((CursorRef*)&current)->FUN_00925520();
    Item* p = *(Item**)&current;
    if (p) {
        p->type = 5;
        Item* ref = item->ptr;
        p->unk04 = (int)ref;
        ++ref->refCount;
    }
}

// From src/ThirdParty_Scaleform/0x00937030_FUN_00937030.cpp
// FUNCTION: 0x00937030
void HashTable::FUN_00937030(const HashPair& pair, unsigned hash) {
    if (!data) {
        FUN_00935940(8);
    } else if (data->count * 5 > data->mask * 4 + 4) {
        FUN_00935940(data->mask * 2 + 2);
    }

    HashData* initial = data;
    unsigned index = static_cast<const volatile unsigned&>(hash);
    index &= initial->mask;
    ++initial->count;

    HashData* d = data;
    HashObject* entry = &d->entries[index];
    if (entry->next == -2) {
        GASAsFunctionObject* key = pair.key;
        unsigned value = pair.value;
        entry->next = -1;
        _ReadWriteBarrier();
        entry->key = key;
        entry->value = value;
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & d->mask;
    } while (d->entries[freeIndex].next != -2);
    HashObject* freeEntry = &d->entries[freeIndex];
    const unsigned mask = d->mask;
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&entry->key);
    unsigned count = sizeof(entry->key);
    unsigned result = 0x1505;
    do {
        unsigned byte = bytes[count - 1];
        result *= 0x1003f;
        --count;
        result += byte;
    } while (count > 0);
    if ((result & mask) == index) {
        if (freeEntry) {
            freeEntry->next = entry->next;
            GASAsFunctionObject* key = static_cast<GASAsFunctionObject* const volatile&>(entry->key);
            freeEntry->key = key;
            freeEntry->value = entry->value;
        }
        entry->key = pair.key;
        entry->value = pair.value;
        _ReadWriteBarrier();
        entry->next = freeIndex;
    } else {
        unsigned prevIndex = entry->FUN_00961670(mask);
        HashObject* prev = &d->entries[prevIndex];
        while (prev->next != index)
            prev = &d->entries[prev->next];
        new (freeEntry) HashObject(*entry);
        prev->next = freeIndex;
        entry->key = pair.key;
        entry->value = pair.value;
        static_cast<volatile int&>(entry->next) = -1;
    }
}
