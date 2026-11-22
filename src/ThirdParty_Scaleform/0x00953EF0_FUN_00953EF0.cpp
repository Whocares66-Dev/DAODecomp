#include <windows.h>
#include <new>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

class GRefCountBaseImpl;
struct RefCountOps {
    void (__fastcall *addRef)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
    unsigned unk4;
    union {
        unsigned unk8;
        RefCountOps* ops;
    };
    int unkC;

    __forceinline void AddRef() { ops->addRef(this); }
    __forceinline void Release() { ops->release(this, 0); }

    __forceinline void* operator new(size_t size) throw() {
        GRefCountBaseImpl* memory = static_cast<GRefCountBaseImpl*>(GMemory::Alloc(size));
        if (memory) {
            memory->unk4 = 0x56471e89;
            memory->unk8 = 0x9fe1234a;
        }
        return memory;
    }
    __forceinline void* operator new(size_t, void* memory) throw() { return memory; }
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

template<class T> struct Ptr {
    T* p;
    __forceinline Ptr() : p(0) {}
    __declspec(nothrow) __forceinline operator T*() const throw() { return p; }
    __forceinline void Attach(T* next) {
        if (p)
            p->Release();
        p = next;
    }
};

struct StringData {
    int unk0, unk4;
    LONG refs;
};

struct RefData {
    StringData* data;
    RefData* FUN_0090F280();
    __forceinline RefData() { FUN_0090F280(); }
    __forceinline ~RefData() throw() {
        StringData* value = data;
        if (InterlockedExchangeAdd(&value->refs, -1) - 1 == 0)
            GMemory::Free(value);
    }
};

struct GASValue {
    unsigned char type;
    char pad1[3];
    unsigned unk4, unk8, unkC;
    GASValue* FUN_00982A50(const GASValue* source) throw();
    __forceinline GASValue(const GASValue& other) throw() {
        FUN_00982A50(&other);
    }
};

struct ObjectRef {
    GRefCountBaseImpl* p;
    __forceinline ObjectRef(const ObjectRef& other) throw() {
        GRefCountBaseImpl* value = other.p;
        if (value)
            value->AddRef();
        p = other.p;
    }
};

struct CSSTarget {
    GASValue value;
    ObjectRef object;
};

struct LoadRequest {
    int pad0[3];
    RefData url;
    int pad10[16];
    CSSTarget target;
};

class GFxTask : public GRefCountBase<GFxTask> {
public:
    int unk10, unk14;
};

class GFxLoadStates : public GRefCountBase<GFxLoadStates> {
public:
    int pad10[17];
    GFxLoadStates(GRefCountBaseImpl*, void*, void*) throw();
};

class GFxLoadCSSTask : public GFxTask {
public:
    int pad18[5];
    GFxLoadCSSTask(GFxLoadStates*, RefData*, RefData*, CSSTarget) throw();
};

struct TaskState : GRefCountBaseImpl {
    virtual bool Submit(GFxTask*);
};

class GFxSharedState {
public:
    virtual void* vf00();
    virtual ~GFxSharedState();
    virtual void vf08();
    virtual TaskState* vf0C(int);
    __declspec(nothrow) __forceinline TaskState* GetTaskManager() throw() { return vf0C(0x16); }
};

struct GFxMovieDefImpl {
    int pad0[5];
    GRefCountBaseImpl* unk14;
};

class GFxMovie : public GRefCountBase<GFxMovie>, public GFxSharedState {};
class GFxMovieView : public GFxMovie {};
class GFxActionPriority {};
class GFxMovieRoot : public GFxMovieView, public GFxActionPriority {
public:
    int pad14[5];
    GFxMovieDefImpl* unk28;
    bool FUN_0094E4C0(RefData* path);
};

__forceinline GFxLoadCSSTask* ConstructCSSTask(GFxLoadCSSTask* memory, LoadRequest* entry, Ptr<GFxLoadStates>& states, RefData& path) {
    return new (memory) GFxLoadCSSTask(states, &path, &entry->url, entry->target);
}

class GFxLoadQueueEntryMT {
public:
    GFxLoadQueueEntryMT(LoadRequest*, GFxMovieRoot*) throw();
    virtual ~GFxLoadQueueEntryMT() throw();
    int unk4, unk8;
    GFxMovieRoot* root;
    LoadRequest* request;
};

class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT {
public:
    GFxLoadQueueEntryMT_LoadCSS(LoadRequest*, GFxMovieRoot*) throw();
    virtual ~GFxLoadQueueEntryMT_LoadCSS() throw();
    Ptr<GFxLoadCSSTask> task;
    Ptr<GFxLoadStates> states;
};

// Creates the CSS load task and submits it to the movie root's task manager.
// FUNCTION: 0x00953EF0
GFxLoadQueueEntryMT_LoadCSS::GFxLoadQueueEntryMT_LoadCSS(LoadRequest* entry, GFxMovieRoot* movie) throw()
    : GFxLoadQueueEntryMT(entry, movie) {
    GFxLoadStates* loadStates = static_cast<GFxLoadStates*>(GFxLoadStates::operator new(sizeof(GFxLoadStates)));
    if (loadStates) {
        GRefCountBaseImpl* loader = root->unk28->unk14;
        loadStates = new (loadStates) GFxLoadStates(loader, root->vf00(), 0);
    } else {
        loadStates = 0;
    }
    states.Attach(loadStates);
    RefData path;
    root->FUN_0094E4C0(&path);

    GFxLoadCSSTask* memory = static_cast<GFxLoadCSSTask*>(GFxLoadCSSTask::operator new(sizeof(GFxLoadCSSTask)));
    GFxLoadCSSTask* loadTask = memory ? ConstructCSSTask(memory, entry, states, path) : 0;
    task.Attach(loadTask);
    TaskState* manager = root->GetTaskManager();
    manager->Submit(task.p);
    manager->Release();
}

