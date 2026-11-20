#include <memory>
namespace FacialAnimation { namespace FacialAnimationPlayer {
class PoseEntry {
public:
    int unk00;
    float unk04[20];
    int unk54;
    PoseEntry& operator=(const PoseEntry&) throw();
    PoseEntry(const PoseEntry& other) throw() { *this = other; }
};
}}
// FUNCTION: 0x0084F0A0 std::_Uninit_fill_n
template void std::_Uninit_fill_n(FacialAnimation::FacialAnimationPlayer::PoseEntry*, unsigned int, const FacialAnimation::FacialAnimationPlayer::PoseEntry&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
