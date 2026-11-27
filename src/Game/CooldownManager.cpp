#include "Core/ListQueue.h"
#include "CooldownManager.h"
#include "CooldownEntry.h"
#include "ECBase/ECList.h"

class CCCreatureStats;

struct CooldownEntry;

template<> inline __declspec(noinline) std::pair<std::list<CooldownEntry*>::iterator, bool>::pair()
    : first(), second()
{}

template<> inline __declspec(noinline) bool ECBase::ECList<CooldownEntry*>::Contains(void* value)
{
    CooldownEntry* target = *(CooldownEntry**)value;
    for (std::list<CooldownEntry*>::iterator it = this->begin(); it != this->end(); ++it) {
        if (*it == target) return true;
    }
    return false;
}

template<> inline __declspec(noinline) CooldownEntry** ECBase::ECList<CooldownEntry*>::GetFirst(Cursor* cursor)
{
    if (!this->empty()) {
        cursor->first = this->begin();
        cursor->second = true;
        return &(*cursor->first);
    }
    cursor->second = false;
    return &this->unkC;
}

template<> inline __declspec(noinline) CooldownEntry** ECBase::ECList<CooldownEntry*>::GetNext_0xC(Cursor* cursor)
{
    if (cursor->second) {
        ++cursor->first;
        if (cursor->first == this->end()) {
            cursor->second = false;
        } else {
            return &(*cursor->first);
        }
    }
    return &this->unkC;
}

template<> inline __declspec(noinline) ECBase::ECList<CooldownEntry*>::Cursor ECBase::ECList<CooldownEntry*>::erase(Cursor* p)
{
    Cursor result;
    if (p->second) {
        p->second = false;
        result.first = std::list<CooldownEntry*>::erase(p->first);
        if (result.first != this->end()) result.second = true;
    }
    return result;
}

typedef ECBase::ECList<CooldownEntry*>::Cursor ListCursor;

static __forceinline CooldownEntry*& Current(Core::ListQueue<CooldownEntry*>& list, ListCursor& pos) {
    if (pos.second) return *pos.first;
    return list.unkC;
}

static __forceinline void AssignCursor(ListCursor& dst, const ListCursor& src) {
    dst.first = src.first;
    dst.second = src.second;
}

// FUNCTION: 0x0071C660
CooldownManager::CooldownManager(CCCreatureStats* s)
    : known(0), running(0), stats(s)
{
}

// FUNCTION: 0x0071C6C0
CooldownManager::~CooldownManager()
{
    ListCursor pos;
    CooldownEntry* entry = *running.GetFirst(&pos);
    while (pos.second == true) {
        if (!known.Contains(&entry)) {
            AssignCursor(pos, running.erase(&pos));
            delete entry;
            entry = Current(running, pos);
        } else {
            entry = *running.GetNext_0xC(&pos);
        }
    }
    DestroyEntries();
}
