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

struct NxVec3 { virtual void vf() {} int d[2];  ~NxVec3() {} bool operator==(const NxVec3& o) const { return d[0] == o.d[0]; } bool operator<(const NxVec3& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00825EC0 std::vector<NxVec3>::~vector
template class std::vector<NxVec3 >;
