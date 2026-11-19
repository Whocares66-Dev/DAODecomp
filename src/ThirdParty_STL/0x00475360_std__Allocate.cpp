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

namespace OnlineFeatures { struct Achievement { int d[73];   bool operator==(const Achievement& o) const { return d[0] == o.d[0]; } bool operator<(const Achievement& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00475360 std::_Allocate<OnlineFeatures::Achievement*>
void* g_0_0 = (void*)(OnlineFeatures::Achievement*(*)(unsigned int,OnlineFeatures::Achievement*))&std::_Allocate<OnlineFeatures::Achievement >;
