#pragma inline_depth(6)
#include <map>
#include <vector>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {  }
namespace ECBase { template<class T> class ECDynArray { public: std::vector<void*> items; }; }
// FUNCTION: 0x005011B0 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Erase
template class std::map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f>>;
