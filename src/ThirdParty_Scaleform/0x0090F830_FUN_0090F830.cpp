#include <windows.h>

struct GMemory { static void __stdcall Free(void* ptr); };

struct RCNode { int unk0; int unk4; volatile LONG refCount; };

// Ref-counted pointer assignment: addref the source's node, release ours (freeing at zero), then copy the pointer.
struct RCPtr {
    RCNode* p;
    void Assign(const RCPtr& other);
};

// FUNCTION: 0x0090F830
void RCPtr::Assign(const RCPtr& other)
{
    InterlockedExchangeAdd(&other.p->refCount, 1);
    RCNode* old = p;
    if (InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
        GMemory::Free(old);
    }
    p = other.p;
}
