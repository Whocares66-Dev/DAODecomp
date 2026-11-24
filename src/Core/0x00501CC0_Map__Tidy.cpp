// The tree's _Tidy of Map<unsigned int, ECDynArray<Math::Float4>> (the library names it Map<...>::_Tidy): erase(begin, end),
// free the head node, zero the size. Instantiated from the real std::map.
#include "Map.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"

// FUNCTION: 0x00501CC0 std::_Tree<>::_Tidy
template void std::_Tree<std::_Tmap_traits<unsigned int, ECBase::ECDynArray<Math::Float4>, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, ECBase::ECDynArray<Math::Float4> > >, false> >::_Tidy();
