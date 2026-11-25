#include "ECBase/ECHashMap.h"

namespace SmartData { class IAttribute; }

template<class K, class V, class P> void __cdecl ECBase::ECHashMap<K, V, P>::Insert(K key, V value)
{
    if (!this->empty()) {
        if (this->find(key) != this->end())
            return;
    }
    this->insert(std::pair<K, V>(key, value));
}

// FUNCTION: 0x00413100 ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>::Insert
template void __cdecl ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >::Insert(unsigned int, SmartData::IAttribute*);
