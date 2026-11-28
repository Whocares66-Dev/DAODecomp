#pragma once
#include <hash_map>
#include <string>

template <class T> class IdMap
{
  public:
    stdext::hash_map<unsigned int, T> map;
    // Constructor stores prove offsets +0x28 and +0x2c.
    unsigned int unk28;
    T defaultValue;

    IdMap(T value = T());
    unsigned char Insert(unsigned int *key, const T &name);
};
