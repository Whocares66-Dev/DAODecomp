#include <map>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class T> struct VectorUA4f { VectorUA4f(); VectorUA4f(const VectorUA4f&); ~VectorUA4f(); VectorUA4f& operator=(const VectorUA4f&); char pad[16]; }; }
typedef ECBase::VectorUA4f<Math::VectorUA4f> Value;
// FUNCTION: 0x007DEEE0 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::VectorUA4f<Math::VectorUA4f>>>::_Insert
template class std::map<unsigned int, Value>; template class std::_Tree<std::_Tmap_traits<unsigned int, Value, std::less<unsigned int>, std::allocator<std::pair<const unsigned int, Value> >, false> >;
