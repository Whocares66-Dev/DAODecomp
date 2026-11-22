#include "ECBase/ECString.h"
namespace std { template<> vector<ECBase::ECString>::~vector(); }
#include <map>
namespace ECBase {
template<class T> struct ECDynArray { std::vector<ECString> value; };
}
// FUNCTION: 0x006F14F0 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Erase
template void std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >::_Erase(_Nodeptr);


