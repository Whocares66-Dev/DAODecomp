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

struct GFxValue { int d[4];  GFxValue& operator=(const GFxValue& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; return *this; } bool operator==(const GFxValue& o) const { return d[0] == o.d[0]; } bool operator<(const GFxValue& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00519150 std::copy_backward<GFxValue*>
void* g_0_0 = (void*)(GFxValue*(*)(GFxValue*,GFxValue*,GFxValue*))&std::copy_backward<GFxValue*,GFxValue* >;
void* g_0_1 = (void*)(GFxValue*(*)(GFxValue*,GFxValue*,GFxValue*))&stdext::unchecked_copy_backward<GFxValue*,GFxValue* >;
