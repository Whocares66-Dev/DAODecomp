#include "gfx/GArray.h"
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

struct EventKey
{
    unsigned type, data;
    union {
        int word;
        struct
        {
            short s;
            char b2, b3;
        };
    };
    union {
        int tail;
        struct
        {
            char b4, b5;
        };
    };
};

struct GFxHolder
{
    int pad[2];
    char *end;
    char *start;
    int pad10[3];
    int count;
};
bool FUN_00934040(GASValue *, GASValue *, void *, GFxHolder *, int, int, int);
struct Array
{
    GASValue *data;
    unsigned count;
    int capacity;
};
struct Entry
{
    EventKey key;
    Array values;
};
struct Slot
{
    int next;
    Entry entry;
};
struct TableData
{
    unsigned count;
    unsigned mask;
    Slot slots[1];
};
struct Table
{
    TableData *data;
    int FUN_0097C010(const EventKey *key, unsigned bucket) const;

    __forceinline Array *Find(const EventKey *key) const
    {
        TableData *d = data;
        if (!d)
            return 0;

        unsigned hash = key->data;
        if (key->type & 0x20000)
            hash ^= key->s;
        int index = FUN_0097C010(key, d->mask & hash);
        if (index < 0)
            return 0;

        Entry *entry = &d->slots[index].entry;
        return entry ? &entry->values : 0;
    }
};
struct GFxCharacter
{
    virtual void vf00();
    int unk4[26];
};

struct GFxASCharacter : GFxCharacter, GASObjectInterface
{
    int interfacePadding[5];
    Table table;
    bool FUN_0097E030(GFxHolder *, const EventKey *);
};

__forceinline void Invoke(GASValue *item, GFxASCharacter *self, GFxHolder *holder)
{
    GASObjectInterface *object = static_cast<GASObjectInterface *>(self);
    int top = ((holder->end - holder->start) >> 4) - 31 + holder->count * 32;
    FUN_00934040(item, 0, object, holder, 0, top, 0);
}

// Looks up the event's handlers and invokes each one with the character as its
// receiver.
// From src/ThirdParty_Scaleform/0x0097E030_FUN_0097E030.cpp
// FUNCTION: 0x0097E030
bool GFxASCharacter::FUN_0097E030(GFxHolder *holder, const EventKey *value)
{
    GFxASCharacter *self = this;
    EventKey key;
    unsigned type = value->type;
    if (type == 0x40 || type == 0x80)
    {
        key.type = type;
        key.data = 0;
        key.s = 0;
        key.b2 = 0;
        key.b3 = -1;
        key.b4 = 0;
        key.b5 = 0;
    }
    else
    {
        key = *value;
    }

    Array *values = self->table.Find(&key);
    if (values)
    {
        unsigned count = values->count;
        for (unsigned j = 0; j < count; ++j)
            Invoke(&values->data[j], self, holder);
        return true;
    }
    return false;
}
