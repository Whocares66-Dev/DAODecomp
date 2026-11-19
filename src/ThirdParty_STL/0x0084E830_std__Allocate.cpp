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
// FUNCTION: 0x0084E830 std::_Allocate<FacialAnimation::FacialAnimationPlayer::PoseEntry*>
void* g_0_0 = (void*)(FacialAnimation::FacialAnimationPlayer::PoseEntry*(*)(unsigned int,FacialAnimation::FacialAnimationPlayer::PoseEntry*))&std::_Allocate<FacialAnimation::FacialAnimationPlayer::PoseEntry >;
