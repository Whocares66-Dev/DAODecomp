#include "CooldownManager.h"
#include <algorithm>

typedef std::list<CooldownEntry *>::iterator EntryIterator;
typedef ECBase::ECList<CooldownEntry *>::Cursor ListCursor;

template <> void Core::ListQueue<CooldownEntry *>::ListRemoveValue(CooldownEntry *const *value);
template <> void std::list<CooldownEntry *>::push_back(CooldownEntry *const &value);

extern const double DAT_00ADE210;

// The executable calls these out of line, but VC8 needs their bodies visible to
// track cursor and value aliases.
template <>
inline __declspec(noinline) std::pair<std::list<CooldownEntry *>::iterator, bool>::pair() : first(), second()
{
}

template <>
inline __declspec(noinline) EntryIterator std::find(EntryIterator first, EntryIterator last,
                                                    CooldownEntry *const &value)
{
    _ASSIGN_FROM_BASE(first, std::_Find(_CHECKED_BASE(first), _CHECKED_BASE(last), value));
    return first;
}

template <> inline __declspec(noinline) bool ECBase::ECList<CooldownEntry *>::Contains(void *value)
{
    if (this->empty())
    {
        return false;
    }
    return std::find(this->begin(), this->end(), *static_cast<CooldownEntry *const *>(value)) != this->end();
}

template <> inline __declspec(noinline) CooldownEntry **ECBase::ECList<CooldownEntry *>::GetFirst(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &this->unkC;
    }
    cursor->first = this->begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> __declspec(noalias) CooldownEntry **ECBase::ECList<CooldownEntry *>::GetNext_0xC(Cursor *cursor);
template <> EntryIterator std::list<CooldownEntry *>::erase(iterator position);

template <> inline __declspec(noinline) ListCursor ECBase::ECList<CooldownEntry *>::erase(Cursor *position)
{
    Cursor result;
    if (position->second)
    {
        position->second = false;
        result.first = std::list<CooldownEntry *>::erase(position->first);
        if (result.first != this->end())
        {
            result.second = true;
        }
    }
    return result;
}

static __forceinline CooldownEntry *&Current(Core::ListQueue<CooldownEntry *> &list, ListCursor &pos)
{
    if (pos.second)
    {
        return *pos.first;
    }
    return list.unkC;
}

static __forceinline void AssignCursor(ListCursor &dst, const ListCursor &src)
{
    dst.first = src.first;
    dst.second = src.second;
}

// FUNCTION: 0x0071C250
CooldownEntry *CooldownManager::Find(int ability, ECBase::ECString *tag)
{
    ListCursor pos;
    CooldownEntry *entry = *known.GetFirst(&pos);
    while (pos.second == true)
    {
        if (entry != 0 && entry->abilityId == ability && tag->EqualsNoCase(entry->tag))
        {
            return entry;
        }
        entry = *known.GetNext_0xC(&pos);
    }
    entry = *running.GetFirst(&pos);
    while (true)
    {
        if (pos.second != true)
        {
            return 0;
        }
        if (entry != 0 && entry->abilityId == ability && tag->EqualsNoCase(entry->tag))
        {
            return entry;
        }
        entry = *running.GetNext_0xC(&pos);
    }
}

// FUNCTION: 0x0071C660
CooldownManager::CooldownManager(CCCreatureStats *s) : known(0), running(0), stats(s)
{
}

// FUNCTION: 0x0071C6C0
CooldownManager::~CooldownManager()
{
    ListCursor pos;
    CooldownEntry *entry = *running.GetFirst(&pos);
    while (pos.second == true)
    {
        if (!known.Contains(&entry))
        {
            AssignCursor(pos, running.erase(&pos));
            delete entry;
            entry = Current(running, pos);
        }
        else
        {
            entry = *running.GetNext_0xC(&pos);
        }
    }
    DestroyEntries();
}

// FUNCTION: 0x0071C7E0
void CooldownManager::Remove(int ability, ECBase::ECString *tag)
{
    CooldownEntry *entry = Find(ability, tag);
    CooldownEntry *removed = entry;
    known.ListRemoveValue(&removed);
    bool inRunning = running.Contains(&removed);
    if (!inRunning)
    {
        delete entry;
    }
}

// FUNCTION: 0x0071C840
void CooldownManager::Tick(float dt)
{
    ListCursor pos;
    CooldownEntry *__restrict current = *running.GetFirst(&pos);
    bool more = pos.second;
    CooldownEntry *entry = current;
    while (more == true)
    {
        float remaining = current->timeLeft.Get();
        remaining = remaining - dt > 0.0f ? remaining - dt : 0.0f;
        current->timeLeft.Set(remaining);
        if (current->duration > 0.0f)
        {
            current->fractionLeft.Set(remaining / current->duration);
        }
        else
        {
            current->fractionLeft.Set(0.0f);
        }
        CooldownEntry **next;
        if (remaining > 0.0f)
        {
            next = running.GetNext_0xC(&pos);
            more = pos.second;
            entry = current = *next;
            continue;
        }
        else
        {
            AssignCursor(pos, running.erase(&pos));
            more = pos.second;
            if (!known.Contains(&entry))
            {
                delete current;
            }
            next = &Current(running, pos);
        }
        current = *next;
        entry = current;
    }
}

// FUNCTION: 0x0071D630
void CooldownManager::SetCooldown(int ability, ECBase::ECString *tag, float duration)
{
    CooldownEntry *entry = Find(ability, tag);
    CooldownEntry *value = entry;
    if (entry != 0)
    {
        if (known.Contains(&value))
        {
            if (duration < DAT_00ADE210)
            {
                duration = 0.0f;
            }
            entry->duration = duration;
            entry->timeLeft.Set(duration);
            entry->fractionLeft.Set(1.0f);
            if (!running.Contains(&value))
            {
                running.push_back(value);
            }
        }
    }
}

// From src/Game/0x0071D6D0_CooldownManager_FindOrCreate.cpp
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
