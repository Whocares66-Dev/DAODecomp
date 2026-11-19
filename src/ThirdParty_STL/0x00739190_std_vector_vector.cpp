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

namespace GUICharGen { struct SliderEntry { virtual void vf() {} int d[18];  ~SliderEntry() {} bool operator==(const SliderEntry& o) const { return d[0] == o.d[0]; } bool operator<(const SliderEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00739190 std::vector<GUICharGen::SliderEntry>::~vector
template class std::vector<GUICharGen::SliderEntry >;
