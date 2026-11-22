#include <map>
#include <string>
namespace ECBase {
struct ECString { int pad[7]; ECString(); ECString(const ECString&); ~ECString(); ECString& operator=(const ECString&); bool operator<(const ECString&) const; };
template<class T> struct ECDynArray { int pad[4]; ECDynArray(); ECDynArray(const ECDynArray&); ~ECDynArray(); ECDynArray& operator=(const ECDynArray&); };
}
// FUNCTION: 0x006F59E0 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Insert
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >;

