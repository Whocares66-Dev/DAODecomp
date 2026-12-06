#include "PCH/CorePCH.h"
#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
#include <map>

// From src/Core/0x00501610_Map_erase_first_last.cpp
// FUNCTION: 0x00501610 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::erase
template class std::map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >;

// From src/Core/0x00501CC0_Map__Tidy.cpp
// FUNCTION: 0x00501CC0 std::_Tree<>::_Tidy
template void std::_Tree<std::_Tmap_traits<
    unsigned int, ECBase::ECDynArray<Math::Float4>, std::less<unsigned int>,
    std::allocator<std::pair<const unsigned int, ECBase::ECDynArray<Math::Float4> > >, false> >::_Tidy();

// From src/Core/0x005026F0_Map_operator.cpp
// FUNCTION: 0x005026F0 Map::operator=
template class Map<unsigned int, ECBase::ECDynArray<Math::Float4> >;
