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
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)

// Keep the existing out-of-line element-copy specialization as a call.
namespace std {
template<> Math::CollisionOutputParameter* _Copy_opt(
    Math::CollisionOutputParameter*, Math::CollisionOutputParameter*,
    Math::CollisionOutputParameter*, forward_iterator_tag,
    _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x005CFD10 std::copy<Math::CollisionOutputParameter*>
void* g_0_0 = (void*)(Math::CollisionOutputParameter*(*)(Math::CollisionOutputParameter*,Math::CollisionOutputParameter*,Math::CollisionOutputParameter*))&std::copy<Math::CollisionOutputParameter*,Math::CollisionOutputParameter* >;
void* g_0_1 = (void*)(Math::CollisionOutputParameter*(*)(Math::CollisionOutputParameter*,Math::CollisionOutputParameter*,Math::CollisionOutputParameter*))&stdext::unchecked_copy<Math::CollisionOutputParameter*,Math::CollisionOutputParameter* >;


