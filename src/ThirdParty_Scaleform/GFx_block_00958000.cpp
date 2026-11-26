#include <windows.h>
#include "GFxLoadQueueEntryMT.h"  // verified class header (tools/adopt.py)
#include "GFxLoadStates.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include <new>
#include "GraphicsStructures/ObjectNode.h"
#include "GFxResource.h"  // verified class header (tools/adopt.py)

// Scaleform: walks the list at +0xa18 for the given id, passing each entry found to FUN_0094E5F0 with this.

// Stand-in for the entry found: the callee takes it in ecx (this) and one stack argument, ret 4.
struct GFxUnkNode {
    void FUN_0094E5F0(void* arg);
};

// Iterator object (20 bytes): FUN_009568F0 is its constructor (list head, id).
struct Obj { int unk0, unk4, unk8, unkC; Obj(int value); };
struct FUN_009568F0 : Obj {
    int unk10;
    FUN_009568F0(int value, int field);
};

// The iterator's next-entry and release functions: the iterator comes in ecx, no stack arguments.
void* __fastcall FUN_00956910(FUN_009568F0* it);
void __fastcall FUN_00956810(FUN_009568F0* it);

// Stand-in owner: +0xa18 is the list the iterator walks.
struct FUN_00958000_Owner {
    char pad0[0xa18];
    char list[0x10];

    void FUN_00958000(int param);
};

typedef struct { bool FUN_0094F280(); char pad[0x30]; } Entry;
typedef struct { void FUN_00956C00(int, int); int pad[0x8f8/4]; Entry entries[1]; } Owner;
typedef struct { void **vtable; } Object;
// Checks an indexed entry and forwards the object's virtual result.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)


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

struct Vec { float a,b,c,d; void FUN_0095BA50(struct Wrapper*); };
struct Wrapper { void FUN_009D63C0(float, float, float, float); };

struct RefHandle {
    int flags;
    GFxResource* resource;

    RefHandle* Assign(const RefHandle& other);
};

// Adds a reference to the incoming handle, releases the current resource, then copies both words.

struct RefHolder {
    int unk0;
    GFxResource* unk4;
    void* FUN_0095BAC0(GFxResource* value);
};

// From src/ThirdParty_Scaleform/0x00958000_FUN_00958000.cpp
// FUNCTION: 0x00958000
void FUN_00958000_Owner::FUN_00958000(int param)
{
    FUN_009568F0 it((int)&list, param);
    GFxUnkNode* node = (GFxUnkNode*)FUN_00956910(&it);
    while (node != 0) {
        node->FUN_0094E5F0(this);
        node = (GFxUnkNode*)FUN_00956910(&it);
    }
    FUN_00956810(&it);
}

// From src/ThirdParty_Scaleform/0x00958050_FUN_00958050.cpp
// FUNCTION: 0x00958050
void __fastcall FUN_00958050(Owner* self, void*, int index, Object* object)
{
    if (self->entries[index].FUN_0094F280()) {
        int value = 0;
        if (object) value = ((int (__thiscall *)(Object*))object->vtable[0x120/4])(object);
        self->FUN_00956C00(index, value);
    }
}

// From src/ThirdParty_Scaleform/0x00959390_FUN_00959390.cpp
// FUNCTION: 0x00959390
void GFxMovieRoot::FUN_00959390() {
    while (nodes) {
        Ref* r;
        Node* n = nodes;
        nodes = n->next;

        GFxLoadStates* s;
        void* memory = GMemory::Alloc(0x54);
        if (memory) {
            GRefCountBaseImpl::InitNewRefCountMem((GRefCountBaseImpl*)memory);
            GFxSharedState* second = unkC0 ? (GFxSharedState*)((char*)unkC0 + 0x10) : 0;
            GFxLoaderImpl* first = (GFxLoaderImpl*)unk28->unk14;
            // Keep both argument loads ahead of constructor argument pushes.
            _ReadWriteBarrier();
            s = ::new(memory) GFxLoadStates(first, second, 0);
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

// From src/ThirdParty_Scaleform/0x0095B0C0_FUN_0095B0C0.cpp
// FUNCTION: 0x0095B0C0
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    // This entry point accesses the owner through its original ABI offset relative to ISimulatableNode.
    char* owner = *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0xb4);
    if (owner != 0) {
        return owner + 0x10;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0095BA50_FUN_0095BA50.cpp
// FUNCTION: 0x0095BA50
void Vec::FUN_0095BA50(Wrapper* obj) { obj->FUN_009D63C0(a,b,c,d); }

// From src/ThirdParty_Scaleform/0x0095BA80_FUN_0095BA80.cpp
// FUNCTION: 0x0095BA80
RefHandle* RefHandle::Assign(const RefHandle& other)
{
    if (other.flags == 0 && other.resource != 0)
        reinterpret_cast<GFxResource*>(other.resource)->AddRef();
    if (flags == 0 && resource != 0)
        resource->Release();
    flags = other.flags;
    resource = other.resource;
    return this;
}

// From src/ThirdParty_Scaleform/0x0095BAC0_FUN_0095BAC0.cpp
// FUNCTION: 0x0095BAC0
void* RefHolder::FUN_0095BAC0(GFxResource* value) {
    if (value) value->AddRef();
    if (unk0 == 0 && unk4 != 0) ((GFxResource*)unk4)->Release();
    unk4 = value;
    unk0 = 0;
    return this;
}
