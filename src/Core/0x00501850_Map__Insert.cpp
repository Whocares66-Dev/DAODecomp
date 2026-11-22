#include <map>
#include "Math/VectorUA4f.h"
namespace ECBase { template<class T> struct ECDynArray { char pad[16]; ECDynArray(); ECDynArray(const ECDynArray&); ~ECDynArray(); ECDynArray& operator=(const ECDynArray&); }; }
// FUNCTION: 0x00501850 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Insert
template class std::map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f> >;
