#include <intrin.h>

struct Key
{
    unsigned a;
    union {
        unsigned middle;
        struct
        {
            unsigned short b;
            unsigned char c, d;
        };
    };
    union {
        unsigned tail;
        struct
        {
            unsigned char e, f, g;
            signed char h;
        };
    };
};

__forceinline unsigned Hash(const Key &k)
{
    return (k.h & 0xff) ^ (k.f * 2) ^ k.g ^ k.e ^ k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}

struct Pair
{
    const Key &key;
    const unsigned &value;
};

struct Value
{
    Key key;
    unsigned value;

    __forceinline Value(const Pair &p)
    {
        const Key &source = p.key;
        key.a = source.a;
        key.middle = source.middle;
        _ReadBarrier();
        const unsigned &v = p.value;
        key.tail = source.tail;
        value = v;
    }

    __forceinline void operator=(const Pair &p)
    {
        key = p.key;
        value = p.value;
    }
};

struct Entry
{
    unsigned next;
    Value value;

    __forceinline Entry(const Entry &other) : next(other.next), value(other.value)
    {
    }
};

struct Table
{
    unsigned count, mask;
    Entry entries[1];
};

class Holder
{
  public:
    Table *table;
    void FUN_009DD3C0(unsigned);
    void FUN_009DF1C0(const Pair &, unsigned);
};

// Inserts a key and value, relocating an occupied entry and repairing its
// collision chain.
// FUNCTION: 0x009DF1C0
void Holder::FUN_009DF1C0(const Pair &pair, unsigned hash)
{
    if (!table)
    {
        FUN_009DD3C0(8);
    }
    else if (table->count * 5 > table->mask * 4 + 4)
    {
        FUN_009DD3C0(table->mask * 2 + 2);
    }

    hash &= table->mask;
    ++table->count;
    Table *const t = table;
    Entry *entry = &t->entries[hash];
    if (entry->next == -2)
    {
        Value incoming(pair);
        entry->next = -1;
        _WriteBarrier();
        entry->value = incoming;
        return;
    }

    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Entry *freeEntry = &t->entries[freeIndex];
    unsigned home = Hash(entry->value.key) & t->mask;
    if (home == hash)
    {
        if (freeEntry)
        {
            freeEntry->Entry::Entry(*entry);
        }
        entry->value = pair;
        entry->next = freeIndex;
    }
    else
    {
        unsigned oldHome = Hash(entry->value.key) & t->mask;
        Entry *prev = &t->entries[oldHome];
        while (prev->next != hash)
        {
            prev = &t->entries[prev->next];
        }
        if (freeEntry)
        {
            freeEntry->Entry::Entry(*entry);
        }
        prev->next = freeIndex;
        entry->value = pair;
        entry->next = -1;
    }
}
