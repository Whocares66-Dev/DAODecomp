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

namespace CCModule { struct TagIndexEntry { int d[34];   bool operator==(const TagIndexEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TagIndexEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x005FEA60 std::fill<CCModule::TagIndexEntry*>
void* g_0_0 = (void*)(void(*)(CCModule::TagIndexEntry*,CCModule::TagIndexEntry*,const CCModule::TagIndexEntry&))&std::fill<CCModule::TagIndexEntry*,CCModule::TagIndexEntry >;
