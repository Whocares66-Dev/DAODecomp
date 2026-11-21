#include <intrin.h>
#include <string.h>

struct Key {
    unsigned type, value;
    short part;
    unsigned char b, a, c, d;

    __forceinline Key(unsigned t)
        : type(t), value(0), part(0), b(0), a(255), c(0), d(0) {}
};

struct GFxSprite;
struct Methods {
    void (__fastcall *addref)(GFxSprite*);
    void (__fastcall *release)(GFxSprite*, int);
};

struct FUN_0097B320_t {
    int count;
    void ReleasePair();
};

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

struct Action {
    int unk0, type;
    FUN_0097B320_t* ref;
    GFxSprite* object;
    Key payload;
};

struct GFxMovieRoot {
    Action* InsertEmptyAction(int priority);
};

void __fastcall FUN_0094D540(GFxMovieRoot* root);

struct Inner {
    char pad0[0xa18];
    GFxMovieRoot root;
    char padA19[0xa8c - 0xa19];
    GFxSprite** items;
    unsigned count;
};

struct GFxSprite {
    int unk0, unk4;
    Methods* methods;
    char padC[0x90];
    Inner* inner;

    bool FUN_0097DF70(const Key& key);
    FUN_0097B320_t* FUN_0097DC20();
    void FUN_00966FD0(unsigned index, bool mode, bool filter, int priority);
    GFxSprite* FUN_00966BF0();
    void FUN_0096BB70(GFxSprite* owner);
    void QueueEvent(const Key& key, int priority);
    void FUN_0096C520();
};

__forceinline void GFxSprite::QueueEvent(const Key& key, int priority) {
    Inner* movie = inner;
    Action* action = movie->root.InsertEmptyAction(priority);
    action->type = 2;
    FUN_0097B320_t* next = FUN_0097DC20();
    if (next)
        ++next->count;

    FUN_0097B320_t* old = action->ref;
    if (old && --old->count <= 0) {
        old->ReleasePair();
        GMemory::Free(old);
    }
    action->ref = next;
    _ReadWriteBarrier();

    if (action->object)
        action->object->methods->release(action->object, 0);
    memset(&action->object, 0, sizeof(action->object));
    action->payload = key;
}

// Queues the type-1 event at its handler-dependent priority and updates associated sprites.
// FUNCTION: 0x0096C520
void GFxSprite::FUN_0096C520() {
    bool found = FUN_0097DF70(Key(1));
    int priority = found ? 5 : 6;
    QueueEvent(Key(1), priority);
    FUN_00966FD0(0, false, false, priority);
    FUN_0094D540(&inner->root);

    unsigned count = inner->count;
    for (unsigned i = 0; i < count; ++i) {
        if (this == inner->items[i]->FUN_00966BF0())
            inner->items[i]->FUN_0096BB70(this);
    }
}
