#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#define private public
#define protected public
#include <map>
#include <vector>
namespace std { template<> void vector<void*>::_Tidy(); }
namespace Math {  }
namespace ECBase { template<class T> class ECDynArray { public: std::vector<void*> data; }; }
// FUNCTION: 0x005011F0 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::erase
template class std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,ECBase::ECDynArray<Math::VectorUA4f> > >,false> >;
