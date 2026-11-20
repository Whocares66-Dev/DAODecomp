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

struct OnlineRec48 { int d[18];   bool operator==(const OnlineRec48& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec48& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00491B10 std::_Allocate<OnlineRec48>
void* g_0_0 = (void*)(OnlineRec48*(*)(unsigned int,OnlineRec48*))&std::_Allocate<OnlineRec48 >;
