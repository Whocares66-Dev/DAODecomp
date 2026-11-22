#include <map>
#include "Math/VectorUA4f.h"
namespace ECBase {
template<class T> struct ECDynArray {
 ECDynArray();
 ECDynArray(const ECDynArray&);
 ECDynArray& operator=(const ECDynArray&);
 ~ECDynArray();
 int unk0[4];
};
}
// FUNCTION: 0x00501E40 std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>>::insert
template class std::map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f> >;
template class std::_Tree<std::_Tmap_traits<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>,std::less<unsigned int>,std::allocator<std::pair<const unsigned int,ECBase::ECDynArray<Math::VectorUA4f> > >,false> >;
