#include <map>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> struct ECDynArray { char data[16]; ECDynArray(); ECDynArray(const ECDynArray&); ~ECDynArray(); };
}
// FUNCTION: 0x006F6EA0 std::_Tree<std::_Tmap_traits<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>>::_Copy
typedef std::_Tree<std::_Tmap_traits<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>, std::less<ECBase::ECString>, std::allocator<std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > >, false> > StringArrayTree;
template void StringArrayTree::_Copy(const StringArrayTree&);
