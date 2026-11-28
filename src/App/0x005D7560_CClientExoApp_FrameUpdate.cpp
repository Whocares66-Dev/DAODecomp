#include "Animation/AnimationManager.h"
#define vector WorldTimerVector
#include "EC/WorldTimer.h"
#undef vector
#include "Graphics/ISceneInstance.h" // verified class header (tools/adopt.py)
#undef Quaternion
#include "Graphics/ICamera.h" // verified class header (tools/adopt.py)
#include "Quaternion.h"       // verified class header (tools/adopt.py)
#include "Physics/PhysicsManager.h"

struct __declspec(align(16)) Vec3
{
    float x, y, z;
};
namespace SmartData
{
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute
{
  public:
    int unk0, unk4, unk8;
    T value;
    T Get();
};
class TokenStringObserver
{
  public:
    void UpdateAll(float);
};
class TokenManager : public TokenStringObserver
{
  public:
    static TokenManager *Get();
};
} // namespace SmartData
class EclipseGame
{
  public:
    int pad0[0xb4 / 4];
    EC::ITimer *frameTimer;
    static EclipseGame *Get();
    __forceinline float FrameDeltaSeconds()
    {
        return frameTimer->GetDeltaSeconds();
    }
};
namespace Math
{
class SineFade
{
  public:
    float unk0, unk4, unk8, current, unk10, unk14, unk18, unk1C;
    void Advance(float);
};
} // namespace Math
class GameModeController
{
  public:
    void Update(float);
};
class CameraRig
{
  public:
    int pad0[9];
    float unk24;
    int pad28[(0x70 - 0x28) / 4];
    Vec3 finalPosition;
    int pad80[4];
    Quaternion orientation;
    float fieldOfViewDegrees;
    float *GetShakeOffset();
    bool HasOrbit();
};
#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal *g_graphics;
template <int Slot, class Object, class Argument> __forceinline void CallVirtual(Object *object, Argument argument)
{
    typedef void(__thiscall * Method)(Object *, Argument);
    (*reinterpret_cast<Method **>(object))[Slot](object, argument);
}
class CClientExoApp
{
  public:
    int pad0[0xd4 / 4];
    EC::WorldTimer *worldTimer;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        pausedFlag;
    int padE8[(0x114 - 0xe8) / 4];
    GameModeController *gameModeController;
    int pad118[(0x2bc - 0x118) / 4];
    Math::SineFade timeScale;
    CameraRig *GetCamera();
    Vec3 GetCameraPosition();
    int GetGameMode();
    void UpdateSound(float);
    void UpdateSoundListener();
    bool FrameUpdate();
};
// FUNCTION: 0x005D7560
bool CClientExoApp::FrameUpdate()
{
    if (!pausedFlag.Get())
        worldTimer->Advance();
    float dt = EclipseGame::Get()->FrameDeltaSeconds();
    UpdateSoundListener();
    if (gameModeController)
        gameModeController->Update(dt);
    CameraRig *cam = GetCamera();
    __declspec(align(16)) Vec3 pos;
    pos.x = cam->finalPosition.x;
    pos.y = cam->finalPosition.y;
    pos.z = cam->finalPosition.z;
    __declspec(align(16)) Quaternion orient;
    orient.x = cam->orientation.x;
    orient.y = cam->orientation.y;
    orient.z = cam->orientation.z;
    orient.w = cam->orientation.w;
    float *shake = cam->GetShakeOffset();
    __declspec(align(16)) Quaternion rotation;
    {
        Quaternion shaken;
        Quaternion::Multiply(&rotation,
                             *Quaternion::Multiply(&shaken, orient,
                                                   Quaternion::FromYawPitchRoll((float)(shake[0] * 50.0),
                                                                                (float)(shake[1] * 50.0), 0.0f)),
                             Quaternion::FromYawPitchRoll(0.0f, 90.0f, 0.0f));
    }
    // The x86 caller consumes the implicit result pointer returned in eax.
    typedef Quaternion (Quaternion::*ConjugateValue)();
    rotation = (rotation.*reinterpret_cast<ConjugateValue>(&Quaternion::Conjugate))();
    Graphics::ICamera *renderer = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    if (renderer)
    {
        renderer->SetPositionOrientation(&pos.x, &rotation.x);
        renderer->SetFieldOfView((float)(cam->fieldOfViewDegrees * 0.017453279346227646));
        typedef void(__thiscall * SetShakeOffset)(Graphics::ICamera *, float *);
        SetShakeOffset *cameraMethods = *reinterpret_cast<SetShakeOffset **>(renderer);
        float *offset = cam->GetShakeOffset();
        cameraMethods[4](renderer, offset);
        if (GetGameMode() == 5 || GetGameMode() == 4)
            CallVirtual<9>(renderer, 0.0f);
        else if (cam->HasOrbit())
            CallVirtual<9>(renderer, 1.0f - cam->unk24);
    }
    UpdateSound(dt);
    float scaleDt = dt;
    if (worldTimer->GetDeltaSeconds() == 0.0f)
        scaleDt = 0.0f;
    timeScale.Advance(scaleDt);
    float scale = timeScale.current;
    if (scale >= 0.0f)
        worldTimer->timeScale = scale;
    Animation::AnimationManager::Get()->SetTimeScale(static_cast<double>(scale));
    __declspec(align(16)) Vec3 origin = GetCameraPosition();
    CallVirtual<18>(Physics::PhysicsManager::Get(), &origin);
    SmartData::TokenManager::Get()->UpdateAll(dt);
    return false;
}
