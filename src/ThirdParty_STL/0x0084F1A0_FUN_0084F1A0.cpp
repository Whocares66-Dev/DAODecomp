// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; real VC8 vector::_Insert_n with 88-byte PoseEntry, copy constructor using assignment and empty destructor matches. NAME: 0x0084F0D0 std::uninitialized_fill_n cannot be right as the sole name because the real VC8 vector::_Insert_n calls its vector::_Ufill member at that address, with identical bytes; likely folded code or library naming issue. Tried element layouts, constructors, exception specifications, and destructors.
#include <vector>
namespace FacialAnimation { namespace FacialAnimationPlayer {
struct PoseEntry { int unk00; float unk04[20]; int unk54; PoseEntry() {} PoseEntry(const PoseEntry& o) throw() { *this = o; } PoseEntry& operator=(const PoseEntry&) throw(); ~PoseEntry() {} };
} }
// Inserts copies of a pose entry into the vector.
// FUNCTION: 0x0084F1A0 std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::_Insert_n
template class std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>;
