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

struct PrereqItem { int d[16];  PrereqItem& operator=(const PrereqItem& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12]; d[13] = o.d[13]; d[14] = o.d[14]; d[15] = o.d[15]; return *this; } bool operator==(const PrereqItem& o) const { return d[0] == o.d[0]; } bool operator<(const PrereqItem& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x0047CB10 std::copy_backward<PrereqItem*>
void* g_0_0 = (void*)(PrereqItem*(*)(PrereqItem*,PrereqItem*,PrereqItem*))&std::copy_backward<PrereqItem*,PrereqItem* >;
void* g_0_1 = (void*)(PrereqItem*(*)(PrereqItem*,PrereqItem*,PrereqItem*))&stdext::unchecked_copy_backward<PrereqItem*,PrereqItem* >;
