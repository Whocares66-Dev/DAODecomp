#pragma once
#include "ECBase/ECHashParams.h"
namespace ECBase
{
template <class K, class V, class P = ECHashParams<K> > class ECHashMap : public stdext::hash_map<K, V, P>
{
  public:
    ECHashMap(const K &key = K(), const V &value = V()) : defaultKey(key), defaultValue(value)
    {
    }

    explicit ECHashMap(V defaultValue);

  protected:
    enum DefaultValueTag
    {
        WithDefaultValue
    };
    __forceinline ECHashMap(DefaultValueTag, const V &value)
        : Base(typename Base::key_compare(), typename Base::allocator_type()), defaultKey(), defaultValue(value)
    {
    }
    // the default value constructed, for a constructor body that assigns it
    __forceinline explicit ECHashMap(DefaultValueTag)
        : Base(typename Base::key_compare(), typename Base::allocator_type()), defaultKey()
    {
    }

  public:
    typedef stdext::hash_map<K, V, P> Base;
    // user-defined: copies only the hash_map and never the defaults at
    // +0x28/+0x2C. Its callers (Attribute<ECHashMap<unsigned int, IAttribute*>
    // >::Attribute 0x005C5C20 / 0x00895130, SetFromText 0x00413590) call the
    // out-of-line _Hash copy constructor (0x0040D6E0: list +4, bucket vector
    // +0x14, then _Copy 0x0040ABF0) and write nothing after it.
    __forceinline ECHashMap(const ECHashMap &other) : Base(other)
    {
    }
    // Inside the maps' out-of-line constructors and destructors (StringMap's 0x0056EDF0 / 0x0056A2A0, IdMap's
    // 0x00506970, NameValueMap's 0x004847A0) the table, key and default are handled in line.
    __forceinline ~ECHashMap()
    {
    }
    using Base::erase;
    typedef typename Base::iterator Iterator;
    typedef std::pair<Iterator, bool> Cursor;

    void Previous(Cursor *cursor)
    {
        if (cursor->second)
        {
            if (cursor->first == Base::begin())
            {
                cursor->second = false;
                return;
            }
            --cursor->first;
        }
    }

    Cursor erase(Cursor *cursor);
    // 0x00413100 (<unsigned int, SmartData::IAttribute*>, the address library's
    // ECHashMap<...>::Insert): __cdecl, the map pushed first
    // (SmartData::Attribute::AddMember's call at 0x00413385 pops 0xC); inserts
    // the pair unless the key is present (lower_bound 0x006FE370, then
    // hash_map<unsigned int,unsigned int>::insert 0x00827140)
    void __cdecl Insert(K key, V value);
    // out of line (0x008170B0 for <unsigned int, unsigned int>, the address
    // library's ECHashMap<unsigned int,?>::Find): the found value's address, or
    // the default value's when the key is absent (FlatFile::GetRefAtOffset
    // 0x00A2AEB0)
    V *Find(const K &key);

    __forceinline void Last(Cursor *cursor)
    {
        cursor->second = false;
        if (!Base::empty())
        {
            cursor->first = Base::end();
            cursor->second = true;
        }
        Previous(cursor);
    }

    __forceinline Cursor First()
    {
        Cursor cursor;
        if (!Base::empty())
        {
            cursor.first = Base::begin();
            cursor.second = true;
        }
        return cursor;
    }

    __forceinline const K &GetKey(Cursor &cursor)
    {
        return cursor.second ? cursor.first->first : defaultKey;
    }

    __forceinline V &GetValue(Cursor &cursor)
    {
        return cursor.second ? cursor.first->second : defaultValue;
    }

    __forceinline void Next(Cursor &cursor)
    {
        if (cursor.second)
        {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }
    // The position of key and whether it was found (0x005ABAF0 for <const wchar_t *, ?>, 0x00506730 for
    // <unsigned int, ECString>; StringMap's Find 0x004C5BF0 is the same code): the result cleared, lower_bound, then
    // the iterator and found set when it is not end(). Defined per instantiation in the file the exe places it in;
    // AnimationTree::FindEntryIndex 0x00812320 sees only this declaration.
    Cursor FindCursor(const K &key);

    // 0x0084CBF0: Next out of line (SmartData::MapMemberIteratorImpl::MoveNext 0x004067F0 passes the iterator's
    // map; ResMan's resource maps)
    void Advance(Cursor *cursor);

    K defaultKey;
    V defaultValue;
};

// erase(Cursor*) 0x004D0B30 (ECHashMap<ECString*, Resource*>): out of line, but
// its body is visible to its callers (ResourceSource::Close 0x004E6740 matches
// only so: dev/compiler_tips.md, a visible callee body)
template <class K, class V, class P> typename ECHashMap<K, V, P>::Cursor ECHashMap<K, V, P>::erase(Cursor *cursor)
{
    Cursor result;
    if (cursor->second)
    {
        cursor->second = false;
        result.first = Base::erase(cursor->first);
        if (result.first != Base::end())
            result.second = true;
    }
    return result;
}

template <class K, class V, class P> __declspec(noinline) void ECHashMap<K, V, P>::Advance(Cursor *cursor)
{
    Next(*cursor);
}

// Find's body is visible to its callers but stays out of line (its own copy per
// instantiation, e.g. 0x004DF9D0 for <unsigned int, TwoDimArrayCache::Entry*>):
// with only a declaration a caller treats the key it passes as escaped and
// re-reads it from the stack (TwoDimArrayCache::GetEntry 0x004E1140 keeps it in
// ebp).
template <class K, class V, class P> V *ECHashMap<K, V, P>::Find(const K &key)
{
    if (!this->empty())
    {
        typename Base::iterator i = this->lower_bound(key);
        if (i != this->end())
        {
            return &i->second;
        }
    }
    return &defaultValue;
}
} // namespace ECBase
