namespace FacialAnimation {
class PlayerState {
public:
    char pad0[0x34];
    int state;
};

class FacialAnimationPlayer {
public:
    char pad0[4];
    PlayerState* state;
    bool IsPlaying();
};
}

// FUNCTION: 0x0084E890
bool FacialAnimation::FacialAnimationPlayer::IsPlaying()
{
    PlayerState* s = state;
    if (s == 0) {
        return false;
    }
    return s->state != 2;
}
