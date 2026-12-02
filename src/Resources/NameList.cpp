#include "ECResMan/NameList.h"
#include <algorithm>

// FUNCTION: 0x004E66D0
bool ECResMan::NameList::Contains(const ECBase::ECString &value)
{
    if (empty())
        return false;
    return std::find(begin(), end(), value) != end();
}

// FUNCTION: 0x004E6A60
void ECResMan::NameList::Splice(NameList *other)
{
    splice(end(), *other);
}

// Destroy the list elements through the separately emitted VC8 clear.
template <> void std::list<ECBase::ECString>::clear();
template <> __forceinline ECBase::ECList<ECBase::ECString>::~ECList()
{
}
__forceinline Core::ListQueue<ECBase::ECString>::~ListQueue()
{
}
__forceinline Core::ListQueue<ECBase::ECString>::ListQueue(CopyFallback tag, const ECBase::ECString &value)
    : ECBase::ECList<ECBase::ECString>(tag, value)
{
}

// From src/Resources/0x004DFAE0_ECResMan_NameList_NameList.cpp
// FUNCTION: 0x004DFAE0
ECResMan::NameList::~NameList()
{
}

template <> std::list<ECBase::ECString>::_Nodeptr std::list<ECBase::ECString>::_Buynode();

// FUNCTION: 0x004DFA60
ECResMan::NameList::NameList(ECBase::ECString fallback) : ListQueue<ECBase::ECString>(CopyFallback(), fallback)
{
}
