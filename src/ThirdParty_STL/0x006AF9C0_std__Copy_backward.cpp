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

struct PrereqItem { int d[4];  PrereqItem& operator=(const PrereqItem& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; return *this; } bool operator==(const PrereqItem& o) const { return d[0] == o.d[0]; } bool operator<(const PrereqItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x006AF9C0 std::copy_backward<PrereqItem*>
void* g_0_0 = (void*)(PrereqItem*(*)(PrereqItem*,PrereqItem*,PrereqItem*))&std::copy_backward<PrereqItem*,PrereqItem* >;
void* g_0_1 = (void*)(PrereqItem*(*)(PrereqItem*,PrereqItem*,PrereqItem*))&stdext::unchecked_copy_backward<PrereqItem*,PrereqItem* >;

