#include "PCH/CorePCH.h"
#include "WStringMap.h"

template <class T> bool WStringMap<T>::Contains(const ECBase::ECString &key)
{
    return map.find(key) != map.end();
}

// FUNCTION: 0x00569F00 WStringMap<unsigned int>::Contains
template bool WStringMap<unsigned int>::Contains(const ECBase::ECString &);
