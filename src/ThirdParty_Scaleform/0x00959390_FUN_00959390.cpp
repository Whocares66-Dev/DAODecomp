#include <windows.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace GMemory {
    void* __stdcall Alloc(unsigned size);
    void __stdcall Free(void* memory);
}

struct Ref {
    int unk0, unk4;
    LONG count;
};

int** __fastcall FUN_0090F280(int** output);

struct Node {
    Node* next;
    unsigned flags;
    void FUN_0094F6F0();
};

struct GRefCountBaseImpl;
struct RefCountOps {
    void (__fastcall *addRef)(GRefCountBaseImpl*);
    void (__fastcall *release)(GRefCountBaseImpl*, int);
};

struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl();
    unsigned unk4;
    RefCountOps* ops;
    int unkC;
};

template<class T> struct GRefCountBase : GRefCountBaseImpl {};

struct GFxLoadStates : GRefCountBase<GFxLoadStates> {
    int pad10[17];

    GFxLoadStates(GRefCountBaseImpl* loader, void* states, int flags) throw();

    __forceinline void* operator new(unsigned, void* memory) throw() {
        return memory;
    }
};

struct GFxMovieDefImpl {
    int pad0[5];
    GRefCountBaseImpl* unk14;
};

struct GFxLoadQueueEntryMT {
    virtual ~GFxLoadQueueEntryMT() throw();
    virtual bool Run();
    virtual bool vf08();
    GFxLoadQueueEntryMT* next;
    GFxLoadQueueEntryMT* prev;
};

// The caller is GFxMovieRoot::Advance, with the same this pointer.
struct GFxMovieRoot {
    int pad0[10];
    GFxMovieDefImpl* unk28;
    int pad2C[37];
    void* unkC0;
    int padC4[660];
    Node* nodes;
    GFxLoadQueueEntryMT* entries;

    void FUN_0094E4C0(Ref**);
    void FUN_00956640(Node*, GFxLoadStates*, Ref**);
    void FUN_0094E2A0(Node*, GFxLoadStates*, Ref**);
    void FUN_0094E3B0(Node*, GFxLoadStates*, Ref**);
    void FUN_00958CE0(Node*, GFxLoadStates*, Ref**);
    void FUN_00959390();
};

// Processes queued load requests and removes completed asynchronous entries.
// FUNCTION: 0x00959390
void GFxMovieRoot::FUN_00959390() {
    while (nodes) {
        Ref* r;
        Node* n = nodes;
        nodes = n->next;

        GFxLoadStates* s;
        void* memory = GMemory::Alloc(0x54);
        if (memory) {
            ((unsigned*)memory)[1] = 0x56471e89;
            ((unsigned*)memory)[2] = 0x9fe1234a;
            void* second = unkC0 ? (char*)unkC0 + 0x10 : 0;
            GRefCountBaseImpl* first = unk28->unk14;
            // Keep both argument loads ahead of constructor argument pushes.
            _ReadWriteBarrier();
            s = new(memory) GFxLoadStates(first, second, 0);
        } else {
            s = 0;
        }

        FUN_0090F280((int**)&r);
        FUN_0094E4C0(&r);
        if (n->flags & 4)
            FUN_00956640(n, s, &r);
        else if (n->flags & 8)
            FUN_0094E2A0(n, s, &r);
        else if (n->flags & 16)
            FUN_0094E3B0(n, s, &r);
        else
            FUN_00958CE0(n, s, &r);

        n->FUN_0094F6F0();
        GMemory::Free(n);
        Ref* released = r;
        if (InterlockedExchangeAdd(&released->count, -1) - 1 == 0)
            GMemory::Free(released);
        if (s)
            s->ops->release(s, 0);
    }

    GFxLoadQueueEntryMT* e = entries;
    while (e) {
        if (!e->vf08())
            return;
        e = e->next;
    }
    e = entries;
    while (e) {
        if (e->Run()) {
            GFxLoadQueueEntryMT* next = e->next;
            if (next)
                next->prev = e->prev;
            if (e->prev)
                e->prev->next = next;
            if (entries == e)
                entries = next;
            delete e;
            e = next;
        } else {
            e = e->next;
        }
    }
}
