#include "CooldownEntry.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T>
class ECList {
public:
    bool Contains(void* value);
};
}

namespace ECMemory {
void operator_delete(void* p);
}



struct Core {
    template<class T>
    void ListRemoveValue(void* value);
};

class CooldownManager : public Core {
public:
    void* Find(int ability, void* tag);
    void Remove(int ability, void* tag);
    int pad0[4];
    ECBase::ECList<void*> running;
};

// FUNCTION: 0x0071C7E0
void CooldownManager::Remove(int ability, void* tag)
{
    CooldownEntry* entry = (CooldownEntry*)Find(ability, tag);
    tag = entry;
    ListRemoveValue<unsigned int>(&tag);
    bool inRunning = running.Contains(&tag);
    if (!inRunning && entry != 0) {
        entry->~CooldownEntry();
        ECMemory::operator_delete(entry);
    }
}
