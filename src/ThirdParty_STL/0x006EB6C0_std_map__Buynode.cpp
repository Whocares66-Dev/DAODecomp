#include <map>
namespace ECBase {
struct ECString { char data[0x1c]; bool operator<(const ECString&) const; };
template<class T> struct ECDynArray { char data[0x10]; };
}
// FUNCTION: 0x006EB6C0 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Buynode
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >;
