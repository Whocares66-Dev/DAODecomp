#include <vector>
namespace CutscenePlayer {
struct BindRecord {
    int unk0[19];
    BindRecord& operator=(const BindRecord&);
};
}
// FUNCTION: 0x007DD490 stdext::_Unchecked_move_backward<CutscenePlayer::BindRecord*,CutscenePlayer::BindRecord*>
template CutscenePlayer::BindRecord* stdext::_Unchecked_move_backward(CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord*, CutscenePlayer::BindRecord*);
