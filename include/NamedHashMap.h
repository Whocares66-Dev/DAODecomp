#pragma once
// NamedHashMap: CCArea::creaturePools (StringMap<ECDynArray<unsigned int>*,
// ECString>, sizeof 0x48).
#include <stddef.h>
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

template <class K, class V> class DefaultHashMap : public StringMap<V, K>
{
  public:
    DefaultHashMap(V defaultValue = V()) : StringMap<V, K>(defaultValue)
    {
    }

  protected:
    __forceinline explicit DefaultHashMap(const typename StringMap<V, K>::Map &source) : StringMap<V, K>(source)
    {
    }

  public:
    ~DefaultHashMap();
};

template <class K, class V> DefaultHashMap<K, V>::~DefaultHashMap()
{
}

class NamedHashMap : public DefaultHashMap<ECBase::ECString, ECBase::ECDynArray<unsigned int> *>
{
  public:
    typedef DefaultHashMap<ECBase::ECString, ECBase::ECDynArray<unsigned int> *> Base;
    NamedHashMap(ECBase::ECDynArray<unsigned int> *defaultValue = 0); // 0x005CB3F0 (folded StringMap constructor)
    NamedHashMap(const NamedHashMap &source);                         // 0x0068A5B0
    void ClearAndDeleteValues();                                      // 0x00687F20
};
typedef char NamedHashMap_size[sizeof(NamedHashMap) == 0x48 ? 1 : -1];
