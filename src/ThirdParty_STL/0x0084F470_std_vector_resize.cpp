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

namespace FacialAnimation { namespace FacialAnimationPlayer { struct PoseEntry { int d[22];   bool operator==(const PoseEntry& o) const { return d[0] == o.d[0]; } bool operator<(const PoseEntry& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x0084F470 std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::resize
template class std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry >;
