#pragma once
#include "ECBase/ECHashParams.h"
namespace ECBase
{
template <class K, class V, class P = ECHashParams<K> > class ECHashMap : public stdext::hash_map<K, V, P>
{
  public:
    ECHashMap(const K &key, const V &value) : defaultKey(key), defaultValue(value)
    {
    }

    // The table, the default key value-initialized and the default value from the argument. In line for scalar
    // keys and values (SmartObject's member table); out of line where a string is involved (0x00489200 for
    // <ECString, ECString>, 0x00506BD0 for <unsigned int, ECString>, 0x005CB3F0 for <ECString, int>); some
    // instantiations' copies are defined in the file the exe places them in.
    explicit ECHashMap(V value = V()) : defaultKey(), defaultValue(value)
    {
    }

    typedef stdext::hash_map<K, V, P> Base;
    // user-defined: copies only the hash_map and never the defaults at
    // +0x28/+0x2C. Its callers (Attribute<ECHashMap<unsigned int, IAttribute*>
    // >::Attribute 0x005C5C20 / 0x00895130, SetFromText 0x00413590) call the
    // out-of-line _Hash copy constructor (0x0040D6E0: list +4, bucket vector
    // +0x14, then _Copy 0x0040ABF0) and write nothing after it; for a string key it
    // stays out of line (0x0056C470, 0x0068A5B0).
    ECHashMap(const ECHashMap &other) : Base(other)
    {
    }
    // Likewise assigns only the hash_map: EC::ModelPlacement::operator= 0x005CEDD0 copies its user parameter map
    // with _Hash::_Copy 0x005CD750 alone, the defaults untouched.
    ECHashMap &operator=(const ECHashMap &other)
    {
        Base::operator=(other);
        return *this;
    }
    ~ECHashMap()
    {
    }
    using Base::erase;
    typedef typename Base::iterator Iterator;
    typedef std::pair<Iterator, bool> Cursor;
    typedef std::pair<typename Base::const_iterator, bool> ConstCursor;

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
    // 0x00413100 (<unsigned int, SmartData::IAttribute*>): __cdecl, the map pushed first
    // (SmartData::Attribute::AddMember's call at 0x00413385 pops 0xC); inserts
    // the pair unless the key is present (lower_bound 0x006FE370, then
    // hash_map<unsigned int,unsigned int>::insert 0x00827140)
    void __cdecl InsertIfAbsent(K key, V value);
    // insert(value_type(key, value)).second (0x00412E20 <unsigned int, ECString>, 0x005CB360 <int, ECString>,
    // 0x0084D460 <ECString, unsigned int>; ret 8)
    bool Insert(const K &key, const V &value);
    // !empty() && find(key) != end(), out of line (0x005CAA60 for <int, ECString>)
    bool Contains(const K &key);
    bool HasKey(const K &key)
    {
        return !this->empty() && this->find(key) != this->end();
    }
    // out of line (0x008170B0 for <unsigned int, unsigned int>, the address
    // library's ECHashMap<unsigned int,?>::Find): the found value's address, or
    // the default value's when the key is absent (FlatFile::GetRefAtOffset
    // 0x00A2AEB0)
    V *Find(const K &key);

    void Last(Cursor *cursor)
    {
        cursor->second = false;
        if (!Base::empty())
        {
            cursor->first = Base::end();
            cursor->second = true;
        }
        Previous(cursor);
    }

    Cursor First()
    {
        Cursor cursor;
        if (!Base::empty())
        {
            cursor.first = Base::begin();
            cursor.second = true;
        }
        return cursor;
    }

    const K &GetKey(Cursor &cursor)
    {
        return cursor.second ? cursor.first->first : defaultKey;
    }

    V &GetValue(Cursor &cursor)
    {
        return cursor.second ? cursor.first->second : defaultValue;
    }
    // The same out of line (0x00569BA0 for <ECString, ?>), on a cursor its caller holds const
    // (Morph::FindBlueprintNode 0x0056B400, ObjectNodeEmitter::SetUserParameters 0x005413E0).
    V &GetValue(const Cursor &cursor);
    const V &GetValue(const ConstCursor &cursor) const;

    void Begin(Cursor &cursor)
    {
        if (this->size() != 0)
        {
            cursor.first = this->begin();
            cursor.second = true;
        }
        else
        {
            cursor.second = false;
        }
    }

    void Next(Cursor &cursor)
    {
        if (cursor.second)
        {
            ++cursor.first;
            if (cursor.first == end())
                cursor.second = false;
        }
    }
    // Returns the key's position and whether it was found. DependencyList and AnimationTree
    // share 0x005ABAF0 for const wchar_t * keys. MaterialParameterNames uses 0x00506730 for unsigned int keys.
    Cursor FindCursor(const K &key);

    // The walk's first position out of line (0x004CD5E0; FacialAnimationManager::LoadAnimSetFromResource 0x0084DBA0
    // calls it with the map in ecx and the cursor's address), else an invalid cursor.
    void GetFirst(Cursor *cursor);
    // 0x0084D120 for facial animation blueprints. Erases the entry before deleting its value.
    void EraseAndDelete(const K &key);
    // Deletes every value, then clear() (0x00687F20 for CCArea's creature pools).
    void ClearAndDeleteValues();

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

template <class K, class V, class P> typename ECHashMap<K, V, P>::Cursor ECHashMap<K, V, P>::FindCursor(const K &key)
{
    Cursor r;
    r.second = false;
    typename Base::iterator i = this->find(key);
    if (i != this->end())
    {
        r.second = true;
        r.first = i;
    }
    return r;
}

template <class K, class V, class P> void ECHashMap<K, V, P>::Advance(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
            cursor->second = false;
    }
}

template <class K, class V, class P> bool ECHashMap<K, V, P>::Insert(const K &key, const V &value)
{
    return this->insert(typename Base::value_type(key, value)).second;
}

template <class K, class V, class P> bool ECHashMap<K, V, P>::Contains(const K &key)
{
    return !this->empty() && this->find(key) != this->end();
}

template <class K, class V, class P> V &ECHashMap<K, V, P>::GetValue(const Cursor &cursor)
{
    if (cursor.second)
    {
        return cursor.first->second;
    }
    return defaultValue;
}

template <class K, class V, class P> const V &ECHashMap<K, V, P>::GetValue(const ConstCursor &cursor) const
{
    if (cursor.second)
    {
        return cursor.first->second;
    }
    return defaultValue;
}

template <class K, class V, class P> void ECHashMap<K, V, P>::GetFirst(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return;
    }
    cursor->first = this->begin();
    cursor->second = true;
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
