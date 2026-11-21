// Candidate for 0x00A6AFF0 MovementAnimController::EnterTurnInPlace. Check: python tools/daocheck.py <this file>

#include <math.h>

class Vector3 {
public:
    float x, y, z;
    static float AngleBetween(const Vector3* a, const Vector3* b);
};

class Quaternion {
public:
    float x, y, z, w;
    static float Yaw(Quaternion* q);
};

class AnimClip {
public:
    int GetLengthMs();
    bool GetGobRotation(int ms, Quaternion* out);
};

class AnimBase {
public:
    AnimClip* GetNodeById(int id);
};

class RootMotion {
public:
    void SetYawScale(float scale);
};

__forceinline bool TestFlag(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) ? true : false; }
class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x40 - 0x14];
    unsigned int moveFlags;
    char pad2[0x6c - 0x44];
    bool combat;
    char pad3[0x100 - 0x6d];
    Vector3 dirA;
    char pad4[0x110 - 0x10c];
    Vector3 dirB;

    void PlayTransition(unsigned int clip, float rate);
    void EndTransition();
    void EnterTurnInPlace();
};

// FUNCTION: 0x00A6AFF0
void MovementAnimController::EnterTurnInPlace()
{
    float angle = Vector3::AngleBetween(&dirA, &dirB);
    if (angle > 30.0) {
        unsigned int id;
        unsigned int flags = moveFlags;
        if (TestFlag(flags, 2)) {
            id = 0x3d;
        } else {
            
            if (!(TestFlag(flags, 3))) {
                goto fail;
            }
            id = 0x3b;
        }
        AnimClip* clip = animBase->GetNodeById(id);
        if (clip) {
            int len = clip->GetLengthMs();
            float maxRate = combat ? 3.0f : 1.3f;
            float turnRate = combat ? 240.0f : 120.0f;
            float rate = ((float)len * 0.001f * (turnRate / angle)) > maxRate ? maxRate : ((float)len * 0.001f * (turnRate / angle));
            PlayTransition(id, rate);
            Quaternion q;
            q.x = 0.0f;
            q.y = 0.0f;
            q.z = 0.0f;
            q.w = 1.0f;
            clip->GetGobRotation(len, &q);
            float yaw = Quaternion::Yaw(&q);
            float scale = 0.0f;
            if (yaw > 1e-06f || yaw < -1e-06f) {
                scale = (float)fabs(angle / yaw);
            }
            ((RootMotion*)((char*)animBase + 0x80))->SetYawScale(scale);
            return;
        }
    }
fail:
    EndTransition();
}
