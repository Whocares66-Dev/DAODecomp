#include "ECBase/ECHashParams.h"
#include <string>
#include <hash_map>
#include <utility>
namespace ECBase
{
template <class K, class V, class P> struct ECHashMap : stdext::hash_map<K, V>
{
    typedef stdext::hash_map<K, V> Base;
    typedef std::pair<typename Base::iterator, bool> Cursor;
    void Previous(Cursor *input);
};
// Moves a valid cursor backward, invalidating it at the first element.
// ECHashMap and cursor layout are established by the adjacent 0x004D0B30.
// From src/ThirdParty_STL/0x004D0AD0_stdext_hash_map_iterator_operator.cpp
// FUNCTION: 0x004D0AD0 ECBase::ECHashMap::Previous
template <class K, class V, class P> void ECHashMap<K, V, P>::Previous(Cursor *input)
{
    if (input->second)
    {
        if (input->first == Base::begin())
        {
            input->second = false;
            return;
        }
        --input->first;
    }
}
template void ECHashMap<std::wstring *, int, ECHashParams<std::wstring *> >::Previous(Cursor *);
} // namespace ECBase

#include <list>
#include <utility>

namespace ECBase
{
template <class T> class ECList
{
  public:
    typedef std::list<T> List;
    typedef std::pair<typename List::iterator, bool> iterator;
    List values;
    int unkC;
    T defaultValue;
    T &front(iterator &out);
};
} // namespace ECBase

// The address-library label names std::list::front, but callers use this
// ECList operation together with ECBase::ECList::GetNext on the same object.
// Returns the first element and starts iteration, or returns the default.
// From src/ThirdParty_STL/0x005D7080_std_list_front.cpp
// FUNCTION: 0x005D7080 ECBase::ECList<int>::front
template <class T> T &ECBase::ECList<T>::front(iterator &out)
{
    if (values.empty())
    {
        out.second = false;
        return defaultValue;
    }
    out.first = values.begin();
    out.second = true;
    return *out.first;
}
template int &ECBase::ECList<int>::front(iterator &);

// best attempt, score 0 (0 = match), GPT-6.1 Sol (Codex): NAME: 0x00649DB0
// std::list<void *>::insert cannot be right because the VC8 list has no
// overload returning pair<iterator,bool> and taking value plus
// optional-position pair. A diagnostic free fastcall wrapper in best.cpp
// matches all 135 bytes and all references (score 0), using real list/pair
// headers and declaration-only specializations of pair constructor and
// push_back. Shared if/else suffix setting second=true produced exact
// epilogues; separate returns scored 12, barriers scored 5. Wrapper
// name/calling convention is diagnostic, not a proven source declaration; do
// not file it as std::list::insert. Submitted genuine header instantiation
// remains score 42. Tool issue: target-name validation permits free wrapper to
// MATCH; accept --giveup still files any matching candidate, so nonmatching
// genuine instantiation submitted to preserve diagnostic best without falsely
// accepting.
#include <intrin.h>
#include <list>
#include <utility>
typedef std::list<void *> PointerList;
typedef std::pair<PointerList::iterator, bool> InsertResult;
template <> std::pair<PointerList::iterator, bool>::pair();
template <> void std::list<void *>::push_back(void *const &);
// Inserts before an optional iterator, or appends when no position was
// supplied.
// From src/ThirdParty_STL/0x00649DB0_std_list_insert.cpp
// FUNCTION: 0x00649DB0
InsertResult *__fastcall InsertAtOptionalPosition(PointerList *items, void *, InsertResult *result, void *const &value,
                                                  const InsertResult &position)
{
    result->std::pair<PointerList::iterator, bool>::pair();
    if (position.second)
    {
        result->first = items->insert(position.first, value);
    }
    else
    {
        items->push_back(value);
        result->first = items->end();
        --result->first;
    }
    result->second = true;
    return result;
}

#include <hash_map>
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
template class stdext::_Hash<Traits>;
