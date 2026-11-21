#include <map>
#include <string>
namespace ECBase {
typedef std::wstring ECString;
template<class T> struct ECDynArray { int data[4]; };
}
// FUNCTION: 0x006EE3E0 std::_Tree::_Lbound
template class std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >;
template class std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> >;
