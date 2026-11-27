#include "CooldownManager.h"
#include "CooldownEntry.h"
#include "ECBase/ECList.h"


// FUNCTION: 0x0071D6D0
CooldownEntry* CooldownManager::FindOrCreate(int ability, ECBase::ECString* tag)
{
    void* owner = tag;
    void* result = Find(ability, (ECBase::ECString *)(owner));
    void* entry = result;
    tag = (ECBase::ECString *)(result);
    bool missing = (result == 0);
    if (missing) {
        CooldownEntry* __restrict e = new CooldownEntry(ability, reinterpret_cast<ECBase::ECString*>(owner), 0.0f);
        result = e;
        entry = e;
        typedef void (__thiscall *SetValueFn)(void*, float);
        ((SetValueFn)(*(void***)&e->timeLeft)[21])(&e->timeLeft, 0.0f);
        ((SetValueFn)(*(void***)&e->fractionLeft)[21])(&e->fractionLeft, 0.0f);
    } else if (reinterpret_cast<ECBase::ECList<void*>*>(this)->Contains(&entry)) {
        return (CooldownEntry*)(result);
    }
    reinterpret_cast<std::list<void*>*>(this)->push_back(entry);
    return (CooldownEntry*)(result);
}
