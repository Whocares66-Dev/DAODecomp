#include <map>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace std { template<> struct less<ECBase::ECString> { bool operator()(const ECBase::ECString&, const ECBase::ECString&) const; }; }
namespace ECBase {

template<class T> struct ECDynArray { char data[0x10]; };
}
// FUNCTION: 0x006F6F60 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Copy
template class std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >;
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >;
