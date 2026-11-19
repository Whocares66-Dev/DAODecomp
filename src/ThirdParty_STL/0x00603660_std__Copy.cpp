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

namespace CCModule { struct AreaListEntry { int d[11];  AreaListEntry& operator=(const AreaListEntry& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; return *this; } bool operator==(const AreaListEntry& o) const { return d[0] == o.d[0]; } bool operator<(const AreaListEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00603660 std::copy<CCModule::AreaListEntry*>
void* g_0_0 = (void*)(CCModule::AreaListEntry*(*)(CCModule::AreaListEntry*,CCModule::AreaListEntry*,CCModule::AreaListEntry*))&std::copy<CCModule::AreaListEntry*,CCModule::AreaListEntry* >;
void* g_0_1 = (void*)(CCModule::AreaListEntry*(*)(CCModule::AreaListEntry*,CCModule::AreaListEntry*,CCModule::AreaListEntry*))&stdext::unchecked_copy<CCModule::AreaListEntry*,CCModule::AreaListEntry* >;
