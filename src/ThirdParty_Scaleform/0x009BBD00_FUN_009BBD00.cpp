#include <windows.h>
#include "GASEnvironment.h"    // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct StringData
{
    unsigned length, capacity;
    volatile LONG refs;
    char text[1];

    __forceinline void Release()
    {
        if (InterlockedExchangeAdd(&refs, -1) - 1 == 0)
            GMemory::Free(this);
    }
};

struct RCPtr
{
    StringData *data;
    RCPtr *FUN_0090F2A0(const char *);
};
RCPtr *__fastcall FUN_0090F280(RCPtr *);

class PathTarget
{
  public:
    void FUN_0097B3D0(RCPtr *);
};

struct Progress
{
    unsigned loaded, total;
};

struct Table
{
    Progress *FUN_009BB230(const RCPtr &);
    void FUN_009BBC70(const RCPtr &, const Progress &);
};

struct GASValue
{
    unsigned char tag;
    int value;
    int unk8[2];
    GASValue *FUN_00982C00(GRefCountBaseImpl *);
};

struct StackCursor
{
    GASValue *current;
    GASValue *start;
    GASValue *end;
    GASValue *previous;
    void *blockArray;
    int blocks;
};
void __fastcall FUN_00925520(StackCursor *);
void __fastcall FUN_00938630(StackCursor *);

struct StringEntry
{
    int pad0[3];
    int refs;
    void FUN_009802B0();
};
StringEntry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
typedef StringEntry *(__thiscall *InternString)(unsigned **, const char *, int, unsigned);

class GASObjectInterface;
void __cdecl FUN_009A44B0(GASEnvironment *, GASObjectInterface *, StringEntry **, int, int);

struct GASMovieClipLoader
{
    char pad0[0x30];
    Table table;
    void FUN_009BBD00(GASEnvironment *, GRefCountBaseImpl *, unsigned, unsigned);
};

__forceinline void DispatchProgress(GASEnvironment *env, GASObjectInterface *object, int topIndex,
                                    StringEntry *eventName)
{
    ++eventName->refs;
    FUN_009A44B0(env, object, &eventName, 3, topIndex);
    StringEntry *entry = eventName;
    --entry->refs;
    if (entry->refs == 0)
        entry->FUN_009802B0();
}

// Updates the target's byte counts and dispatches onLoadProgress(target,
// loaded, total).
// FUNCTION: 0x009BBD00
void GASMovieClipLoader::FUN_009BBD00(GASEnvironment *env, GRefCountBaseImpl *target, unsigned loaded, unsigned total)
{
    if (target)
    {
        RCPtr path;
        FUN_0090F280(&path);
        reinterpret_cast<PathTarget *>(target)->FUN_0097B3D0(&path);
        Table *progressTable;
        Progress *value;
        {
            RCPtr key;
            key.FUN_0090F2A0(path.data->text);
            progressTable = &table;
            value = progressTable->FUN_009BB230(key);
            key.data->Release();
        }
        if (value)
        {
            value->loaded = loaded;
            value->total = total;
        }
        else
        {
            Progress progress = {loaded, total};
            progressTable->FUN_009BBC70(path, progress);
        }
        path.data->Release();
    }

    StackCursor *stack = reinterpret_cast<StackCursor *>(&env->stack.pad[0]);
    if (++stack->current >= stack->end)
        FUN_00925520(stack);
    if (stack->current)
    {
        GASValue *value = stack->current;
        value->tag = 4;
        value->value = total;
    }
    if (++stack->current >= stack->end)
        FUN_00925520(stack);
    if (stack->current)
    {
        GASValue *value = stack->current;
        value->tag = 4;
        value->value = loaded;
    }
    if (++stack->current >= stack->end)
        FUN_00925520(stack);
    if (stack->current)
        stack->current->FUN_00982C00(target);

    GASObjectInterface *object =
        this ? reinterpret_cast<GASObjectInterface *>(reinterpret_cast<char *>(this) + 0x10) : 0;
    char *context = reinterpret_cast<char *>(env->unk78);
    int topIndex = (stack->current - stack->start) - 32 + stack->blocks * 32;
    DispatchProgress(env, object, topIndex,
                     reinterpret_cast<InternString>(FUN_00980310)(reinterpret_cast<unsigned **>(context + 0x23c),
                                                                  "onLoadProgress", 14, 0));
    FUN_00938630(stack);
}
