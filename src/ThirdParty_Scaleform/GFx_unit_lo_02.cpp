#include <windows.h>
#include <string.h>
#include "GASObjectInterface.h"

struct Value
{
    unsigned char type;
    char pad1[15];
    void FUN_00983480(const Value *source);
};

struct GFxArrayData
{
    Value *data;
    unsigned size;
    unsigned capacity;

    void FUN_00924320(unsigned newSize);
};

struct EventKey
{
    unsigned flags;
    unsigned hash;
    short keyCode;
    unsigned char unkA, unkB, unkC, unkD;

    explicit EventKey(unsigned eventFlags)
    {
        flags = eventFlags;
        hash = 0;
        keyCode = 0;
        unkA = 0;
        unkB = 0xff;
        unkC = 0;
        unkD = 0;
    }

    static __forceinline EventKey Normalize(const EventKey &event)
    {
        if (event.flags == 0x40 || event.flags == 0x80)
            return EventKey(event.flags);
        return event;
    }
};

struct Input
{
    const EventKey *key;
    GFxArrayData *handlers;
};

struct Entry
{
    EventKey key;
    GFxArrayData handlers;
    int unk1C;
};

struct Table
{
    int unk0;
    unsigned mask;
    int unk8;
    Entry entries[1];
};

struct FUN_0097F960_Type
{
    Table *table;
    int FUN_0097C010(const EventKey *key, unsigned bucket);
    void FUN_0097F960(Input *input);

    __forceinline GFxArrayData *Find(const EventKey &key)
    {
        Table *storage = table;
        if (storage)
        {
            unsigned hash = key.hash;
            if (key.flags & 0x20000)
                hash ^= key.keyCode;
            int index = FUN_0097C010(&key, storage->mask & hash);
            if (index >= 0)
            {
                Entry *entry = &storage->entries[index];
                if (entry)
                    return &entry->handlers;
            }
        }
        return 0;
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
    FUN_0097F960_Type events;

    void FUN_0097FB10(const EventKey *key, const Value *handler);
};

class GMemory
{
  public:
    static void __stdcall Free(void *ptr);
};

// Appends an event handler, creating the handler array on the first
// registration.
// From src/ThirdParty_Scaleform/0x0097FB10_FUN_0097FB10.cpp
// FUNCTION: 0x0097FB10
void GFxASCharacter::FUN_0097FB10(const EventKey *key, const Value *handler)
{
    GFxArrayData *found = events.Find(EventKey::Normalize(*key));
    if (!found)
    {
        GFxArrayData handlers;
        handlers.data = 0;
        handlers.size = 0;
        handlers.capacity = 0;
        handlers.FUN_00924320(1);
        handlers.data->FUN_00983480(handler);
        Input input = {key, &handlers};
        events.FUN_0097F960(&input);
        handlers.FUN_00924320(0);
        if (handlers.data)
            GMemory::Free(handlers.data);
    }
    else
    {
        unsigned size = found->size + 1;
        found->FUN_00924320(size);
        found->data[size - 1].FUN_00983480(handler);
    }
}
