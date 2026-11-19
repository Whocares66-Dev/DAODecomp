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

namespace CCArea { struct StageEntry { int d[3];   bool operator==(const StageEntry& o) const { return d[0] == o.d[0]; } bool operator<(const StageEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0067E4D0 std::copy<CCArea::StageEntry*>
void* g_0_0 = (void*)(CCArea::StageEntry*(*)(CCArea::StageEntry*,CCArea::StageEntry*,CCArea::StageEntry*))&std::copy<CCArea::StageEntry*,CCArea::StageEntry* >;
void* g_0_1 = (void*)(CCArea::StageEntry*(*)(CCArea::StageEntry*,CCArea::StageEntry*,CCArea::StageEntry*))&stdext::unchecked_copy<CCArea::StageEntry*,CCArea::StageEntry* >;
