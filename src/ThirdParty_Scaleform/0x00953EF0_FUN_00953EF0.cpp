#include <windows.h>
#include <new>

#include "GFxLoadQueueEntryMT.h"
#include "GRefCountBaseImpl.h"
#include "GFxLoadStates.h"
class GFxTask;
namespace CSSHeader
{
#include "GFxLoadCSSTask.h"
}
using CSSHeader::GFxLoadCSSTask;

struct RefCountOps
{
    void(__fastcall *addRef)(GRefCountBaseImpl *);
    void(__fastcall *release)(GRefCountBaseImpl *, int);
};
__forceinline void AddRef(GRefCountBaseImpl *p)
{
    p->AddRef();
}
__forceinline void Release(GRefCountBaseImpl *p)
{
    p->Release();
}
template <class T> struct AdoptPtr
{
    T *p;
    __forceinline AdoptPtr() : p(0)
    {
    }
    __declspec(nothrow) __forceinline operator T *() const throw()
    {
        return p;
    }
    __forceinline void Attach(T *next)
    {
        if (p)
            Release((GRefCountBaseImpl *)p);
        p = next;
    }
};

struct StringData
{
    int unk0, unk4;
    LONG refs;
};

struct RefData
{
    StringData *data;
    RefData *FUN_0090F280();
    __forceinline RefData()
    {
        FUN_0090F280();
    }
    __forceinline ~RefData() throw()
    {
        StringData *value = data;
        if (InterlockedExchangeAdd(&value->refs, -1) - 1 == 0)
            GMemory::Free(value);
    }
};

struct GASValue
{
    unsigned char type;
    char pad1[3];
    unsigned unk4, unk8, unkC;
    GASValue *FUN_00982A50(const GASValue *source) throw();
    __forceinline GASValue(const GASValue &other) throw()
    {
        FUN_00982A50(&other);
    }
};

struct ObjectRef
{
    GRefCountBaseImpl *p;
    __forceinline ObjectRef(const ObjectRef &other) throw()
    {
        GRefCountBaseImpl *value = other.p;
        if (value)
            AddRef(value);
        p = other.p;
    }
};

struct CSSTarget
{
    GASValue value;
    ObjectRef object;
};

struct LoadRequest
{
    int pad0[3];
    RefData url;
    int pad10[16];
    CSSTarget target;
};

struct TaskState : GRefCountBaseImpl
{
    virtual bool Submit(GFxTask *);
};

struct GFxMovieDefImpl
{
    int pad0[5];
    GRefCountBaseImpl *unk14;
};

// Slot zero returns the movie's shared state in this caller.
struct MovieStateAccess
{
    virtual GFxSharedState *GetSharedState();
};
class MovieSharedState : public GFxSharedState
{
  public:
    __declspec(nothrow) __forceinline TaskState *GetTaskManager() throw()
    {
        return (TaskState *)GetStateAddRef(GFxState::State_TaskManager);
    }
};
class GFxMovie : public GRefCountBase<GFxMovie>, public MovieSharedState
{
};
class GFxMovieView : public GFxMovie
{
};
class GFxActionPriority
{
};
class GFxMovieRoot : public GFxMovieView, public GFxActionPriority
{
  public:
    int pad18[4];
    GFxMovieDefImpl *unk28;
    bool FUN_0094E4C0(RefData *path);
};

// The verified constructor's last two arguments form the original 20-byte
// CSS target. Keep its nontrivial aggregate copy at the call boundary.
struct CSSConstructorABI
{
    GFxLoadCSSTask *FUN_0094F900(CSSHeader::GFxRCObj *, CSSHeader::GFxRCInner **, CSSHeader::GFxRCInner **,
                                 CSSTarget) throw();
};
__forceinline GFxLoadCSSTask *ConstructCSSTask(GFxLoadCSSTask *memory, LoadRequest *entry,
                                               AdoptPtr<GFxLoadStates> &states, RefData &path)
{
    return ((CSSConstructorABI *)memory)
        ->FUN_0094F900((CSSHeader::GFxRCObj *)(GFxLoadStates *)states, (CSSHeader::GFxRCInner **)&path,
                       (CSSHeader::GFxRCInner **)&entry->url, entry->target);
}

class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT
{
  public:
    GFxLoadQueueEntryMT_LoadCSS(LoadRequest *, GFxMovieRoot *) throw();
    virtual ~GFxLoadQueueEntryMT_LoadCSS() throw();
    virtual bool Run();
    AdoptPtr<GFxLoadCSSTask> task;
    AdoptPtr<GFxLoadStates> states;
};

// Creates the CSS load task and submits it to the movie root's task manager.
// FUNCTION: 0x00953EF0
GFxLoadQueueEntryMT_LoadCSS::GFxLoadQueueEntryMT_LoadCSS(LoadRequest *entry, GFxMovieRoot *movie) throw()
    : GFxLoadQueueEntryMT(entry, movie)
{
    GFxLoadStates *loadStates =
        static_cast<GFxLoadStates *>(GFxMovieDefBindStates::operator new(sizeof(GFxLoadStates)));
    if (loadStates)
    {
        GRefCountBaseImpl *loader = ((GFxMovieRoot *)unkC)->unk28->unk14;
        loadStates = ::new (loadStates) GFxLoadStates(
            (GFxLoaderImpl *)loader, ((MovieStateAccess *)(unkC + sizeof(GRefCountBaseImpl)))->GetSharedState(), 0);
    }
    else
    {
        loadStates = 0;
    }
    states.Attach(loadStates);
    RefData path;
    ((GFxMovieRoot *)unkC)->FUN_0094E4C0(&path);

    GFxLoadCSSTask *memory = static_cast<GFxLoadCSSTask *>(GFxMovieDefBindStates::operator new(sizeof(GFxLoadCSSTask)));
    GFxLoadCSSTask *loadTask = memory ? ConstructCSSTask(memory, entry, states, path) : 0;
    task.Attach(loadTask);
    TaskState *manager = ((GFxMovieRoot *)unkC)->GetTaskManager();
    manager->Submit((GFxTask *)task.p);
    Release(manager);
}
