#pragma once

#include "dao_vc8_intrin.h"
#include <xutility>

// The pool header supplies its own container declarations. Keep them local
// to the pool so list clients can include their own recovered containers.
#pragma push_macro("vector")
#pragma push_macro("ECDynArray")
#undef vector
#undef ECDynArray
#define vector PooledListNodePoolVector
#define ECDynArray PooledListNodePoolDynArray
#include "PooledListNodePool.h"
#pragma pop_macro("ECDynArray")
#pragma pop_macro("vector")

class PooledList {
public:
    void Clear();
    ~PooledList();
    void* GetNodeValue(void* node);
    static void* __stdcall StepForward(void** iterator);
    static void* __stdcall StepBack(void** iterator);
    static PooledListNodePool s_nodePool;
    void* RemoveNode(void* node);
    void* PopFront();
    void PushFront(void* value);
    void PushBack(void* value);
    void* InsertAfter(void* value, void* afterNode);
    void* InsertBefore(void* value, void* beforeNode);
    union { void* head; void* unk0; PooledList* list; };
    union { void* tail; void* unk4; };
    union { int count; int unk8; };
};
