#include "PCH/CorePCH.h"
#include "ECResMan/ResMan.h"
#include "Math/VectorUA4f.h"

// 0x005CB460 / 0x004C6A50 are the copies the int-valued maps call (GdaTables, CResGFF); the unsigned-valued ones
// (FacialAnimationBlueprint::boneIndices, MoviePlayerInternal::preloaded) call the other copies, 0x0084D460 /
// 0x00849F20.
typedef StringMap<int, ECBase::ECString> IntECStringMap;

// StringMap::Find (0x004C5BF0) and StringMap::Erase (0x004C6410), out of line per
// map type: the position of the key, else an invalid cursor; the erased position's
// successor.
template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::Find(const K &key)
{
    Cursor result;
    typename Map::iterator it = map.find(key);
    if (it != map.end())
    {
        result.second = true;
        result.first = it;
    }
    return result;
}

// FUNCTION: 0x004C5BF0 StringMap<Math::VectorUA4f,ECBase::ECString>::Find
template __declspec(noinline) StringMap<Math::VectorUA4f, ECBase::ECString>::Cursor StringMap<
    Math::VectorUA4f, ECBase::ECString>::Find(const ECBase::ECString &);

template <class T, class K> __declspec(noalias) typename StringMap<T, K>::Cursor StringMap<T, K>::Erase(Cursor *where)
{
    Cursor next;
    if (where->second)
    {
        where->second = false;
        next.first = map.erase(where->first);
        if (next.first != map.end())
            next.second = true;
    }
    return next;
}

// FUNCTION: 0x004C6410 StringMap<ECResMan::RimEntry,ECBase::ECString>::Erase
template __declspec(noinline) __declspec(noalias) StringMap<ECResMan::RimEntry, ECBase::ECString>::Cursor StringMap<
    ECResMan::RimEntry, ECBase::ECString>::Erase(Cursor *);

// FUNCTION: 0x004C6A50 stdext::_Hash<ECString,int>::insert
template __declspec(noinline) IntECStringMap::Cursor IntECStringMap::Map::_Mybase::insert(
    const IntECStringMap::Map::value_type &);
