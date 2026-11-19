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

struct OnlineRec84 { int d[33];   bool operator==(const OnlineRec84& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x004752A0 std::_Allocate<OnlineRec84*>
void* g_0_0 = (void*)(OnlineRec84*(*)(unsigned int,OnlineRec84*))&std::_Allocate<OnlineRec84 >;
