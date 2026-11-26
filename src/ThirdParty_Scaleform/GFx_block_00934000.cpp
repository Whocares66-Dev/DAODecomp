#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

#pragma intrinsic(_ReadWriteBarrier)

struct Entry {
    const unsigned char* name;
    unsigned start;
    unsigned unk8;
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned packedCapacity;
    __forceinline void ReserveZero(unsigned requested) {
        unsigned mode = packedCapacity >> 30;
        if (mode) {
            if ((unsigned char)(mode >> 1) & 1)
                if (requested < (packedCapacity & 0x3fffffff)) return;
            if (mode & 1) return;
        }
        (volatile unsigned&)packedCapacity = packedCapacity & 0xc0000000;
        T* ptr = (T* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00985F50(unsigned);
    void FUN_00934B50(unsigned);
};
// Resizes a 12-byte element array and initializes new elements.

// Drops this holder's reference to its target; the last drop calls the target's FUN_009802B0.
// Stores -2 into the state word at +0.

class RefTarget {
public:
    char pad0[0xc];
    int refCount;      // +0xc
    void FUN_009802B0();   // called with the target as this (ecx)
};

class RefSub {
public:
    void FUN_00980BF0();   // sub-object at +8 of RefHolder, passed as this
};

class RefHolder {
public:
    int state;         // +0
    RefTarget* target; // +4
    RefSub sub;        // +8
    void Release();
};

struct HNode { int pad[4]; unsigned hash; };
struct HEntry { int next; HNode* key; int pad[4]; };
struct HTable { int unk0; unsigned mask; HEntry entries[1]; };

struct HashSet {
    HTable* table;
    unsigned FindIndex(HNode* const* key, unsigned index);
};

// Looks up a key in a chained hash table; returns the entry index or -1.

#pragma intrinsic(_ReadWriteBarrier)
bool __cdecl FUN_00934040(GASValue*, GASValue*, void*, int*, int, unsigned, int);
// Forwards a call with the stack's current argument count.

struct Record { unsigned value; unsigned char flag0, flag1; char pad6[2]; float first, second, third, fourth, fifth, sixth; };
struct Destination {
 char pad0[0x9f4]; unsigned value; unsigned char flag0, flag1; char pad9fa[2]; float first, second, third, fourth, fifth, sixth;
 void Copy(const Record& src);
};

struct Node;
struct NodeOps {
    void (__fastcall *addRef)(Node*);
    void (__fastcall *release)(Node*, int);
};
struct Node { int unk0; int unk4; NodeOps* ops; };
struct Elem { Node* node; char flag; int value; };
struct ElemArray {
    Elem* data;
    unsigned size;
    void FUN_00934BF0(unsigned n);
    void Assign(const ElemArray& other);
};


// Copy-assigns an array of ref-counted elements.

// Stand-in for the container at +0xb4: data pointer at +0, count at +4. Entries are 12 bytes.
class EntryList {
public:
    char* data;   // +0
    int count;    // +4
    void FUN_00934B50(int index);
};

// Stand-in owner; the list sits at +0xb4.
class Owner {
public:
    char pad0[0xb4];
    EntryList list;
    void FUN_00936110(unsigned param1, int* param2);
};

struct Table { int count; unsigned mask; Math::VectorUA4f entries[1]; };
struct HashTable { Table* table; void FUN_009364A0(const unsigned* key); };
// Removes a key from the chained hash table.

struct Buffer {
    unsigned* data;
    void FUN_00936340(int value);
    void FUN_00936610();
};

// Allocates an initial buffer or adjusts its size based on its header counts.

struct Item { unsigned char type; void FUN_00983360(); };
struct FUN_00936CD0_Class {
    Item* current;
    Item* end;
    void FUN_00926290();
    void FUN_00936CD0(unsigned count);
};
// Removes entries from the current stack.

// From src/ThirdParty_Scaleform/0x00934B50_FUN_00934B50.cpp
// FUNCTION: 0x00934B50
template<class T> void GArrayDataBase<T>::FUN_00934B50(unsigned count) {
    unsigned flags = packedCapacity;
    unsigned old = size;
    unsigned capacity = flags & 0x3fffffff;
    size = count;
    if (count == 0) {
        ReserveZero(count);
    } else if (count > capacity || count <= (capacity >>= 1)) {
        FUN_00985F50( count + (count >> 2));
    }
    _ReadWriteBarrier();
    for (unsigned i = old; i < count; ++i) {
        T* element = data + i;
        if (element) element->unk8 = 0;
    }
}
template void GArrayDataBase<Entry>::FUN_00934B50(unsigned);

// From src/ThirdParty_Scaleform/0x00934E10_FUN_00934E10.cpp
// FUNCTION: 0x00934E10
void RefHolder::Release() {
    sub.FUN_00980BF0();
    RefTarget* t = target;
    if (--t->refCount == 0) {
        t->FUN_009802B0();
    }
    state = -2;
}

// From src/ThirdParty_Scaleform/0x00935070_FUN_00935070.cpp
// FUNCTION: 0x00935070
unsigned HashSet::FindIndex(HNode* const* key, unsigned index)
{
    HTable* t = table;
    unsigned r = index;
    HEntry* e = &t->entries[index];
    if (e->next != -2 && (e->key->hash & t->mask) == index) {
        while ((e->key->hash & t->mask) != index || e->key != *key) {
            r = e->next;
            if (r == (unsigned)-1)
                return (unsigned)-1;
            e = &t->entries[r];
        }
        return r;
    }
    return (unsigned)-1;
}

// From src/ThirdParty_Scaleform/0x009351F0_FUN_009351F0.cpp
// FUNCTION: 0x009351F0
void FUN_009351F0(void* a, void* b, void* c, int* p) {
 unsigned count = ((p[2] - p[3]) >> 4) + (p[7] << 5) - 32;
 _ReadWriteBarrier();
 FUN_00934040((GASValue*)a,(GASValue*)b,c,p,0,count+1,0);
}

// From src/ThirdParty_Scaleform/0x00935230_FUN_00935230.cpp
// FUNCTION: 0x00935230
void Destination::Copy(const Record& src) {
 value=src.value; flag0=src.flag0; flag1=src.flag1;
 float saved = src.second; first=src.first; second=saved;
 saved=src.fourth; third=src.third; fourth=saved;
 saved=src.sixth; fifth=src.fifth; sixth=saved;
}

// From src/ThirdParty_Scaleform/0x009356C0_FUN_009356C0.cpp
// FUNCTION: 0x009356C0
void ElemArray::Assign(const ElemArray& other)
{
    FUN_00934BF0(other.size);
    for (unsigned i = 0; i < size; i++) {
        Elem* s = &other.data[i];
        Elem* d = &data[i];
        if (s->node) s->node->ops->addRef(s->node);
        if (d->node) d->node->ops->release(d->node, 0);
        d->node = s->node;
        d->flag = s->flag;
        d->value = s->value;
    }
}

// From src/ThirdParty_Scaleform/0x00936110_FUN_00936110.cpp
// FUNCTION: 0x00936110
void Owner::FUN_00936110(unsigned param1, int* param2)
{
    int* p = param2;
    int n = *p;
    if (0 < n) {
        unsigned count = list.count;
        for (; count > 0 && n >= 0; n = n - 1) {
            unsigned* e = (unsigned*)(list.data + count * 12 - 12);
            unsigned start = e[1];
            if (param1 >= start) {
                unsigned char* name = (unsigned char*)e[0];
                unsigned len = (unsigned)name[1] | ((unsigned)name[2] << 8);
                if (param1 < len + start) {
                    return;
                }
            }
            *p = *p - 1;
            list.FUN_00934B50(list.count - 1);
            count = list.count;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009364A0_FUN_009364A0.cpp
// FUNCTION: 0x009364A0
void HashTable::FUN_009364A0(const unsigned* key) {
    Table* t = table;
    if (!t) return;
    unsigned mask = t->mask;
    unsigned hash = *key;
    unsigned current = hash & mask;

    Math::VectorUA4f* entry = &t->entries[current];
    if (reinterpret_cast<int&>(entry->x) == -2 || (reinterpret_cast<int&>(entry->y) & mask) != current) return;
    unsigned index = current;
    int previous = -1;

    while ((reinterpret_cast<int&>(entry->y) & mask) != index || reinterpret_cast<int&>(entry->y) != hash) {
        previous = current;
        current = reinterpret_cast<int&>(entry->x);
        if (current == -1) return;
        entry = &t->entries[current];
    }
    if (index == current) {
        if (reinterpret_cast<int&>(entry->x) != -1) {
            Math::VectorUA4f* src = &t->entries[reinterpret_cast<int&>(entry->x)];
            reinterpret_cast<int&>(entry->x) = -2;
            entry->VectorUA4f::VectorUA4f(src);
            entry = src;
        }
    } else {
        reinterpret_cast<int&>(t->entries[previous].x) = reinterpret_cast<int&>(entry->x);
    }
    reinterpret_cast<int&>(entry->x) = -2;
    --table->count;
}

// From src/ThirdParty_Scaleform/0x00936610_FUN_00936610.cpp
// FUNCTION: 0x00936610
void Buffer::FUN_00936610() {
    unsigned* p = data;
    if (p == 0) {
        FUN_00936340(8);
        return;
    }
    if (p[0] * 5U > p[1] * 4U + 4U) {
        FUN_00936340(((volatile unsigned*)p)[1] * 2 + 2);
    }
}

// From src/ThirdParty_Scaleform/0x00936CD0_FUN_00936CD0.cpp
// FUNCTION: 0x00936CD0
void FUN_00936CD0_Class::FUN_00936CD0(unsigned count) {
    for (; count > 0; --count) {
        if (current->type >= 5) current->FUN_00983360();
        current = (Item*)((char*)current - 0x10);
        if (current < end) FUN_00926290();
    }
}
