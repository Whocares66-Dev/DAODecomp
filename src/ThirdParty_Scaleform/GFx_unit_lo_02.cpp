#include <windows.h>
#include <string.h>
#include "GASObjectInterface.h"

struct FUN_00417030_Type
{
    int GetDifference();
};

class GSemaphoreWaitableIncrement
{
  public:
    char pad0[0x18];
    FUN_00417030_Type *acquire;
    int unk1C;

    bool vfunction2_for_GWaitable();
};

// Returns whether the wrapped acquire interface has reached the stored
// From src/ThirdParty_Scaleform/0x00417260_FUN_00417260.cpp
// difference threshold.\n// FUNCTION: 0x00417260
bool GSemaphoreWaitableIncrement::vfunction2_for_GWaitable()
{
    if (acquire == 0)
        return false;
    return acquire->GetDifference() >= unk1C;
}

class GMutex
{
  public:
    void Lock();
    void Unlock();
    char pad[0x1c];
};
class GWaitCondition
{
  public:
    void Notify();
};
class GThread
{
  public:
    char pad[0x2c];
    DWORD_PTR unk2C;
    int FUN_00418BA0();
};
void __fastcall FUN_00418B40(GThread *);
class State
{
  public:
    int *unk0;
    GMutex mutex;
    GWaitCondition condition;
    void FUN_00972C50(GThread **);
};
extern State *DAT_00C1D3E4;
// Runs a thread, removes it from the thread list, and notifies waiters when
// empty.
// From src/ThirdParty_Scaleform/0x00418D50_FUN_00418D50.cpp
// FUNCTION: 0x00418D50
DWORD WINAPI FUN_00418D50(GThread *thread)
{
    GThread *current = thread;
    if (current->unk2C != (DWORD_PTR)-1)
        SetThreadAffinityMask(GetCurrentThread(), current->unk2C);
    int result = current->FUN_00418BA0();
    FUN_00418B40(current);
    thread = current;
    State *list = DAT_00C1D3E4;
    list->mutex.Lock();
    list->FUN_00972C50(&thread);
    if (!list->unk0 || !*list->unk0)
        list->condition.Notify();
    list->mutex.Unlock();
    return result;
}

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
