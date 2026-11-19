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

namespace Math { struct Vector4f { int d[4];  Vector4f& operator=(const Vector4f& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; return *this; } bool operator==(const Vector4f& o) const { return d[0] == o.d[0]; } bool operator<(const Vector4f& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0046C010 std::vector<Math::Vector4f>::erase
template class std::vector<Math::Vector4f >;
