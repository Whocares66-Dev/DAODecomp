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

struct OnlineRec68 { int d[26];   bool operator==(const OnlineRec68& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec68& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00491AB0 std::_Allocate<OnlineRec68*>
void* g_0_0 = (void*)(OnlineRec68*(*)(unsigned int,OnlineRec68*))&std::_Allocate<OnlineRec68 >;
