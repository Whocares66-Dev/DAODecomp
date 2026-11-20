#pragma inline_depth(6)
#include <map>
#include <vector>
namespace Math { struct VectorUA4f { float x,y,z,w; }; }
namespace ECBase { template<class T> class ECDynArray { public: std::vector<void*> items; }; }
// FUNCTION: 0x005011B0 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::_Erase
template class std::map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f>>;
