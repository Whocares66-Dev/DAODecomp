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

namespace GraphicsStructures { struct TriangleIndices16 { int d[1]; char x[2];  TriangleIndices16& operator=(const TriangleIndices16& o) { d[0] = o.d[0]; x[0] = o.x[0]; x[1] = o.x[1]; return *this; } bool operator==(const TriangleIndices16& o) const { return d[0] == o.d[0]; } bool operator<(const TriangleIndices16& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0058D180 std::vector<GraphicsStructures::TriangleIndices16>::erase
template class std::vector<GraphicsStructures::TriangleIndices16 >;
