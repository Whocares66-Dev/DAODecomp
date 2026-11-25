#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "PooledList.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "CSSubActionHandler.h"
#include "EffectsManager.h"

// The event queue owns a heap-allocated list. The pooled-list destructor
// takes the address of this one-pointer handle and releases its list.
__forceinline AIEventList::~AIEventList()
{
    reinterpret_cast<PooledList*>(this)->~PooledList();
}

// FUNCTION: 0x0064AF50
AIMaster::~AIMaster()
{
    EffectsManager* em = effectsManager;
    if (em != 0) {
        em->~EffectsManager();
        ::operator delete(em);
        effectsManager = 0;
    }
    if (commandHandler != 0) {
        delete commandHandler;
        commandHandler = 0;
    }
    if (subActionHandler != 0) {
        delete subActionHandler;
        subActionHandler = 0;
    }
}
