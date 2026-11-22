#pragma once
#include <windows.h>
#include <new>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct Holder; struct Data; struct Req;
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
    __forceinline ~Ptr() throw() { if (p) { void** ptr = (void**)p; typedef void (__fastcall *ReleaseReference)(void*, int) throw(); ((ReleaseReference*)ptr[2])[1](ptr, 0); } }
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
    void FUN_00983360();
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

struct XMLTarget {
    GASValue value;
    ObjectRef object;
};

struct LoadRequest {
    int pad0[3];
    RefData url;
    int pad10[11];
    XMLTarget target;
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

class GFxLoadXMLTask : public GFxTask {
public:
    int pad18[5];
    GFxLoadXMLTask(GFxLoadStates*, RefData*, RefData*, XMLTarget) throw();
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

__forceinline GFxLoadXMLTask* ConstructXMLTask(GFxLoadXMLTask* memory, LoadRequest* entry, Ptr<GFxLoadStates>& states, RefData& path) {
    return new (memory) GFxLoadXMLTask(states, &path, &entry->url, entry->target);
}

class GNewOverrideBase {};
class GFxLoadQueueEntryMT : public GNewOverrideBase {
public:
    GFxLoadQueueEntryMT(LoadRequest*, GFxMovieRoot*) throw();
    virtual ~GFxLoadQueueEntryMT() throw();
    int unk4, unk8;
    union { GFxMovieRoot* root; Holder* holder; };
    union { LoadRequest* request; Data* data; };
    virtual bool Run();
    virtual void vf08();
};

class GFxLoadVarsTask : public GFxTask {
public:
    int pad18[7];
    GFxLoadVarsTask(GFxLoadStates*, RefData*, RefData*) throw();
};
class GFxLoadQueueEntryMT_LoadVars : public GFxLoadQueueEntryMT {
public:
    GFxLoadQueueEntryMT_LoadVars(LoadRequest*, GFxMovieRoot*) throw();
    virtual ~GFxLoadQueueEntryMT_LoadVars() throw();
    virtual bool Run();
    GFxLoadQueueEntryMT_LoadVars* vfunction1(unsigned char flags);
    Ptr<GFxLoadVarsTask> task;
    Ptr<GFxLoadStates> states;
};


