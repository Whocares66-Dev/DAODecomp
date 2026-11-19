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
// FUNCTION: 0x00479BC0 std::copy<OnlineFeatures::Achievement*>
void* g_0_0 = (void*)(OnlineFeatures::Achievement*(*)(OnlineFeatures::Achievement*,OnlineFeatures::Achievement*,OnlineFeatures::Achievement*))&std::copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement* >;
void* g_0_1 = (void*)(OnlineFeatures::Achievement*(*)(OnlineFeatures::Achievement*,OnlineFeatures::Achievement*,OnlineFeatures::Achievement*))&stdext::unchecked_copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement* >;
