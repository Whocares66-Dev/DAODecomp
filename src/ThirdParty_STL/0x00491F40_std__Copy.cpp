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

struct OnlineRec68 { std::wstring w; int d[19];   bool operator==(const OnlineRec68& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec68& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00491F40 std::copy<OnlineRec68*>
void* g_0_0 = (void*)(OnlineRec68*(*)(OnlineRec68*,OnlineRec68*,OnlineRec68*))&std::copy<OnlineRec68*,OnlineRec68* >;
void* g_0_1 = (void*)(OnlineRec68*(*)(OnlineRec68*,OnlineRec68*,OnlineRec68*))&stdext::unchecked_copy<OnlineRec68*,OnlineRec68* >;
