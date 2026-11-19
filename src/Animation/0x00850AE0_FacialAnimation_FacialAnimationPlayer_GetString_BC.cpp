namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    char pad0[0xbc];
    int unkBC;
    int* GetString_BC();
};
}
// FUNCTION: 0x00850AE0
int* FacialAnimation::FacialAnimationPlayer::GetString_BC()
{
    return &unkBC;
}
