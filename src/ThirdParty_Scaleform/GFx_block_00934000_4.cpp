#include <new>

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct RefObj {
    char pad0[12];
    int refs;
    void FUN_009802B0();
};

struct Element {
    RefObj* ptr;

    __forceinline Element(const Element& other) : ptr(other.ptr) {
        ++ptr->refs;
    }

    __forceinline ~Element() {
        RefObj* object = ptr;
        if (--object->refs == 0)
            object->FUN_009802B0();
    }
};

struct Data {
    Element* data;
    unsigned size;
    unsigned packedCapacity;
    Element defaultValue;

    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1) {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned&>(packedCapacity) = packedCapacity & 0xc0000000;
        Element* ptr = static_cast<Element* volatile&>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }

    void FUN_00985E80(unsigned requested);
    void FUN_00934A90(unsigned count);
};

// Resizes the array, releasing removed references and copying the default reference into new entries.

struct Key { char pad[16]; unsigned hash; };
struct RefHolder { int state; Key* target; int rest[3]; void Release(); };
struct FUN_00933D40_T { FUN_00933D40_T* FUN_00933D40(const int*); };
struct Table { int count; unsigned mask; RefHolder entries[1]; };
struct FUN_00935810_T { Table* table; void FUN_00935810(Key** key); };
// Removes a matching entry from a chained hash table.

typedef struct { void (__fastcall *unk0)(void*); void (__fastcall *unk4)(void*, int); } Vtable;
typedef struct { int unk0, unk4; Vtable* unk8; } Object;
typedef struct { Object* unk0; char unk4; int unk8; } Entry;
typedef struct {
    Entry* unk0; int unk4;
    void FUN_00934BF0(int);
    void FUN_009361D0(Entry*);
} Array;
// Appends an entry and updates its reference count.

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
};
struct Node { int entries[32]; Node* next; };
struct State { int* current; Node* last; int* end; int* previous; GArrayDataBase<Node*> array; Node* freeNodes; };
// Removes the last entry or returns the last array block to the free list.

struct Cursor {
    unsigned position;
    unsigned unk4;
    void FUN_00925520();
};

struct Owner {
    int pad[2];
    Cursor cursor;
    unsigned limit;
    void FUN_00936FF0(float* value);
};

// From src/ThirdParty_Scaleform/0x00934A90_FUN_00934A90.cpp
// FUNCTION: 0x00934A90
void Data::FUN_00934A90(unsigned count) {
    unsigned oldSize = size;
    size = count;
    for (unsigned i = count; i < oldSize; ++i)
        data[i].~Element();

    unsigned capacity = packedCapacity & 0x3fffffff;
    if (!count) {
        ReserveZero(count);
    } else if (size > capacity || size <= (capacity >> 1)) {
        FUN_00985E80((size >> 2) + size);
    }
    for (unsigned i = oldSize; i < count; ++i)
        new (data + i) Element(defaultValue);
}

// From src/ThirdParty_Scaleform/0x00935810_FUN_00935810.cpp
// FUNCTION: 0x00935810
void FUN_00935810_T::FUN_00935810(Key** key) {
    Table* t = table;
    if (!t) return;
    Key* k = *key;
    unsigned mask = t->mask;
    unsigned hash = k->hash & mask;
    unsigned i = hash;
    register RefHolder* entry = &t->entries[i];
    if (entry->state == -2 || (entry->target->hash & mask) != hash) return;
    *(volatile unsigned*)&key = hash;
    unsigned prev = -1;
    while ((entry->target->hash & mask) != (unsigned)key || entry->target != k) {
        prev = i;
        i = entry->state;
        if (i == -1) return;
        entry = &t->entries[i];
    }
    if ((unsigned)key == i) {
        unsigned next = entry->state;
        if (next != -1) {
            RefHolder* n = &t->entries[next];
            entry->Release();
            ((FUN_00933D40_T*)entry)->FUN_00933D40((const int*)n);
            entry = n;
        }
    } else t->entries[prev].state = entry->state;
    entry->Release();
    --table->count;
}

// From src/ThirdParty_Scaleform/0x009361D0_FUN_009361D0.cpp
// FUNCTION: 0x009361D0
void Array::FUN_009361D0(Entry* entry) {
    int count = unk4 + 1;
    FUN_00934BF0(count);
    Entry* dest = &unk0[count - 1];
    if (entry->unk0) entry->unk0->unk8->unk0(entry->unk0);
    if (dest->unk0) dest->unk0->unk8->unk4(dest->unk0, 0);
    dest->unk0 = entry->unk0;
    dest->unk4 = entry->unk4;
    dest->unk8 = entry->unk8;
}

// From src/ThirdParty_Scaleform/0x00936220_FUN_00936220.cpp
// FUNCTION: 0x00936220
void __fastcall FUN_00936220(State* s) {
    if (s->array.size > 1) {
        GArrayDataBase<Node*>* a = &s->array;
        Node* node = a->data[a->size - 1];
        node->next = s->freeNodes;
        s->freeNodes = node;
        a->Resize(a->size - 1);
        node = a->data[a->size - 1];
        s->last = node;
        s->end = s->last->entries + 32;
        s->current = s->end - 1;
        if (s->array.size > 1)
            s->previous = a->data[s->array.size - 2]->entries + 31;
        else
            s->previous = s->last->entries;
    } else {
        ++s->current;
        if (s->current) *s->current = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00936FF0_FUN_00936FF0.cpp
// FUNCTION: 0x00936FF0
void Owner::FUN_00936FF0(float* value) {
    cursor.position += 0x10;
    if (cursor.position >= limit)
        cursor.FUN_00925520();
    unsigned char* out = (unsigned char*)cursor.position;
    if (out) {
        float f = *value;
        *out = 3;
        *(double*)(out + 4) = (double)f;
    }
}
