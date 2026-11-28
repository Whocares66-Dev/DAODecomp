#include <string.h>
#include <intrin.h>
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct ActionCallback
{
    void(__fastcall *unused)(void *, int);
    void(__fastcall *release)(void *, int);
};
struct ActionObject
{
    int pad[2];
    ActionCallback *ops;
};
struct Action
{
    int unk0, type;
    FUN_0097B320_t *object;
    ActionObject *callback;
    int unk10, unk14, unk18, unk1c;
};
struct GFxMovieRoot
{
    Action *InsertEmptyAction(int);
};
struct Movie
{
    char pad[0xa18];
    GFxMovieRoot root;
};
namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0096A590_t
{
    char pad0[0x9c];
    Movie *movie;
    char padA0[0x128];
    unsigned char flags;
    void FUN_00966FD0(int, int, int, int);
    FUN_0097B320_t *FUN_0097DC20();
    void FUN_0096A590();
};
// Sets a flag and queues an action for this object.
// FUNCTION: 0x0096A590
void FUN_0096A590_t::FUN_0096A590()
{
    if (!(flags & 8))
    {
        flags |= 8;
        FUN_00966FD0(0, 0, 0, 4);
        struct Data
        {
            int first, second;
            short a;
            char b, c, d, e;
        };
        Data value;
        value.first = 1;
        value.second = 0;
        value.a = 0;
        value.b = 0;
        value.c = -1;
        value.d = 0;
        value.e = 0;
        Movie *m = movie;
        Action *action = m->root.InsertEmptyAction(6);
        action->type = 2;
        FUN_0097B320_t *obj = FUN_0097DC20();
        if (obj)
            ++obj->refs;
        FUN_0097B320_t *old = action->object;
        if (old && --old->refs <= 0)
        {
            old->ReleasePair();
            GMemory::Free(old);
        }
        action->object = obj;
        _ReadWriteBarrier();
        if (action->callback)
            action->callback->ops->release(action->callback, 0);
        memset(&action->callback, 0, sizeof(action->callback));
        *(Data *)&action->unk10 = value;
    }
}
