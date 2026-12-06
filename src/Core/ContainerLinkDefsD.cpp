#include "PCH/CorePCH.h"
#include "WStringMap.h"

// Bucket A (no debug info) explicit instantiations of WStringMap.
// Bucket B (/Z7) instantiations live in ContainerLinkDefsD_B.cpp.

template <class T> bool WStringMap<T>::Contains(const ECBase::ECString &key)
{
    return map.find(key) != map.end();
}

// FUNCTION: 0x005B8710 WStringMap<int>::WStringMap
template WStringMap<int>::WStringMap(int);

template bool WStringMap<float>::Contains(const ECBase::ECString &);
