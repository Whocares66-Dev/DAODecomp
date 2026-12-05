#include "ECBase/ECHashMap.h"
#include <string>
#include <hash_map>
#include <utility>
#include "ECBase/ECListDirectoryEntry.h"
// Moves a valid cursor backward, invalidating it at the first element.
// ECHashMap and cursor layout are established by the adjacent 0x004D0B30.
// From src/ThirdParty_STL/0x004D0AD0_stdext_hash_map_iterator_operator.cpp
// FUNCTION: 0x004D0AD0 ECBase::ECHashMap::Previous
template void ECBase::ECHashMap<std::wstring *, int, ECBase::ECHashParams<std::wstring *> >::Previous(
    ECBase::ECHashMap<std::wstring *, int, ECBase::ECHashParams<std::wstring *> >::Cursor *);

typedef ECBase::ECList<ECFileAccess::DirectoryEntry> DirectoryList;

// The address-library label names std::list::front, but callers use this
// ECList operation together with ECBase::ECList::GetNext on the same object.
// Returns the first element and starts iteration, or returns the fallback (at
// +0x10: DirectoryEntry is 8-aligned).
// From src/ThirdParty_STL/0x005D7080_std_list_front.cpp
// FUNCTION: 0x005D7080 ECBase::ECList<ECFileAccess::DirectoryEntry>::front
inline __declspec(noinline) ECFileAccess::DirectoryEntry *DirectoryList::front(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

// Emit the COMDAT here; GUIPaperdoll.cpp and CClientExoApp.cpp carry inline copies for their callers.
extern __declspec(selectany) ECFileAccess::DirectoryEntry *(DirectoryList::*const g_directoryListFront)(
    DirectoryList::Cursor *) = &DirectoryList::front;

typedef std::list<void *> PointerList;
template __declspec(noinline) std::pair<PointerList::iterator, bool>::pair();
extern template void PointerList::_Incsize(PointerList::size_type);
template __declspec(noinline) void std::list<void *>::push_back(void *const &);
extern template PointerList::iterator PointerList::insert(PointerList::iterator, void *const &);
// Inserts before an optional iterator, or appends when no position was
// supplied.
// From src/ThirdParty_STL/0x00649DB0_std_list_insert.cpp
// FUNCTION: 0x00649DB0
template <> ECBase::ECList<void *>::Cursor ECBase::ECList<void *>::Insert(void *const &value, const Cursor &position)
{
    Cursor result;
    if (position.second)
    {
        result.first = insert(position.first, value);
    }
    else
    {
        push_back(value);
        result.first = end();
        --result.first;
    }
    result.second = true;
    return result;
}

struct HashCompare
{
    enum
    {
        bucket_size = 4,
        min_buckets = 8
    };
    size_t operator()(unsigned x) const
    {
        return x;
    }
    bool operator()(unsigned a, unsigned b) const
    {
        return a < b;
    }
};
typedef stdext::_Hmap_traits<unsigned, unsigned, HashCompare, std::allocator<std::pair<const unsigned, unsigned> >,
                             false>
    Traits;
// Inserts a key-value pair into the hash table, splitting a bucket when
// needed.
// FUNCTION: 0x00827140 stdext::_Hash::insert
template __declspec(noinline) std::pair<stdext::_Hash<Traits>::iterator, bool> stdext::_Hash<Traits>::insert(
    const stdext::_Hash<Traits>::value_type &);
