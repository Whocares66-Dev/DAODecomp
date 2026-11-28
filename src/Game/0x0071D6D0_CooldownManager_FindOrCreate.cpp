#include "CooldownManager.h"

template <> __declspec(noalias) bool ECBase::ECList<CooldownEntry *>::Contains(void *);
template <> __declspec(noalias) void std::list<CooldownEntry *>::push_back(CooldownEntry *const &);

// FUNCTION: 0x0071D6D0
CooldownEntry *CooldownManager::FindOrCreate(int ability, ECBase::ECString *tag)
{
    CooldownEntry *entry = Find(ability, tag);
    CooldownEntry *value = entry;
    const bool missing = entry == 0;
    if (missing)
    {
        CooldownEntry *__restrict created = new CooldownEntry(ability, tag, 0.0f);
        entry = created;
        value = created;
        created->timeLeft.Set(0.0f);
        created->fractionLeft.Set(0.0f);
    }
    else if (known.Contains(&value))
    {
        return entry;
    }
    known.push_back(value);
    return entry;
}
