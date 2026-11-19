// Candidate for 0x00A69BA0 MovementAnimController::GetTransitionClipId.

class MovementAnimController {
public:
    char pad0[0x54];
    int mode;
    char pad1[0x5C - 0x58];
    int transitionClip;
    int nextStopClip;
    char pad2[0x6F - 0x64];
    bool strafing;
    static char s_startStopEnabled;
    int GetTransitionClipId(char param_1);
};

// FUNCTION: 0x00A69BA0
int MovementAnimController::GetTransitionClipId(char param_1)
{
    int iVar1 = 0;
    if (s_startStopEnabled != 0 && !strafing) {
        if (param_1 != 0 || mode != 8 || (iVar1 = transitionClip, iVar1 == 0)) {
            iVar1 = nextStopClip;
        }
        if (iVar1 == 1) {
            iVar1 = 0;
        }
    }
    return iVar1;
}
