#include <math.h>

struct AnimNodeStub {
    char pad0[0x20];
    float x;
    float y;
    float z;
};

class AnimBase {
public:
    AnimNodeStub* GetNodeById(int id);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    static char s_startStopEnabled;
    int mode;
    int transitionClip;
    int nextStopClip;
    bool strafing;
    int GetTransitionClipId(char param_1);
    float StopTriggerGuard();
};

// 0x00A69BA0, the matched callee, visible to the whole-program pass of this one file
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

// FUNCTION: 0x00A6ACF0
float MovementAnimController::StopTriggerGuard()
{
    float r = 0.0f;
    AnimNodeStub* node = animBase->GetNodeById(GetTransitionClipId(0));
    if (node != 0) {
        float sum = node->y * node->y + node->x * node->x + node->z * node->z;
        r = (float)((double)sqrtf(sum) * 0.25);
    }
    return r;
}
