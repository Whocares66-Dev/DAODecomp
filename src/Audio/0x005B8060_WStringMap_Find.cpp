#include "WStringMap.h"

// FUNCTION: 0x005B8060
template<class T>
T WStringMap<T>::FindValue(const ECBase::ECString& key)
{
    FindResult r = Find(key);
    if (!r.found) {
        return 0;
    }
    return r.it->second;
}

template void* WStringMap<void*>::FindValue(const ECBase::ECString& key);
