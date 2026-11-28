#include "gfx/GRefCount.h"
#define _interlockedbittestandset vc8_intrin_bittestandset
#define _interlockedbittestandreset vc8_intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

#include "GFxMoviePreloadTask.h" // verified class header (tools/adopt.py)
#include "GFxLoadQueueEntryMT.h" // verified class header (tools/adopt.py)
struct GFxReleaseObject;
struct GFxReleaseVTable
{
    void(__thiscall *addref)(GFxReleaseObject *);
    void(__fastcall *release)(GFxReleaseObject *, int);
};
struct GFxReleaseObject : GRefCountBaseImpl
{
    int unk10;
    int unk14;
};
struct GFxMovieInfo;
struct GFxMovieInfoVTable
{
    void *slots[10];
    unsigned(__thiscall *flags)(GFxMovieInfo *);
};
struct GFxMovieInfo
{
    GFxMovieInfoVTable *vtable;
};
struct GFxMovieObjectVTable
{
    void *slots[18];
    GFxMovieInfo *(__thiscall *info)(GFxReleaseObject *);
};
struct LookupData
{
    char pad0[0x10];
    void *unk10;
    GFxReleaseObject *FUN_0094E080(int);
};
// The verified header omits the four-argument constructor. Use its original
// constructor symbol and inherit the verified layout for the new expression.
class PreloadTaskConstruction : public GFxMoviePreloadTask
{
  public:
    PreloadTaskConstruction(LookupData *, int *, int, unsigned char) throw();
    static __forceinline void *operator new(size_t size) throw()
    {
        GFxMoviePreloadTask *p = (GFxMoviePreloadTask *)GMemory::Alloc(size);
        if (p)
        {
            GRefCountBaseImpl::InitNewRefCountMem(p);
        }
        return p;
    }
};
#pragma comment(                                                                                                       \
    linker,                                                                                                            \
    "/alternatename:??0PreloadTaskConstruction@@QAE@PAULookupData@@PAHHE@Z=??0GFxMoviePreloadTask@@QAE@PAULookupData@@PAHHE@Z")
struct ScaleformOwner
{
    GFxReleaseObject *Method(LookupData *);
};
struct LoadMovieEntryData : EntryData
{
    char pad0[0xC];
    int unkC, unk10;
    ScaleformOwner *unk14;
    unsigned char unk18;
};
struct GFxTaskManagerVTable
{
    void *slots[3];
    GFxReleaseObject *(__thiscall *get)(void *, int);
};
struct GFxTaskManager
{
    GFxTaskManagerVTable *vtable;
};
class GFxLoadQueueEntryMT_LoadMovie : public GFxLoadQueueEntryMT
{
  public:
    GFxMoviePreloadTask *unk14;
    int unk18, unk1C;
    GPtr<GFxReleaseObject> unk20;
    int unk24;
    char unk28;
    int unk2C;
    char unk30;
    GFxLoadQueueEntryMT_LoadMovie(EntryData *, LookupData *) throw();
    virtual ~GFxLoadQueueEntryMT_LoadMovie() throw();
    virtual bool Run();
};
static __forceinline unsigned char movieFlag(GFxReleaseObject *p)
{
    GFxMovieInfo *info = (*(GFxMovieObjectVTable **)p)->info(p);
    unsigned char result = (unsigned char)(info->vtable->flags(info) >> 4);
    result &= 1;
    return result;
}
// Creates and schedules a movie preload task.
// FUNCTION: 0x00953A30
GFxLoadQueueEntryMT_LoadMovie::GFxLoadQueueEntryMT_LoadMovie(EntryData *a, LookupData *b) throw()
    : GFxLoadQueueEntryMT((LoadRequest *)a, (GFxMovieRoot *)b), unk14(0), unk18(0)
{
    unk24 = 0x10001;
    _ReadWriteBarrier();
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    *(volatile unsigned char *)&b = 0;
    if (static_cast<LoadMovieEntryData *>(unk10)->unk14)
    {
        GFxReleaseObject *p = static_cast<LoadMovieEntryData *>(unk10)->unk14->Method((LookupData *)unkC);
        unk20 = p;
        if (unk20)
            *(volatile unsigned char *)&b = movieFlag(unk20);
        unk24 = unk20->unk14;
    }
    else
    {
        int key = static_cast<LoadMovieEntryData *>(unk10)->unk10;
        if (key != -1)
        {
            LookupData *owner = (LookupData *)unkC;
            if (owner->FUN_0094E080(key))
            {
                *(volatile unsigned char *)&b = movieFlag(owner->FUN_0094E080(key));
            }
            else if (owner->FUN_0094E080(0))
            {
                *(volatile unsigned char *)&b = movieFlag(owner->FUN_0094E080(0));
            }
        }
    }
done:
    GFxMoviePreloadTask *p =
        new PreloadTaskConstruction((LookupData *)unkC, &static_cast<LoadMovieEntryData *>(unk10)->unkC, (int)b,
                                    static_cast<LoadMovieEntryData *>(a)->unk18);
    if (unk14)
        ((GFxReleaseObject *)unk14)->Release();
    unk14 = p;
    _ReadWriteBarrier();
    GFxTaskManager *mgr = (GFxTaskManager *)((char *)unkC + 0x10);
    GFxReleaseObject *task = mgr->vtable->get(mgr, 0x16);
    ((void(__thiscall *)(GFxReleaseObject *, GFxMoviePreloadTask *))(*(void ***)task)[1])(task, unk14);
    task->Release();
}
