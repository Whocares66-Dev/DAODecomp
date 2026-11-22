#include "ECBase/ECString.h"
#include <map>
namespace ECBase {
template<class T> struct ECDynArray { int pad[4]; ECDynArray(); ECDynArray(const ECDynArray&); ~ECDynArray(); ECDynArray& operator=(const ECDynArray&); };
}
typedef std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> > StringArrayTree;
// FUNCTION: 0x006F4C30 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Buynode
template StringArrayTree::_Nodeptr StringArrayTree::_Buynode(StringArrayTree::_Nodeptr, StringArrayTree::_Nodeptr, StringArrayTree::_Nodeptr, const StringArrayTree::value_type&, char);
