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

namespace Math { struct Matrix4x4f { int d[16];   bool operator==(const Matrix4x4f& o) const { return d[0] == o.d[0]; } bool operator<(const Matrix4x4f& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00500A50 std::vector<Math::Matrix4x4f>::push_back
template class std::vector<Math::Matrix4x4f >;
