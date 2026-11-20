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

namespace CCModule {
struct TagIndexEntry {
    int d[34];
    bool operator==(const TagIndexEntry& o) const { return d[0] == o.d[0]; }
    bool operator<(const TagIndexEntry& o) const { return d[0] < o.d[0]; }
};
}
// FUNCTION: 0x005FFE60 std::vector<CCModule::TagIndexEntry>::_Ucopy
template class std::vector<CCModule::TagIndexEntry>;

