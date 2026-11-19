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

struct OnlineRec84 { int d[21];   bool operator==(const OnlineRec84& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00479B90 std::copy<OnlineRec84*>
void* g_0_0 = (void*)(OnlineRec84*(*)(OnlineRec84*,OnlineRec84*,OnlineRec84*))&std::copy<OnlineRec84*,OnlineRec84* >;
void* g_0_1 = (void*)(OnlineRec84*(*)(OnlineRec84*,OnlineRec84*,OnlineRec84*))&stdext::unchecked_copy<OnlineRec84*,OnlineRec84* >;
