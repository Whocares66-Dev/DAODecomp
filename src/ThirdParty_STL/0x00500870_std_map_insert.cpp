#include <map>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
// FUNCTION: 0x00500870 std::_Tree<std::_Tmap_traits<unsigned int,Math::VectorUA4f>>::insert
template class std::map<unsigned int, Math::VectorUA4f>;
template class std::_Tree<std::_Tmap_traits<unsigned int, Math::VectorUA4f, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Math::VectorUA4f> >, false> >;
