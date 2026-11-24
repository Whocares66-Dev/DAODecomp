// best attempt, score 242 (0 = match), vm:gpt-6.1-sol: 16 checks; best score 242, 803 vs 801 bytes. First diff +0x84 branch displacement. Inline GetAxis/IsKeyDown wrappers reproduce initial input code exactly; explicit else scopes plus union rate/position produce original 0x48 frame; CameraRig::GetOrientation inline getter fixes Yaw/Pitch registers and hidden-return register. Remaining: rect and quaternion stack slots swapped (20/30), max pitch comparison needs mutable static double 90 (tested earlier and reproduced clamp), platform virtual calls use eax then mov ecx instead of direct ecx (+2 bytes); add/use inline EclipseGame::GetPlatform getter (declaration just added, not checked). RotateVector out register and SIMD operand/load scheduling differ. _ReadWriteBarrier after first vf34 prevents incorrect tail merging. Platform at EclipseGame+C8 is Eclipse::PlatformWin32 (proven GetClientRect callee), not InputManager. Explicit double rate local cost 16 extra frame bytes; union with position fixed this. No tools malfunctioned.
#include "Quaternion.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

class Input {
public:
    static Input* Get();
    int IntValue(int* key);
    bool IsDown(int* key);
};
class CameraRig {
public:
    int pad0[0x70/4];
    Math::Vector4f finalPosition;
    int pad80[4];
    Quaternion orientation;
    __forceinline Quaternion* GetOrientation() { return &orientation; }
    void SetPosition(const Math::Vector4f* p, float seconds, int easeKind);
    void SetOrientation(Quaternion* q, float seconds, bool easeKind);
};
namespace Eclipse {
class PlatformWin32 {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38();
};
}
class EclipseGame {
public:
    static int Get();
    void* GetClientRect(void* out);
    int pad0[0xc8/4];
    Eclipse::PlatformWin32* inputManager;
    __forceinline Eclipse::PlatformWin32* GetPlatform() { return inputManager; }
};
extern float g_minPitchDegrees;
class GameMode {
public:
    int pad0[0x58/4];
    CameraRig* cameraRig;
    int pad5c[(0x84-0x5c)/4];
};
class GameModeFlyCam : public GameMode {
public:
    int UpdateMouseLook();
    static float s_fastSpeedFactor, s_slowSpeedFactor;
};
__forceinline int GetAxis(int key) { return Input::Get()->IntValue(&key); }
__forceinline bool IsKeyDown(int key) { return Input::Get()->IsDown(&key); }
struct __declspec(align(16)) AlignedVector { Vector3 xyz; float w; };


// FUNCTION: 0x0076D620
int GameModeFlyCam::UpdateMouseLook()
{
    static double s_minPitchDegrees = -90.0;
    static double maxPitchDegrees = 90.0;
    static double s_lookRateScale = -0.25;
    float yaw = -(float)GetAxis(0x1c) * 0.5;
    float pitch = -(float)GetAxis(0x1d) * 0.5;
    if (IsKeyDown(0x26)) {
        struct __declspec(align(16)) {
            Quaternion q;
            struct { int left, top, right, bottom; } rect;
        } look;
        ((EclipseGame*)EclipseGame::Get())->GetClientRect(&look.rect);
        yaw = Quaternion::Yaw(cameraRig->GetOrientation()) + yaw;
        pitch = Quaternion::Pitch(cameraRig->GetOrientation()) + pitch;
        float lower = pitch < s_minPitchDegrees ? g_minPitchDegrees : pitch;
        pitch = lower > maxPitchDegrees ? 90.0f : (pitch < s_minPitchDegrees ? g_minPitchDegrees : pitch);
        Quaternion::FromYawPitchRoll(&look.q, yaw, pitch, 0.0f);
        cameraRig->SetOrientation(&look.q, 0.0f, false);
        ((EclipseGame*)EclipseGame::Get())->GetPlatform()->vf34();
        _ReadWriteBarrier();
        return 1;
    } else {
        int key = 0x24;
        if (!IsKeyDown(key) && !IsKeyDown(0x25)) {
            ((EclipseGame*)EclipseGame::Get())->GetPlatform()->vf38();
            return 1;
        }
        float speed = 1.0f;
        if (IsKeyDown(0x22)) speed = s_fastSpeedFactor;
        if (IsKeyDown(0x23)) speed = s_slowSpeedFactor;
        struct __declspec(align(16)) {
            __declspec(align(16)) Vector3 dir;
            union __declspec(align(16)) {
                double rate;
                struct { float x, y, z, w; } pos;  // the new camera position, a Math::Vector4f
            } temp;
        } move;
        move.dir.y = 0.0f;
        move.dir.z = 0.0f;
        move.temp.rate = speed * s_lookRateScale;
        move.dir.x = move.temp.rate * yaw;
        if (pitch > 0.10000000149011612 || pitch < -0.10000000149011612) {
            if (IsKeyDown(key)) move.dir.y = speed * 0.25 * pitch;
            else if (IsKeyDown(0x25)) move.dir.z = pitch * move.temp.rate;
        }
        CameraRig* __restrict rig = cameraRig;
        const Quaternion* __restrict orientation = &rig->orientation;
        AlignedVector rotated;
        const Vector3* r = Quaternion::RotateVector(&rotated.xyz, orientation, &move.dir);
        _mm_store_ps(&move.temp.pos.x, _mm_add_ps(_mm_load_ps(&r->x), *reinterpret_cast<const __m128*>(&rig->finalPosition)));
        cameraRig->SetPosition((Math::Vector4f*)&move.temp.pos, 0.0f, 0);
        ((EclipseGame*)EclipseGame::Get())->GetPlatform()->vf34();
        return 1;
    }
}
