#include <memory>
namespace FacialAnimation { namespace FacialAnimationPlayer {
struct PoseEntry { int unk00; float unk04[20]; int unk54;
    PoseEntry() {}
    PoseEntry(const PoseEntry& o) throw() { *this = o; }
    PoseEntry& operator=(const PoseEntry&) throw(); };
} }
using FacialAnimation::FacialAnimationPlayer::PoseEntry;
// FUNCTION: 0x0084EEB0 std::_Uninit_copy<FacialAnimation::FacialAnimationPlayer::PoseEntry *,FacialAnimation::FacialAnimationPlayer::PoseEntry *>
template PoseEntry* std::_Uninit_copy(PoseEntry*, PoseEntry*, PoseEntry*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
