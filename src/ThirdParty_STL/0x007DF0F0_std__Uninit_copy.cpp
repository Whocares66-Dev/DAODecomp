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

namespace CutscenePlayer {
struct BindRecord {
    int d[19];
    BindRecord& operator=(const BindRecord& o);
    bool operator==(const BindRecord& o) const { return d[0] == o.d[0]; }
    bool operator<(const BindRecord& o) const { return d[0] < o.d[0]; }
};
}
// FUNCTION: 0x007DF0F0 std::vector<CutscenePlayer::BindRecord>::_Ucopy
template class std::vector<CutscenePlayer::BindRecord>;
