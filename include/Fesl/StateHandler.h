#pragma once

#include "Fesl/FeslAlloc.h"

namespace Fesl
{

class StateMachine;

// Base of the handlers registered in 0x00432E20. Its vftable at 0x00AE4C0C
// has the deleting destructor and two pure slots used by the dispatcher.
class StateHandler
{
  public:
    explicit __forceinline StateHandler(StateMachine *owner) : dispatcher(owner), key(static_cast<unsigned>(-1))
    {
    }
    virtual ~StateHandler(); // 0x004311C0 (scalar deleting)
    virtual void OnActivate(const void *arg) = 0;
    virtual void OnDeactivate(unsigned nextKey) = 0;

    static __forceinline void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }

    // Every handler's scalar deleting destructor frees through FESL::Free with the object size.
    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    StateMachine *dispatcher;
    unsigned key;
};

typedef char FeslUnknown_004311C0_size[sizeof(StateHandler) == 0xC ? 1 : -1];

} // namespace Fesl
