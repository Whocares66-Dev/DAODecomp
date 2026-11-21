#include "../../include/EC/ModelPlacementOverrides.h"

namespace stdext {
template<class K, class V>
hash_map<K, V>::hash_map(const hash_compare<K>& a, const std::allocator<std::pair<const K, V> >& b) {
    typename std::list<std::pair<const K, V> >::iterator c;
    c.node = unk4.head;
    c.container = &unk4;
    unk10._Construct_n(9, c);
    unk20 = 1;
    unk24 = 1;
}
}

// From src/World/0x0054E770_EC_ModelPlacementOverrides_ModelPlacementOverrides.cpp
namespace EC {
// FUNCTION: 0x0054E770
ModelPlacementOverrides::ModelPlacementOverrides(Math::VectorUA4f v)
    : parameters(stdext::hash_compare<unsigned int>(), std::allocator<std::pair<const unsigned int, std::wstring> >()), value(&v) {
}
}

// From src/World/0x005CED70_EC_ModelPlacementOverrides_ModelPlacementOverrides_constEC_ModelPlacementOverrid.cpp
namespace EC {
// FUNCTION: 0x005CED70
ModelPlacementOverrides::ModelPlacementOverrides(const ModelPlacementOverrides& other)
    : parameters(other.parameters) {
}
}

