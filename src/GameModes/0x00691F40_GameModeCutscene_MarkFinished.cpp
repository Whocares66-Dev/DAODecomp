// Candidate for 0x00691F40 GameModeCutscene::MarkFinished.

struct Vec3 {
    float x, y, z;
};

struct Quat {
    float x, y, z, w;
};

__declspec(align(16)) struct AlignedVec3 {
    float x, y, z;
};

class CameraRig {
public:
    char pad0[0x70];
    Vec3 finalPosition;
    char pad1[0x90 - 0x7c];
    Quat orientation;
    float fieldOfViewDegrees;
    void SetPosition(const Vec3* p, float seconds, int easeKind);
    void SetOrientation(const Quat* q, float seconds, int easeKind);
    void SetFOV(float fov, float seconds, int easeKind);
};

class GameModeCutscene {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    char pad1[0xcc - 0x5c];
    bool finished;
    void MarkFinished();
};

// FUNCTION: 0x00691F40
void GameModeCutscene::MarkFinished()
{
    CameraRig* rig = cameraRig;
    AlignedVec3 pos;
    pos.x = rig->finalPosition.x;
    pos.y = rig->finalPosition.y;
    pos.z = rig->finalPosition.z;
    Quat q;
    q.x = rig->orientation.x;
    q.y = rig->orientation.y;
    q.z = rig->orientation.z;
    q.w = rig->orientation.w;
    float fov = rig->fieldOfViewDegrees;
    rig->SetPosition((const Vec3*)&pos, 0.0f, 0);
    cameraRig->SetOrientation(&q, 0.0f, 0);
    cameraRig->SetFOV(fov, 0.0f, 0);
    finished = true;
}
