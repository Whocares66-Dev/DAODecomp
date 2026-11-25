#include "FacialAnimation/FacialAnimationPlayer.h"
namespace FacialAnimation {
class PlayerState {
public:
    char pad0[0x34];
    int state;
};

}

// FUNCTION: 0x0084E890
bool FacialAnimation::FacialAnimationPlayer::IsPlaying()
{
    PlayerState* s = (FacialAnimation::PlayerState *)(actorInstance);
    if (s == 0) {
        return false;
    }
    return s->state != 2;
}
