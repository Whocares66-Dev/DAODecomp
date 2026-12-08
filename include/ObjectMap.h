#pragma once
// ObjectMap: a std::map<unsigned int*, FloatyRef*> at +0 with its default key
// at +0xC and default value at +0x10 (the shape of Map<K,V> in Map.h with
// pointer keys); size 0x14 from the exe (structs.csv).
#include <map>
#include <stddef.h>
class CCObject;
class FloatyRef;

class ObjectMap
{
  public:
    void EraseAllWithValue(CCObject *owner); // 0x0063DD70

    std::map<unsigned int *, FloatyRef *> m_map; // +0x0
    unsigned int *m_defaultKey;                  // +0xC
    FloatyRef *m_defaultValue;                   // +0x10
};
