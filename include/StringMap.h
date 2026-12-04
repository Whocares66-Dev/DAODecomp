#pragma once
// StringMap<T>: the engine's map from wide strings to T with a default value,
// 0x44 + sizeof(T) bytes (dev/2026-11-24-cluster-CO6.md). Morph::NodeInfo's
// constructor 0x0056B040 (which the library names Morph::NodeInfo::NodeInfo):
// stdext::hash_map's constructor on +0 (0x28 bytes), a std::wstring at +0x28,
// the default T at +0x44, T taken by value (ret 0x24). GetValueOrDefault
// 0x00569BA0 returns +0x44 when not found. The default value has a default
// (Morph's targets pair constructor 0x0056C690 builds its StringMap with a
// pushed 0).
#include <string>
#include <hash_map>
#include <utility>
#include "ECBase/ECStringHashParams.h"

// K is the key string: std::wstring where the exe's own name says so (Morph),
// ECBase::ECString for the engine's own maps (TexManager::PendingLoads, keyed
// by the lowered texture name).
template <class T, class K = std::wstring> class StringMap
{
  public:
    typedef stdext::hash_map<K, T> Map;
    typedef std::pair<typename Map::iterator, bool> Cursor;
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
    explicit StringMap(const Map &source);

  public:
    StringMap(T defaultValue = T());   // 0x0056DE00 (morph parameter arrays)
    StringMap(const StringMap &other); // 0x0056EDF0 (morph parameter arrays)
    ~StringMap();                      // 0x0056A2A0
    T *FindOrDefault(const K &key);    // 0x00680000 (<Morph::NodeInfo>): find, else &defaultValue
    Cursor Find(const K &key);         // 0x004C5BF0
    // 0x004C6410 (<ECResMan::RimEntry>, ret 4 with the hidden result): erases the cursor's entry if it is valid
    // (invalidating it) and returns the following position (ResMan::UnregisterRimsOfSource 0x004C65F0)
    __declspec(noalias) Cursor Erase(Cursor *where);
    const T &GetValueOrDefault(const ConstCursor &cursor) const; // 0x00569BA0
    const T &GetValueOrDefault(const Cursor &cursor) const;      // 0x00569BA0 for facial animation sets
    // 0x0084D460 (<unsigned int>, ret 8; the library's StringMap<unsigned
    // int>::Insert): copies the key, reads *value and inserts the pair into the
    // hash map; returns the insertion's bool (MoviePlayerInternal::Preload
    // 0x00468E20)
    bool Insert(const K &key, const T &value);
    __forceinline bool HasKey(const K &key)
    {
        return !map.empty() && map.find(key) != map.end();
    }

    __forceinline void Begin(Cursor &cursor)
    {
        if (map.size() != 0)
        {
            cursor.first = map.begin();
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
        if (!map.empty())
        {
            first.it = map.begin();
            first.valid = true;
        }
        else
        {
            first.valid = false;
        }
        return first;
    }

    // the engine maps' cursor walk (ECHashMap's First/GetValue/Next): ~Morph
    // 0x0056EC40 walks its nodes so, the cursor's copy of the iterator keeping
    // every checked-iterator test the exe makes
    __forceinline Cursor First()
    {
        Cursor cursor;
        if (!map.empty())
        {
            cursor.first = map.begin();
            cursor.second = true;
        }
        return cursor;
    }
    __forceinline T &GetValue(Cursor &cursor)
    {
        return cursor.second ? cursor.first->second : defaultValue;
    }
    __forceinline void Next(Cursor &cursor)
    {
        if (cursor.second)
        {
            ++cursor.first;
            if (cursor.first == map.end())
                cursor.second = false;
        }
    }

    // The same walk out of line (FacialAnimationManager::LoadAnimSetFromResource
    // 0x0084DBA0 calls both with the map in ecx and the cursor's address): the
    // first position, else an invalid cursor; then the next position.
    __declspec(noalias) void GetFirst(Cursor *cursor); // 0x004CD5E0
    __declspec(noalias) void Advance(Cursor *cursor);  // 0x0084CBF0

    Map map;        // +0x00
    K name;         // +0x28 (default-constructed; not read yet)
    T defaultValue; // +0x44
};

template <class T, class K> StringMap<T, K>::StringMap(T defaultValue) : defaultValue(defaultValue)
{
}

template <class T, class K>
StringMap<T, K>::StringMap(const StringMap &other) : map(other.map), name(other.name), defaultValue(other.defaultValue)
{
}

template <class T, class K> StringMap<T, K>::~StringMap()
{
}

template <class T, class K> bool StringMap<T, K>::Insert(const K &key, const T &value)
{
    return map.insert(typename Map::value_type(key, value)).second;
}

template <class T, class K> T *StringMap<T, K>::FindOrDefault(const K &key)
{
    if (!map.empty())
    {
        typename Map::iterator it = map.find(key);
        if (it != map.end())
            return &it->second;
    }
    return &defaultValue;
}

template <class T, class K> __declspec(noalias) void StringMap<T, K>::GetFirst(Cursor *cursor)
{
    if (map.empty())
    {
        cursor->second = false;
        return;
    }
    cursor->first = map.begin();
    cursor->second = true;
}

template <class T, class K> const T &StringMap<T, K>::GetValueOrDefault(const ConstCursor &cursor) const
{
    if (cursor.second)
    {
        return cursor.first->second;
    }
    return defaultValue;
}
