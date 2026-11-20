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

struct NxQuat { float x, y, z, w; ~NxQuat(); };
// FUNCTION: 0x00823B30 std::vector<NxQuat>::_Destroy
template class std::vector<NxQuat>;
