#include <map>
namespace ECBase {
struct ECString { char data[28]; ECString(); ECString(const ECString&); ~ECString(); bool operator<(const ECString&) const; };
template<class T> struct ECDynArray { char data[16]; ECDynArray(); ECDynArray(const ECDynArray&); ~ECDynArray(); };
}
// FUNCTION: 0x006F6EA0 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Copy
template class std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >;
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >;
