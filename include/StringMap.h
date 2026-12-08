#pragma once
// StringMap<T>: ECBase::ECHashMap<ECString, T> (the hash map at +0, the default key string at +0x28, the default
// value at +0x44). The exe has one template for both: the constructors (0x0056DE00, 0x0084A7D0, 0x005CB3F0) build the
// table, the key and the default as NameValueMap's 0x00489200 and IdMap's 0x005CB2D0 do; Find 0x004C5BF0 is
// ECHashMap<const wchar_t *, ?>::FindCursor 0x005ABAF0, FindOrDefault 0x00680000 is ECHashMap<unsigned int, ?>::Find
// 0x008170B0, Erase 0x004C6410 is ECHashMap::erase 0x004D0B30, and the walk's Advance 0x0084CBF0 serves both the
// facial animation maps and SmartData's ECHashMap<unsigned int, IAttribute *>. The members declared here carry the
// address library's StringMap names until it names them on ECHashMap.
#include <utility>
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "ECBase/ECHashMap.h"

template <class T, class K = ECBase::ECString> class StringMap : public ECBase::ECHashMap<K, T>
{
  public:
    typedef ECBase::ECHashMap<K, T> HashMap;
    typedef typename HashMap::Base Map;
    typedef typename HashMap::Cursor Cursor;
    typedef std::pair<typename Map::const_iterator, bool> ConstCursor;

    struct Iterator
    {
        bool valid;
        typename Map::iterator it;
        struct UninitTag
        {
        };
        __forceinline explicit Iterator(UninitTag)
        {
        }
        __forceinline Iterator() : valid(false)
        {
        }
    };

  protected:
    __forceinline explicit StringMap(const HashMap &source) : HashMap(source)
    {
    }

  public:
    StringMap(T defaultValue = T());   // 0x0056DE00 (morph parameter arrays)
    StringMap(const StringMap &other); // 0x0056EDF0 (morph parameter arrays)
    ~StringMap();                      // 0x0056A2A0
    T *FindOrDefault(const K &key);    // 0x00680000 (<Morph::NodeInfo>): find, else &defaultValue
    Cursor Find(const K &key);         // 0x004C5BF0
    // 0x004C6410 (<ECResMan::RimEntry>, ret 4 with the hidden result): erases the cursor's entry if it is valid
    // (invalidating it) and returns the following position (ResMan::UnregisterRimsOfSource 0x004C65F0)
    __declspec(noalias) Cursor Erase(Cursor *where);
    // 0x00569BA0, one body for both cursor kinds (ObjectNodeEmitter::SetUserParameters 0x005413E0 converts Find's
    // result to the const cursor, copying it member by member)
    const T &GetValueOrDefault(const Cursor &cursor) const;
    const T &GetValueOrDefault(const ConstCursor &cursor) const;
    // 0x0084D460 (<unsigned int>, ret 8; the library's StringMap<unsigned
    // int>::Insert): copies the key, reads *value and inserts the pair into the
    // hash map; returns the insertion's bool (MoviePlayerInternal::Preload
    // 0x00468E20)
    bool Insert(const K &key, const T &value);
    __forceinline bool HasKey(const K &key)
    {
        return !this->empty() && this->find(key) != this->end();
    }

    __forceinline void Begin(Cursor &cursor)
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

    __forceinline Iterator Begin()
    {
        Iterator first((typename Iterator::UninitTag()));
        if (!this->empty())
        {
            first.it = this->begin();
            first.valid = true;
        }
        else
        {
            first.valid = false;
        }
        return first;
    }

    // The walk's first position out of line (FacialAnimationManager::LoadAnimSetFromResource 0x0084DBA0 calls it
    // with the map in ecx and the cursor's address), else an invalid cursor.
    __declspec(noalias) void GetFirst(Cursor *cursor); // 0x004CD5E0
};

template <class T, class K>
StringMap<T, K>::StringMap(T defaultValue) : HashMap(HashMap::WithDefaultValue, defaultValue)
{
}

template <class T, class K> StringMap<T, K>::StringMap(const StringMap &other) : HashMap(other)
{
}

template <class T, class K> StringMap<T, K>::~StringMap()
{
}

template <class T, class K> bool StringMap<T, K>::Insert(const K &key, const T &value)
{
    return this->insert(typename Map::value_type(key, value)).second;
}

template <class T, class K> T *StringMap<T, K>::FindOrDefault(const K &key)
{
    if (!this->empty())
    {
        typename Map::iterator it = this->find(key);
        if (it != this->end())
            return &it->second;
    }
    return &this->defaultValue;
}

template <class T, class K> __declspec(noalias) void StringMap<T, K>::GetFirst(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return;
    }
    cursor->first = this->begin();
    cursor->second = true;
}

template <class T, class K> const T &StringMap<T, K>::GetValueOrDefault(const Cursor &cursor) const
{
    if (cursor.second)
    {
        return cursor.first->second;
    }
    return this->defaultValue;
}

template <class T, class K> const T &StringMap<T, K>::GetValueOrDefault(const ConstCursor &cursor) const
{
    if (cursor.second)
    {
        return cursor.first->second;
    }
    return this->defaultValue;
}
