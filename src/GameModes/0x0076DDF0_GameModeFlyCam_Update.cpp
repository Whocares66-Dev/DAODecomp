#include <xmmintrin.h>

struct Vector3 {
    float x, y, z;
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

struct __declspec(align(16)) Vector4 {
    Vector3 xyz;
    float w;
};

struct Quaternion {
    float x, y, z, w;
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

class CameraRig {
public:
    bool IsPositionBlending();
    void SetPosition(const Vector3* pos, float blend, int mode);
    char pad0[0x70];
    Vector4 finalPosition;    // +0x70
    char pad1[0x10];
    Quaternion orientation;   // +0x90
};

class GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    char pad4[0x54];
    CameraRig* cameraRig;     // +0x58
    char pad1[0x8];
    int positionBlendFlag;    // +0x64
    char pad68[0x1c];
};

class GameModeFlyCam : public GameMode {
public:
    static float s_fastSpeedFactor;
    static float s_slowSpeedFactor;
    bool UpdateMouseLook();
    bool UpdateAnalogInput(float dt);
    virtual void Update(float dt);
};

// FUNCTION: 0x0076DDF0
void GameModeFlyCam::Update(float dt)
{
    if (positionBlendFlag != 0) {
        if (!cameraRig->IsPositionBlending()) {
            positionBlendFlag = 0;
        }
    } else {
        int key = 0x22;
        float speed = 1.0f;
        __declspec(align(16)) Vector3 move;
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = 0.0f;
        if (Input::Get()->IsDown(&key)) {
            speed = s_fastSpeedFactor;
        }
        key = 0x23;
        if (Input::Get()->IsDown(&key)) {
            speed = s_slowSpeedFactor;
        }
        key = 0x1e;
        if (Input::Get()->IsDown(&key)) {
            move.x = move.x - dt * 15.0 * speed;
        }
        key = 0x1f;
        if (Input::Get()->IsDown(&key)) {
            move.x = dt * 15.0 * speed + move.x;
        }
        key = 0x20;
        if (Input::Get()->IsDown(&key)) {
            move.y = dt * 15.0 * speed + move.y;
        }
        key = 0x21;
        if (Input::Get()->IsDown(&key)) {
            move.y = move.y - dt * 15.0 * speed;
        }
        Vector4 pos;
        pos.xyz.x = 0.0f;
        pos.xyz.y = 0.0f;
        pos.xyz.z = 0.0f;
        if (Vector3::NotEquals(&move, &pos.xyz)) {
            CameraRig* rig = cameraRig;
            const Quaternion* __restrict orientation = &rig->orientation;
            Vector4 rot;
            const Vector3* rotated = Quaternion::RotateVector(&rot.xyz, orientation, &move);
            *reinterpret_cast<__m128*>(&pos) = _mm_add_ps(
                *reinterpret_cast<const __m128*>(&rig->finalPosition),
                *reinterpret_cast<const __m128*>(rotated));
            cameraRig->SetPosition(&pos.xyz, 0.0f, 0);
        }
        UpdateMouseLook();
        UpdateAnalogInput(dt);
    }
    GameMode::Update(dt);
}
