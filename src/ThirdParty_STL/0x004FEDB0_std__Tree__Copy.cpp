// Use the address library's name for the value-taking node allocator.
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#define _Buynode _Buynode_value
#include <map>
#undef _Buynode
namespace Math {  }
// FUNCTION: 0x004FEDB0 std::_Tree::_Copy
template class std::_Tree<std::_Tmap_traits<unsigned int, Math::VectorUA4f, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Math::VectorUA4f> >, false> >;

