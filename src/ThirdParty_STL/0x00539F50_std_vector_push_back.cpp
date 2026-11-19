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

namespace Math { struct CollisionOutputParameter { int d[16];   bool operator==(const CollisionOutputParameter& o) const { return d[0] == o.d[0]; } bool operator<(const CollisionOutputParameter& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00539F50 std::vector<Math::CollisionOutputParameter>::push_back
template class std::vector<Math::CollisionOutputParameter >;
