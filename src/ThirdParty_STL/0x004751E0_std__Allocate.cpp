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

struct OnlineRec24 { int d[9]; bool operator==(const OnlineRec24& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec24& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x004751E0 std::_Allocate<OnlineRec24>
void* g_0_0 = (void*)(OnlineRec24*(*)(unsigned int,OnlineRec24*))&std::_Allocate<OnlineRec24>;
