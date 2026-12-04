#pragma once
#include "ECBase/ECHashParams.h"
#include <hash_map>
#include <string>

template <class T> class IdMap
{
  public:
    typedef stdext::hash_map<unsigned int, T, ECBase::ECHashParams<unsigned int> > Map;
    Map map;
    // Constructor stores prove offsets +0x28 and +0x2c.
    unsigned int unk28;
    T defaultValue;

    typedef std::pair<typename Map::iterator, bool> Cursor;
    Cursor Find(const unsigned int &id);   // 0x00506730
    bool Contains(const unsigned int &id); // 0x005CAA60: `!empty() && find != end`
    IdMap(T value = T());
    unsigned char Insert(unsigned int *key, const T &name);
};

template <class T> bool IdMap<T>::Contains(const unsigned int &id)
{
    return !map.empty() && map.find(id) != map.end();
}
