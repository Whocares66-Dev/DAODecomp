// Candidate for 0x007A3370 CSSubActionHandler::ApplyAnimationPlacement.

struct __declspec(align(16)) __m128_stub { float f[4]; };
typedef __m128_stub __m128;

struct __declspec(align(16)) Vec3f {
    float x;
    float y;
    float z;
};

class MovementController {
public:
    void SetDesiredFacing(Vec3f *v);
};

class CCCreature {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual int vf10();
    void SetRootMotionTargetPosition(__m128 *pos);
    void SetRootMotionTargetYaw(float yaw);
    void SetRootMotionEndTime(int value);
};

class CSSubActionHandler {
public:
    static void __cdecl ApplyAnimationPlacement(CCCreature *creature, int ms, void *placement);
};

// FUNCTION: 0x007A3370
void __cdecl CSSubActionHandler::ApplyAnimationPlacement(CCCreature *creature, int ms, void *placement)
{
    char *pl = (char *)placement;
    if (pl[1] != 0) {
        creature->SetRootMotionTargetPosition((__m128 *)(pl + 0x10));
    }
    if (pl[0] != 0) {
        creature->SetRootMotionTargetYaw(*(float *)(pl + 0x20));
        int iVar = creature->vf10();
        if (iVar != 0) {
            Vec3f v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            ((MovementController *)(iVar + 0xa30))->SetDesiredFacing(&v);
        }
    }
    int t = (int)(*(float *)(pl + 0x24) * (float)ms);
    if (t < 0x65) {
        t = 0x65;
    }
    creature->SetRootMotionEndTime(t);
}
