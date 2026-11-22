#include "ECBase/ECString.h"
#include <utility>
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {};
}
// FUNCTION: 0x006F06E0 std::pair<ECBase::ECString const,ECBase::ECDynArray<ECBase::ECString>>::~pair
void instantiate_pair_destructor(std::pair<const ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >* p) { p->~pair(); }
