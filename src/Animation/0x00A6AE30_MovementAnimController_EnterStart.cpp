#include <math.h>

struct Vector3 {
    float x, y, z;
    static float AngleBetween(const Vector3* a, const Vector3* b);
};

struct AnimNode {
    char pad[0x20];
    float x, y, z;
};

class AnimBase {
public:
    AnimNode* GetNodeById(unsigned int id);
};

class RootMotion {
public:
    void SetYawScale(float scale);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x40 - 0x14];
    unsigned int moveFlags;
    char pad2[0x6F - 0x44];
    bool strafing;
    char pad3[0xF0 - 0x70];
    Vector3 dirA;
    char pad4[0x110 - 0xF0 - sizeof(Vector3)];
    Vector3 dirB;
    char pad5[0x130 - 0x110 - sizeof(Vector3)];
    float remainingDistance;
    char pad6[4];
    float targetSpeed;

    static char s_startStopEnabled;

    bool IsRunSpeed(float speed) const;
    void PlayTransition(unsigned int clip, float speed);
    void EndTransition();
    void EnterStart();
};

__forceinline unsigned int SelectDirectionalStart(MovementAnimController* self, float& yaw, const float& s_straightStartMaxDegrees, const float& s_halfTurnStartMinDegrees) {
    float angle = Vector3::AngleBetween(&self->dirA, &self->dirB);
    bool odd = (self->moveFlags >> 2) & 1;
    bool running = self->IsRunSpeed(self->targetSpeed);
    if (s_straightStartMaxDegrees > angle) return running ? 0x54 : 0x55;
    if (s_halfTurnStartMinDegrees > angle) {
        yaw = angle / 90.0;
        if (odd) return (running ? 0x5c : 0x5e);
        return (running ? 0x5b : 0x5d);
    }
    yaw = angle / 180.0;
    if (odd) return (running ? 0x58 : 0x5a);
    return (running ? 0x57 : 0x59);
}

// FUNCTION: 0x00A6AE30
void MovementAnimController::EnterStart() {
    static float s_straightStartMaxDegrees = 45.0f;
    static float s_halfTurnStartMinDegrees = 157.5f;
    float local_c = 1.0f;
    float local_8 = 1.0f;
    unsigned int clip;
    if (s_startStopEnabled && !strafing) {
        if ((unsigned char)(((volatile unsigned&)moveFlags >> 1) & 1)) {
            clip = 0x56;
        } else {
            if (!(moveFlags & 1)) goto end;
            clip = SelectDirectionalStart(this, local_c, s_straightStartMaxDegrees, s_halfTurnStartMinDegrees);
        }
        AnimNode* node = animBase->GetNodeById(clip);
        if (node) {
            float length = sqrtf((node->y*node->y + node->x*node->x) + node->z*node->z);
            if (remainingDistance > 0.0f && remainingDistance < length)
                local_8 = remainingDistance / length;
        }
        PlayTransition(clip, 1.0f);
        ((RootMotion*)((char*)animBase + 0x80))->SetYawScale(local_c);
        *(float*)((char*)animBase + 0xb4) = local_8;
        return;
    }
end:
    EndTransition();
}
