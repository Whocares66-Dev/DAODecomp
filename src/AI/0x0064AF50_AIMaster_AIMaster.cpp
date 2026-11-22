#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include "PooledList.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "CSCommandHandler.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};

}

class EffectsManager {
public:
    ~EffectsManager();
};



class CSSubActionHandler {
public:
    virtual ~CSSubActionHandler();
};

// The event queue owns a heap-allocated list. The pooled-list destructor
// takes the address of this one-pointer handle and releases its list.
class AIEventList {
public:
    PooledList* list;
    __forceinline ~AIEventList() {
        reinterpret_cast<PooledList*>(this)->~PooledList();
    }
};

class LevelList {
public:
    std::vector<void*> items;
    int unk10;
};

void operator_delete(void* p);

class AIMaster {
public:
    ~AIMaster();
    LevelList levelLists[5];
    AIEventList eventQueue;
    EffectsManager* effectsManager;
    CSCommandHandler* commandHandler;
    CSSubActionHandler* subActionHandler;
    int recordScriptNames;
    std::wstring scriptNames;
};

// FUNCTION: 0x0064AF50
AIMaster::~AIMaster()
{
    EffectsManager* em = effectsManager;
    if (em != 0) {
        em->~EffectsManager();
        operator_delete(em);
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
