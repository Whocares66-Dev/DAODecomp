#include <vector>
namespace FacialAnimation { class FacialAnimationPlayer { public: struct PoseEntry { int d[22]; bool operator==(const PoseEntry& o) const { return d[0]==o.d[0]; } bool operator<(const PoseEntry& o) const { return d[0]<o.d[0]; } }; }; }
// FUNCTION: 0x0084F0D0 std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::_Ufill
template class std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>;
