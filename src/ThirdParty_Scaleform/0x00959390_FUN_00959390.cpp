#include <windows.h>
#include "GFxLoadQueueEntryMT.h"  // verified class header (tools/adopt.py)
#include "GFxLoadStates.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#include <new>

int** __fastcall FUN_0090F280(int** output);

struct Node {
    Node* next;
    unsigned flags;
    void FUN_0094F6F0();
};

struct GFxMovieDefImpl {
    int pad0[5];
    GRefCountBaseImpl* unk14;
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
            GFxSharedState* second = unkC0 ? (GFxSharedState*)((char*)unkC0 + 0x10) : 0;
            GFxLoaderImpl* first = (GFxLoaderImpl*)unk28->unk14;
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
        if (InterlockedExchangeAdd(&((Block*)released)->refs, -1) - 1 == 0)
            GMemory::Free(released);
        if (s)
            ((Ref*)s)->vt->release(s, 0);
    }

    GFxLoadQueueEntryMT* e = entries;
    while (e) {
        if (!((bool (__thiscall *)(GFxLoadQueueEntryMT*))(*(void***)e)[2])(e))
            return;
        e = ((GFxLoadQueueEntryMT*&)e->unk4);
    }
    e = entries;
    while (e) {
        if (((bool (__thiscall *)(GFxLoadQueueEntryMT*))(*(void***)e)[1])(e)) {
            GFxLoadQueueEntryMT* next = ((GFxLoadQueueEntryMT*&)e->unk4);
            if (next)
                ((GFxLoadQueueEntryMT*&)next->unk8) = ((GFxLoadQueueEntryMT*&)e->unk8);
            if (((GFxLoadQueueEntryMT*&)e->unk8))
                ((GFxLoadQueueEntryMT*&)((GFxLoadQueueEntryMT*)e->unk8)->unk4) = next;
            if (entries == e)
                entries = next;
            delete e;
            e = next;
        } else {
            e = ((GFxLoadQueueEntryMT*&)e->unk4);
        }
    }
}
