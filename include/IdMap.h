#pragma once
#include "ECBase/ECHashParams.h"
#include <hash_map>
#include <string>

template <class T, class K = int> class IdMap
{
  public:
    typedef stdext::hash_map<K, T, ECBase::ECHashParams<K> > Map;
    Map map;
    // Constructor stores prove offsets +0x28 and +0x2c.
    unsigned int unk28;
    T defaultValue;

    typedef std::pair<typename Map::iterator, bool> Cursor;
    Cursor Find(const K &id);   // 0x00506730 (<ECString, unsigned int>)
    bool Contains(const K &id); // 0x005CAA60 (<ECString, int>): `!empty() && find != end`
    IdMap(T value = T());
    unsigned char Insert(K *key, const T &name);
};

template <class T, class K> bool IdMap<T, K>::Contains(const K &id)
{
    return !map.empty() && map.find(id) != map.end();
}
