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

struct NxQuat { float x, y, z, w;  ~NxQuat(); };
// FUNCTION: 0x00824410 std::vector<NxQuat>::_Tidy
template class std::vector<NxQuat >;
