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

namespace Math { struct CollisionOutputParameter { int d[16];  CollisionOutputParameter& operator=(const CollisionOutputParameter& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12]; d[13] = o.d[13]; d[14] = o.d[14]; d[15] = o.d[15]; return *this; } bool operator==(const CollisionOutputParameter& o) const { return d[0] == o.d[0]; } bool operator<(const CollisionOutputParameter& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00538B20 std::copy_backward<Math::CollisionOutputParameter*>
void* g_0_0 = (void*)(Math::CollisionOutputParameter*(*)(Math::CollisionOutputParameter*,Math::CollisionOutputParameter*,Math::CollisionOutputParameter*))&std::copy_backward<Math::CollisionOutputParameter*,Math::CollisionOutputParameter* >;
void* g_0_1 = (void*)(Math::CollisionOutputParameter*(*)(Math::CollisionOutputParameter*,Math::CollisionOutputParameter*,Math::CollisionOutputParameter*))&stdext::unchecked_copy_backward<Math::CollisionOutputParameter*,Math::CollisionOutputParameter* >;
