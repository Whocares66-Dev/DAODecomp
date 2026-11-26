#include <intrin.h>

struct Key {
    unsigned a;
    union {
        struct {
            unsigned short b;
            unsigned char c, d;
        };
        unsigned packed;
    };
};

struct Pair {
    Key* key;
    unsigned* value;
};

__forceinline unsigned HashKey(const Key& k) {
    return unsigned(k.d) ^ unsigned(k.c) ^ unsigned(k.b) ^ (k.a >> 6) ^ k.a;
}

struct Entry {
    int next;
    Key key;
    unsigned value;

    __forceinline unsigned Hash() const {
        return HashKey(key);
    }

    __forceinline void Set(Pair* p) {
        key = *p->key;
        (volatile unsigned&)value = *p->value;
    }
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

class Holder {
public:
    Table* table;
    void FUN_00973660(unsigned);
    void FUN_00974450(Pair*, unsigned);
};

// Inserts an entry, relocating an occupied bucket and repairing the chain.

class GLock {
public:
    int pad[5];
    void Lock();
    void Unlock();
};

class ScaleformObject {
public:
    int pad0[0x9fc / 4];
    GLock lock;
    int FUN_00975610(int a, int b, int c, int d, int e, int f);
    int FUN_00977660(int a, int b, int c, int d, int e, int f);
};

// Forwards six arguments to FUN_00975610 while holding the object's lock.

class GMatrix2D
{
public:
    float M[2][3];
    void SetIdentity();
};

// From src/ThirdParty_Scaleform/0x00974450_FUN_00974450.cpp
// FUNCTION: 0x00974450
void Holder::FUN_00974450(Pair* pair, unsigned hash) {
    if (!table) {
        FUN_00973660(8);
    } else if (table->count * 5 > table->mask * 4 + 4) {
        FUN_00973660(table->mask * 2 + 2);
    }

    Table* initial = table;
    ++((volatile unsigned&)initial->count);
    unsigned index = (volatile unsigned&)hash;
    _ReadWriteBarrier();
    index &= initial->mask;

    Table* t = table;
    Entry* e = &t->entries[index];
    int next = e->next;
    _ReadWriteBarrier();
    if (next == -2) {
        Key k;
        Key* key = pair->key;
        k.a = key->a;
        _ReadBarrier();
        k.packed = key->packed;
        unsigned v = *pair->value;
        e->next = -1;
        _ReadWriteBarrier();
        e->key = k;
        e->value = v;
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Entry* freeEntry = &t->entries[freeIndex];
    if ((e->Hash() & t->mask) == index) {
        if (freeEntry) {
            int oldNext = e->next;
            _ReadWriteBarrier();
            freeEntry->next = oldNext;
            freeEntry->key.a = e->key.a;
            freeEntry->key.packed = e->key.packed;
            freeEntry->value = e->value;
        }
        e->Set(pair);
        (volatile int&)e->next = freeIndex;
    } else {
        _ReadWriteBarrier();
        Entry* prev = &t->entries[e->Hash() & t->mask];
        while (prev->next != index) {
            prev = &t->entries[prev->next];
        }
        if (freeEntry) {
            int oldNext = e->next;
            _ReadWriteBarrier();
            freeEntry->next = oldNext;
            freeEntry->key.a = e->key.a;
            freeEntry->key.packed = e->key.packed;
            freeEntry->value = e->value;
        }
        prev->next = freeIndex;
        e->Set(pair);
        (volatile int&)e->next = -1;
    }
}

// From src/ThirdParty_Scaleform/0x00977660_FUN_00977660.cpp
// FUNCTION: 0x00977660
int ScaleformObject::FUN_00977660(int a, int b, int c, int d, int e, int f) {
    lock.Lock();
    int result = FUN_00975610(a, b, c, d, e, f);
    lock.Unlock();
    return result;
}

// From src/ThirdParty_Scaleform/0x009779B0_SetIdentity_GMatrix2D_QAEXXZ.cpp
// FUNCTION: 0x009779B0
void GMatrix2D::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[1][0] = 0.0f;
    M[1][2] = 0.0f;
    M[1][1] = 1.0f;
}
