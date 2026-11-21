#include <intrin.h>
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GFxMoviePreloadTask;
struct GFxReleaseObject;
struct GFxReleaseVTable { void (__thiscall *addref)(GFxReleaseObject*); void (__fastcall *release)(GFxReleaseObject*, int); };
struct GFxReleaseObject { void** unk0; int unk4; GFxReleaseVTable* unk8; int unkC; int unk10; int unk14; };
struct GFxMovieInfo; struct GFxMovieInfoVTable { void* slots[10]; unsigned (__thiscall *flags)(GFxMovieInfo*); }; struct GFxMovieInfo { GFxMovieInfoVTable* vtable; };
struct GFxMovieObjectVTable { void* slots[18]; GFxMovieInfo* (__thiscall *info)(GFxReleaseObject*); };
struct LookupData { char pad0[0x10]; void* unk10; GFxReleaseObject* FUN_0094E080(int); };
struct ScaleformOwner { GFxReleaseObject* Method(LookupData*); };
struct EntryData { char pad0[0xc]; int unkC; int unk10; ScaleformOwner* unk14; unsigned char unk18; };
struct GFxTaskManagerVTable { void* slots[3]; GFxReleaseObject* (__thiscall *get)(void*, int); };
struct GFxTaskManager { GFxTaskManagerVTable* vtable; };
struct GFxMoviePreloadTask { int unk0, unk4, unk8; int padC[10]; static __forceinline void* operator new(unsigned n) throw() { GFxMoviePreloadTask* p = (GFxMoviePreloadTask*)GMemory::Alloc(n); if (p) { p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a; } return p; } GFxMoviePreloadTask(LookupData*, int*, int, unsigned char) throw(); };
template<class T> struct GPtr { T* ptr; __forceinline GPtr() : ptr(0) {} __forceinline GPtr& operator=(T* p) { if(p) p->unk8->addref(p); if(ptr) ptr->unk8->release(ptr,0); ptr=p; return *this; } __forceinline operator T*() const { return ptr; } __forceinline T* operator->() const { return ptr; } };
class GFxLoadQueueEntryMT { public: GFxLoadQueueEntryMT(EntryData*, LookupData*); virtual ~GFxLoadQueueEntryMT() throw(); int unk4, unk8; LookupData* unkC; EntryData* unk10; };
class GFxLoadQueueEntryMT_LoadMovie : public GFxLoadQueueEntryMT { public: GFxMoviePreloadTask* unk14; int unk18, unk1C; GPtr<GFxReleaseObject> unk20; int unk24; char unk28; int unk2C; char unk30; GFxLoadQueueEntryMT_LoadMovie(EntryData*, LookupData*) throw(); virtual ~GFxLoadQueueEntryMT_LoadMovie() throw(); };
static __forceinline unsigned char movieFlag(GFxReleaseObject* p) { GFxMovieInfo* info = ((GFxMovieObjectVTable*)p->unk0)->info(p); unsigned char result = (unsigned char)(info->vtable->flags(info) >> 4); result &= 1; return result; }
// Creates and schedules a movie preload task.
// FUNCTION: 0x00953A30
GFxLoadQueueEntryMT_LoadMovie::GFxLoadQueueEntryMT_LoadMovie(EntryData* a, LookupData* b) throw() : GFxLoadQueueEntryMT(a,b), unk14(0), unk18(0) {
    unk24 = 0x10001; _ReadWriteBarrier(); unk28 = 0; unk2C = 0; unk30 = 0;
    *(volatile unsigned char*)&b = 0;
    if (unk10->unk14) {
        GFxReleaseObject* p = unk10->unk14->Method(unkC);
        unk20 = p;
        if (unk20) *(volatile unsigned char*)&b = movieFlag(unk20);
        unk24 = unk20->unk14;
    } else {
        int key = unk10->unk10;
        if (key != -1) {
            LookupData* owner = unkC;
            if (owner->FUN_0094E080(key)) {
                *(volatile unsigned char*)&b = movieFlag(owner->FUN_0094E080(key));
            } else if (owner->FUN_0094E080(0)) {
                *(volatile unsigned char*)&b = movieFlag(owner->FUN_0094E080(0));
            }
        }
    }
done:
    GFxMoviePreloadTask* p = new GFxMoviePreloadTask(unkC, &unk10->unkC, (int)b, a->unk18);
    if (unk14) ((GFxReleaseObject*)unk14)->unk8->release((GFxReleaseObject*)unk14,0);
    unk14 = p; _ReadWriteBarrier();
    GFxTaskManager* mgr = (GFxTaskManager*)((char*)unkC + 0x10);
    GFxReleaseObject* task = mgr->vtable->get(mgr, 0x16);
    ((void (__thiscall *)(GFxReleaseObject*, GFxMoviePreloadTask*))task->unk0[1])(task, unk14);
    task->unk8->release(task,0);
}








