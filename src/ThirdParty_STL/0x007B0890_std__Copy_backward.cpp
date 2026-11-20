// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace ECBase { struct ECString { int a; }; }
namespace ECBase { template<class T0> struct ECDynArray; }
namespace ECBase { template<> struct ECDynArray<ECBase::ECString> { int d[4];  ECDynArray<ECBase::ECString>& operator=(const ECDynArray<ECBase::ECString>&); bool operator==(const ECDynArray<ECBase::ECString>& o) const { return d[0] == o.d[0]; } bool operator<(const ECDynArray<ECBase::ECString>& o) const { return d[0] < o.d[0]; } }; ECDynArray<ECBase::ECString>& ECDynArray<ECBase::ECString>::operator=(const ECDynArray<ECBase::ECString>& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; return *this; } }
// FUNCTION: 0x007B0890 std::_Copy_backward_opt<ECBase::ECDynArray<ECBase::ECString>*>
void* g_0_0 = (void*)(ECBase::ECDynArray<ECBase::ECString>*(*)(ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>* >;
void* g_0_1 = (void*)(ECBase::ECDynArray<ECBase::ECString>*(*)(ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(ECBase::ECDynArray<ECBase::ECString>*(*)(ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(ECBase::ECDynArray<ECBase::ECString>*(*)(ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(ECBase::ECDynArray<ECBase::ECString>*(*)(ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ECBase::ECDynArray<ECBase::ECString>*,ECBase::ECDynArray<ECBase::ECString>*,std::forward_iterator_tag >;
