// The original translation unit of the object 0x0076D3C0..0x00771540 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GameModeFlyCam.h"
#include "MapWithDescriptor.h"
#include "GameMode.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "CameraRig.h"
#include "Input.h"
#include "Quaternion.h"
#include "GameModeData.h"
#include "InputModes.h"
#include "EclipseGame.h"
#include "Eclipse/IPlatform.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Vector3.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "NoWinClassMacros.h"

extern const double DAT_00B1D690;

extern const double DAT_00B02CC0;

extern const double DAT_00B1D6A0;

Messages::ClassInfo GameModeFlyCam::s_classInfo = {-1, 0};

namespace SmartData
{
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                  InternalStorage, ObserverNotification>
    ObjectAttribute;

}

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

__forceinline float GetAxis(int key)
{
    return Input::Get()->FloatValue(&key);
}

__forceinline int GetIntAxis(int key)
{
    return Input::Get()->IntValue(&key);
}

__forceinline bool IsKeyDown(int key)
{
    return Input::Get()->IsDown(&key);
}

// The input mode names are the caller's temporaries (no /GS buffer cookie, as
// the original): inline helpers taking them by const reference (AGENTS.md's
// string rules).
static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void ActivateInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Activate(&slot, name);
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

extern const float g_minPitchDegrees;

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

struct __declspec(align(16)) AlignedVector
{
    Vector3 xyz;
    float w;
};

#include "TutorialControl.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "NextPageMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PrevPageMessage.h"
#include "GameModeController.h"
#include "LodManager.h"
#include "GameModeDialog.h"
#include "GameModeExplore.h"
#include "PlayerSteering.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "OnlineFeatures.h"
#include "SaveLoadProxy.h"
#include "CAmbientDialogManager.h"
#include "SmartData/TokenManager.h"
#include "GUI/DragonAgeGUISystem.h"
#undef GameModeData

extern LodManager g_lodManager;

void *GetControlledCreature();

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

class GameModeController;

class CameraRig;

extern CClientExoApp *g_clientExoApp;

static __forceinline void SetCursorText(IGUISystem *gui, const ECBase::ECString &text)
{
    gui->SetCursor(const_cast<ECBase::ECString *>(&text));
}

static __forceinline int GetLastAxisX(const GameMode *mode)
{
    return mode->lastAxis.x;
}

static __forceinline int GetLastAxisY(const GameMode *mode)
{
    return mode->lastAxis.y;
}

// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" DWORD __stdcall GetTickCount();

static __forceinline void SetPlatformCursor(const ECBase::ECString &name)
{
    GetPlatform(EclipseGame::Get())->SetCursorByName(const_cast<ECBase::ECString *>(&name));
}

// The token manager's object is cleared by name: the name is the caller's
// temporary.
static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

#undef CreateDirectory
#include <time.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "Console/Console.h"
#include "InputMapper.h"
#include "SpellRimSlots.h"
#include "GameModeCombat.h"
#include "GameModeDead.h"
#include "GameModeCutscene.h"
#include "GameModeFixed.h"
#include "GameModeGUI.h"
#include "GameModePregame.h"
#include "GameModeLoading.h"
#include "GameModeMovie.h"
#include "GameModePartyPicker.h"
#include "IGUISystem.h"
#include "ClientAIMaster.h"
#include "AIMaster.h"
#include "Math/SineFade.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "ShutDownToStartMenuMessage.h"
#include "GameModeCharGen.h"
#include "GUI/GUIMessage.h"
#include "OpenConsoleMessage.h"
#include "PauseMessage.h"
#include "UnpauseMessage.h"
#include "UserTogglePauseMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "RawInputMessage.h"
#include "SetGameModeMessage.h"
#include "TakeScreenshotMessage.h"
#include "CameraControllerExplore.h"
#include "CCArea.h"
#include "CCPlaceable.h"
#include "CScriptEvent.h"
#include "ECBase/ECDynArray.h"
#include "Eclipse/GroupedInputMappings.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "LocString.h"
#include "SaveGame.h"
#include "CCParty.h"
#include "CCCreatureStats.h"
#include "DateTimeLocalization.h"
#include "Renderer/ShaderParameter.h"

bool IsLogSuppressed();

// The request queue as the engine array it is used as (the header declares the
// std::vector it derives from).
typedef ECBase::ECDynArray<GameModeRequest> RequestArray;

// Out of line in the exe: the queue's sized constructor (the constructor) and
// its release (the destructor).
template __declspec(noinline) std::vector<GameModeRequest>::vector(size_type count);

template __declspec(noinline) std::vector<GameModeRequest>::~vector();

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

extern const unsigned short DAT_00AF02C0;

typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage,
                                                        &GameModeController::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeController::HandleMessage_GameMessage);
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    SmartData::IAttribute *tokens = &manager->tokens;
    manager->ClearObject(tokens->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

#include "Camera.h"
#include <Math/Vector3f.h>
#include "CCCombatData.h"
#include "CCObject.h"
#include "CClientOptions.h"
#include "EC/ChunkManager.h"
#include "GroupHostility.h"
#include "World.h"
#include <Math/Plane.h>
#include <math.h>
#include <xmmintrin.h>

// Stock VC8 insert/push_back with size() expanded inline so marking size() noinline
// below does not poison these COMDATs (insert 137B == 0x006F1160, push_back 105B == 0x006F1340).
template <>
inline __declspec(noinline) std::vector<ActivePartyMember *>::iterator std::vector<ActivePartyMember *>::insert(
    iterator _Where, ActivePartyMember *const &_Val)
{
    size_type _Off = (_Myfirst == 0 ? (size_type)0 : (size_type)(_Mylast - _Myfirst)) == 0 ? 0 : _Where - begin();
    _Insert_n(_Where, (size_type)1, _Val);
    return (begin() + _Off);
}

template <> inline __declspec(noinline) void std::vector<ActivePartyMember *>::push_back(ActivePartyMember *const &_Val)
{
    if ((_Myfirst == 0 ? (size_type)0 : (size_type)(_Mylast - _Myfirst)) < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

// The executable calls this VC8 vector member out of line.
template __declspec(noinline) std::vector<ActivePartyMember *>::size_type std::vector<ActivePartyMember *>::size()
    const;

template <> __declspec(noinline) ECBase::ECDynArray<ActivePartyMember *>::~ECDynArray();

extern CClientOptions *g_ClientOptions;

// Inline here: the ground plane below is destroyed with no call; only the unwind
// funclet reaches the out-of-line copy 0x00451CA0.
inline Math::Plane::~Plane()
{
}

unsigned char IsObjectOnScreen(CCObject *object, const Math::Vector4f *offset, int marginX, int marginY);

#include "DeathResurrectPartyMessage.h"

typedef Messages::Private::MemberFunctionMessageHandler<GameModeDead, DeathResurrectPartyMessage,
                                                        &GameModeDead::HandleMessage>
    DeathResurrectPartyHandler;

template <> inline DeathResurrectPartyHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeDead::HandleMessage_DeathResurrectPartyMessage);
}

Messages::ClassInfo GameModeCombat::s_classInfo = {-1, 0};

// Members and token objects removed by name: the name is the caller's
// temporary.
static __forceinline void RemoveNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name)
{
    attr->RemoveMember(attr->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

template <class O> static __forceinline void RegisterTokenObject(const ECBase::ECString &name, O *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int h = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(h, object);
    ((SmartData::IAttribute *)&tm->tokens)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

#include "Camera/VectorEase.h"

struct __declspec(align(16)) AlignedBuf
{
    int v[4];
};

#include <Math/SineEase.h>

class CArea
{
  public:
    char pad0[0x658];
    void *chunkManager;
};

// From src/GameModes/0x0076D3C0_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(int a, void *b) : GameMode(a, b)
{
    modeNumber = 6;
}

// From src/GameModes/0x0076D400_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D400
GameModeFlyCam::~GameModeFlyCam()
{
}

// FUNCTION: 0x0076D450
Messages::ClassInfo *GameModeFlyCam::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076D4A0
void GameModeFlyCam::Enter()
{
    GameMode::Enter();
    {
        ActivateInputMode(0, L"GameModeFlyCam");
    }
    cameraRig->SetCollisionMode(0, true);
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    camera->SetNearFar(0.01f, g_cameraFarClipDistance);
}

// From src/GameModes/0x0076D560_GameModeFlyCam_Leave.cpp
// FUNCTION: 0x0076D560
void GameModeFlyCam::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeFlyCam");
    }
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    camera->SetNearFar(0.25f, g_cameraFarClipDistance);
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076D620
int GameModeFlyCam::UpdateMouseLook()
{
    float yaw = -(float)GetIntAxis(0x1c) * 0.5;
    float pitch = -(float)GetIntAxis(0x1d) * 0.5;
    if (IsKeyDown(0x26))
    {
        struct __declspec(align(16))
        {
            Quaternion q;
            struct
            {
                int left, top, right, bottom;
            } rect;
        } look;
        EclipseGame::Get()->GetClientRect(&look.rect);
        yaw = Quaternion::Yaw(const_cast<Quaternion *>(&cameraRig->GetOrientation())) + yaw;
        pitch = Quaternion::Pitch(const_cast<Quaternion *>(&cameraRig->GetOrientation())) + pitch;
        float lower = pitch < DAT_00B1D6A0 ? g_minPitchDegrees : pitch;
        pitch = lower > DAT_00B02CC0 ? 90.0f : (pitch < DAT_00B1D6A0 ? g_minPitchDegrees : pitch);
        new (&look.q) Quaternion(Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f));
        cameraRig->SetOrientation(&look.q, 0.0f, false);
        GetPlatform(EclipseGame::Get())->HoldCursor();
        _ReadWriteBarrier();
        return 1;
    }
    else
    {
        int key = 0x24;
        if (!IsKeyDown(key) && !IsKeyDown(0x25))
        {
            GetPlatform(EclipseGame::Get())->ReleaseCursor();
            return 1;
        }
        float speed = 1.0f;
        if (IsKeyDown(0x22))
            speed = s_fastSpeedFactor;
        if (IsKeyDown(0x23))
            speed = s_slowSpeedFactor;
        struct __declspec(align(16))
        {
            __declspec(align(16)) Vector3 dir;
            union __declspec(align(16)) {
                double rate;
                struct
                {
                    float x, y, z, w;
                } pos; // the new camera position, a Math::Vector4f
            } temp;
        } move;
        move.dir.y = 0.0f;
        move.dir.z = 0.0f;
        move.temp.rate = speed * DAT_00B1D690;
        move.dir.x = move.temp.rate * yaw;
        if (pitch > 0.10000000149011612 || pitch < -0.10000000149011612)
        {
            if (IsKeyDown(key))
                move.dir.y = speed * 0.25 * pitch;
            else if (IsKeyDown(0x25))
                move.dir.z = pitch * move.temp.rate;
        }
        CameraRig *__restrict rig = cameraRig;
        const Quaternion *__restrict orientation = &rig->orientation;
        AlignedVector rotated;
        const Vector3 *r = Quaternion::RotateVector(&rotated.xyz, orientation, &move.dir);
        _mm_store_ps(&move.temp.pos.x, _mm_add_ps(_mm_load_ps(&r->x), rig->finalPosition.v));
        cameraRig->SetPosition((Math::Vector4f *)&move.temp.pos, 0.0f, 0);
        GetPlatform(EclipseGame::Get())->HoldCursor();
        return 1;
    }
}

// FUNCTION: 0x0076D950
bool GameModeFlyCam::UpdateAnalogInput(float dt)
{
    static unsigned s_guard;
    static __declspec(align(16)) float s_yawAxis[4];
    static __declspec(align(16)) float s_pitchAxis[4];
    static float s_moveSpeed = 6.0f;
    static float s_turnRate = 1.5f;

    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_yawAxis[0] = 0;
        s_yawAxis[1] = 0;
        s_yawAxis[2] = 1;
    }
    if ((s_guard & 2) == 0)
    {
        s_pitchAxis[0] = 1;
        s_guard = s_guard | 2;
        s_pitchAxis[1] = 0;
        s_pitchAxis[2] = 0;
    }

    struct MotionState
    {
        float yaw, pitch;
        Quaternion orientation;
        Math::Float4 position;
        Math::Float4 direction;
        Quaternion orientationCopy;
        Quaternion axis;
    } motion;
    AxisVector3 rotated;
    *(int *)&motion.yaw = 0x27;
    motion.yaw = Input::Get()->FloatValue((int *)&motion.yaw);
    *(int *)&motion.pitch = 0x28;
    motion.pitch = Input::Get()->FloatValue((int *)&motion.pitch);

    Quaternion *source = &cameraRig->orientation;
    motion.orientationCopy.x = source->x;
    motion.orientationCopy.y = source->y;
    motion.orientationCopy.z = source->z;
    motion.orientationCopy.w = source->w;
    motion.orientation.x = motion.orientationCopy.x;
    motion.orientation.y = motion.orientationCopy.y;
    motion.orientation.z = motion.orientationCopy.z;
    motion.orientation.w = motion.orientationCopy.w;
    if (motion.yaw != 0.0f)
    {
        float angle = -motion.yaw * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_yawAxis, angle);
        motion.orientation = *Quaternion::Multiply((Quaternion *)&motion.position, motion.axis, motion.orientation);
    }
    if (motion.pitch != 0.0f)
    {
        float angle = motion.pitch * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_pitchAxis, angle);
        motion.orientation = *Quaternion::Multiply((Quaternion *)&motion.position, motion.orientation, motion.axis);
    }
    if (motion.yaw != 0.0f || motion.pitch != 0.0f)
    {
        motion.orientationCopy.x = motion.orientation.x;
        motion.orientationCopy.y = motion.orientation.y;
        motion.orientationCopy.z = motion.orientation.z;
        motion.orientationCopy.w = motion.orientation.w;
        cameraRig->SetOrientation(&motion.orientationCopy, 0.0f, 0);
    }

    motion.yaw = GetAxis(0x29);
    float fwd = GetAxis(0x2a);

    motion.direction.x = 0.0f;
    motion.direction.y = 0.0f;
    motion.direction.z = 0.0f;

    __m128 accumulated;
    if (motion.yaw != 0.0f)
    {
        motion.position.x = motion.yaw;
        motion.position.y = 0;
        motion.position.z = 0;
        accumulated = _mm_add_ps(*(__m128 *)&motion.direction, *(__m128 *)&motion.position);
        *(__m128 *)&motion.direction = accumulated;
    }
    else
    {
        accumulated = *(__m128 *)&motion.direction;
    }
    if (fwd != 0.0f)
    {
        motion.position.x = 0;
        motion.position.y = fwd;
        motion.position.z = 0;
        *(__m128 *)&motion.direction = _mm_add_ps(*(__m128 *)&motion.position, accumulated);
    }
    float len = sqrtf(motion.direction.x * motion.direction.x + motion.direction.y * motion.direction.y +
                      motion.direction.z * motion.direction.z);
    if (len > 0.0f)
    {
        AxisVector3 *originalPos = (AxisVector3 *)(&cameraRig->finalPosition);
        motion.position.x = originalPos->x;
        motion.position.y = originalPos->y;
        motion.position.z = originalPos->z;
        if (len > 1.0f)
        {
            *(__m128 *)&motion.direction =
                *(__m128 *)Vector3::Normalized((Vector3 *)&motion.axis, (Vector3 *)&motion.direction);
        }
        accumulated =
            *(__m128 *)Quaternion::RotateVector((Vector3 *)&rotated, &motion.orientation, (Vector3 *)&motion.direction);
        float speed = s_moveSpeed * dt;

        motion.axis.x = speed;
        motion.axis.y = speed;
        motion.axis.z = speed;
        accumulated = _mm_mul_ps(*(__m128 *)&motion.axis, accumulated);
        *(__m128 *)&motion.direction = accumulated;
        *(__m128 *)&motion.position = _mm_add_ps(*(__m128 *)&motion.position, accumulated);
        cameraRig->SetPosition((Math::Vector4f *)&motion.position, 0.0f, 0);
    }
    return true;
}

// From src/GameModes/0x0076DD20_GameModeFlyCam_Clone.cpp
// FUNCTION: 0x0076DD20
SmartData::SmartObject *GameModeFlyCam::Clone()
{
    return new GameModeFlyCam(*this);
}

// FUNCTION: 0x0076DDA0
void GameModeFlyCam::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
    }
}

// FUNCTION: 0x0076DDF0
void GameModeFlyCam::Update(float dt)
{
    if (positionBlendFlag != 0)
    {
        if (!cameraRig->IsPositionBlending())
        {
            positionBlendFlag = 0;
        }
    }
    else
    {
        int key = 0x22;
        float speed = 1.0f;
        __declspec(align(16)) Vector3 move;
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = 0.0f;
        if (Input::Get()->IsDown(&key))
        {
            speed = s_fastSpeedFactor;
        }
        key = 0x23;
        if (Input::Get()->IsDown(&key))
        {
            speed = s_slowSpeedFactor;
        }
        key = 0x1e;
        if (Input::Get()->IsDown(&key))
        {
            move.x = move.x - dt * 15.0 * speed;
        }
        key = 0x1f;
        if (Input::Get()->IsDown(&key))
        {
            move.x = dt * 15.0 * speed + move.x;
        }
        key = 0x20;
        if (Input::Get()->IsDown(&key))
        {
            move.y = dt * 15.0 * speed + move.y;
        }
        key = 0x21;
        if (Input::Get()->IsDown(&key))
        {
            move.y = move.y - dt * 15.0 * speed;
        }
        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
        if (Vector3::NotEquals(&move, reinterpret_cast<const Vector3 *>(&pos)))
        {
            CameraRig *rig = cameraRig;
            const Quaternion *__restrict orientation = &rig->orientation;
            Math::Vector4f rot;
            const Math::Vector4f *rotated = Quaternion::RotateVector(&rot, orientation, &move);
            pos.v = _mm_add_ps(rig->finalPosition.v, rotated->v);
            cameraRig->SetPosition(&pos, 0.0f, 0);
        }
        UpdateMouseLook();
        UpdateAnalogInput(dt);
    }
    GameMode::Update(dt);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeFlyCam::IsBaseMode()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeFlyCam::RegisterMessageHandlers()
{
}

// FUNCTION: 0x0076DFE0
GameModeDead::~GameModeDead()
{
}

// FUNCTION: 0x0076E000
void GameModeDead::Update(float dt)
{
    GameMode::Update(dt);
    GameMode::ProcessGUIRequest();
}

// FUNCTION: 0x0076E050
Messages::ClassInfo *GameModeDead::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076E0A0
GameModeDead::GameModeDead(int a, int b) : GameMode(a, (void *)b)
{
    modeNumber = 2;
    disablesSaving = true;
    enablesSaving = false;
}

// FUNCTION: 0x0076E0F0
void GameModeDead::Enter()
{
    if (EclipseGame::Get() != 0)
    {
        ECBase::ECString text;
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        float z = creature->position.z;
        float y = creature->position.y;
        float x = creature->position.x;
        ECBase::ECString::Format(&text, L"%hs/%.2f/%.2f/%.2f",
                                 g_clientExoApp->GetModule()->CurrentArea()->GetResRef().GetBuffer(), (double)x,
                                 (double)y, (double)z);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43505444, &text, 0);
    }
    GameMode::Enter();
    cameraRig->SetCollisionMode(0, true);
    g_clientExoApp->saveLoadProxy->ChooseHeroAndRefreshSaves();
    g_clientExoApp->guiSystem->ShowDeathScreen();
    ActivateInputMode(0, L"GameModeDead");
}

// FUNCTION: 0x0076E2D0
void GameModeDead::Leave(int arg)
{
    g_clientExoApp->guiSystem->CloseDeathScreen();
    g_clientExoApp->guiSystem->PopAllFullScreens();
    {
        DeactivateInputMode(0, L"GameModeDead");
    }
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076E380
SmartData::SmartObject *GameModeDead::Clone()
{
    return new GameModeDead(*this);
}

// FUNCTION: 0x0076E400
bool GameModeDead::HandleMessage_DeathResurrectPartyMessage(const ::DeathResurrectPartyMessage &)
{
    CCModule *module = g_clientExoApp->GetModule();
    unsigned int moduleId = module->CGameObject_data.Get();
    CCCreature *creature = static_cast<CCCreature *>(GetControlledCreature());
    if (creature != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->creator = moduleId;
        ev->SetObject(0, creature->CGameObject_data.Get());
        ev->type = 0x3d;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, ev);
    }
    return true;
}

// FUNCTION: 0x0076E4C0
void GameModeDead::RegisterHandler_DeathResurrectPartyMessage()
{
    DeathResurrectPartyHandler *h = new DeathResurrectPartyHandler();
    if ((DeathResurrectPartyMessage::GetType::s_guard & 1) == 0)
    {
        DeathResurrectPartyMessage::GetType::s_guard = DeathResurrectPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeathResurrectPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &DeathResurrectPartyMessage::s_classInfo, h);
}

// FUNCTION: 0x0076E550
void GameModeDead::RegisterMessageHandlers()
{
    GameModeDead *self = reinterpret_cast<GameModeDead *>(MessageRegistry::Get());
    self->RegisterHandler_DeathResurrectPartyMessage();
}

// FUNCTION: 0x0076E560
void GameModeDead::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeDead::RegisterMessageHandlers();
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeDead::IsBaseMode()
{
    return 1;
}

// FUNCTION: 0x0076E5B0
void GameModeCombat::Enter()
{
    GameModeExplore::Enter();
    ActivateInputMode("GameModeCombat");
}

// FUNCTION: 0x0076E630
void GameModeCombat::Leave(int arg)
{
    {
        DeactivateInputMode(0, "GameModeCombat");
    }
    GameModeExplore::Leave(arg);
}

// FUNCTION: 0x0076E6C0
void GameModeCombat::Update(float dt)
{
    GameModeExplore::Update(dt);
}

// FUNCTION: 0x0076E6D0
GameModeCombat::~GameModeCombat()
{
    RemoveNamedMember(this, L"InCombatMode");
    ClearToken(L"GameModeCombat");
}

// FUNCTION: 0x0076E7F0
Messages::ClassInfo *GameModeCombat::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076E830
void GameModeCombat::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GameModeExplore::RegisterClass();
    }
}

// FUNCTION: 0x0076E8A0
SmartData::SmartObject *GameModeCombat::Clone()
{
    return new GameModeCombat(*this);
}

// FUNCTION: 0x0076E920
GameModeCombat::GameModeCombat(int a, int b) : GameModeExplore(a, (void *)b)
{
    RegisterTokenObject(L"GameModeCombat", this);
    modeNumber = 1;
    disablesSaving = 1;
    enablesSaving = 0;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeCombat::ShouldShowSelectionRings()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeCombat::RegisterMessageHandlers()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeCombat::UpdateLookAtOffset()
{
}

// FUNCTION: 0x0076EA20
Vector3 *__cdecl Vector3::ProjectOnto(Vector3 *__restrict out, const Vector3 *a, const Vector3 *b)
{
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;
    float len = b->x * b->x + b->y * b->y + b->z * b->z;
    float k = dot / len;
    out->x = b->x * k;
    out->y = b->y * k;
    out->z = b->z * k;
    return out;
}

// FUNCTION: 0x0076EA90
void CameraControllerExplore::SetPitchLockForView()
{
    static const int s_pitchLockByView[2] = {0, 1};
    pitchLock = s_pitchLockByView[tacticalViewFlag];
}

// FUNCTION: 0x0076EAB0
float CameraControllerExplore::GetViewBlend(int towardTactical)
{
    float result = 0.0f;
    float zoom = ((CameraControllerBase *)this)->Zoom();
    if (towardTactical == 0)
    {
        if (zoom >= s_closeViewZoom)
        {
            float a = fabsf(zoomMost - s_closeViewZoom);
            if (a > 0.0f)
            {
                result = 1.0f - fabsf(zoom - zoomMost) / a;
            }
        }
    }
    else
    {
        if (zoom < s_closeViewZoom)
        {
            float a = fabsf(zoomLeast - s_closeViewZoom);
            if (a > 0.0f)
            {
                result = 1.0f - fabsf(zoom - zoomLeast) / a;
            }
        }
    }
    return result;
}

// FUNCTION: 0x0076EBB0
Math::Vector4f *CameraControllerExplore::GetFocusOffset(Math::Vector4f *out)
{
    out->v = _mm_add_ps(panOffset.v, dragPanOffset.v);
    return out;
}

// From src/Camera/0x0076EBE0_ObjectScreenPosition.cpp
// FUNCTION: 0x0076EBE0
unsigned char CameraControllerExplore::ObjectScreenPosition(CCObject *object, const Math::Vector4f *offset)
{
    return IsObjectOnScreen(object, offset, 0, 0);
}

// FUNCTION: 0x0076EC00
void CameraControllerExplore::ClearPan()
{
    panOffset.x = 0.0f;
    panOffset.y = 0.0f;
    panOffset.z = 0.0f;
    dragPanOffset.x = 0.0f;
    dragPanOffset.y = 0.0f;
    dragPanOffset.z = 0.0f;
}

// FUNCTION: 0x0076EC30
Vector3f CameraControllerExplore::GetFocus() const
{
    return Vector3f(focus.x, focus.y, focus.z);
}

// FUNCTION: 0x0076EC50
void CameraControllerExplore::SendCameraTelemetry()
{
    if (EclipseGame::Get() != 0)
    {
        if (usageCloseSeconds > 0)
        {
            float zoom = usageZoomSum / (float)usageCloseSeconds;
            ECBase::ECString text;
            ECBase::ECString::Format(&text, L"%0.4f", (double)zoom);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414D45, 0x47434D44, &text, 0);
        }
        if (usageSeconds > 0)
        {
            float pct = ((float)usageTacticalSeconds / (float)usageSeconds) * 100.0;
            ECBase::ECString text;
            ECBase::ECString::Format(&text, L"%1.1f", (double)pct);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414D45, 0x47435450, &text, 0);
        }
    }
    usageCloseSeconds = 0;
    usageTimer = 0.0f;
    usageTacticalSeconds = 0;
    usageZoomSum = 0.0f;
    usageSeconds = 0;
}

// From src/Camera/0x0076EE00_Camera_VectorEase_Start.cpp
// FUNCTION: 0x0076EE00
void Camera::VectorEase::Start(const __m128 *from, const __m128 *to, float seconds)
{
    this->from = *from;
    this->to.v = *to;
    static_cast<volatile float &>(this->length) = seconds;
    this->elapsed = 0.0f;
    if (seconds > 0.0f)
    {
        this->current = *from;
        static_cast<volatile unsigned char &>(this->active) = 1;
        return;
    }
    this->current = *to;
    static_cast<volatile unsigned char &>(this->active) = 0;
}

// From src/Core/0x0076EE60_Math_SineEaseVector.cpp
// FUNCTION: 0x0076EE60
void *Math::SineEase::EaseVector(void *out, void *from, void *to, float t)
{
    __declspec(align(16)) struct Vec4
    {
        float x, y, z, w;
    };
    float arg = t * 3.1415927410125732 - 1.5707963705062866;
    float s = sinf(arg);
    float f = (float)((s + 1.0) * 0.5);
    __m128 fr = _mm_load_ps((float *)from);
    __m128 d = _mm_sub_ps(_mm_load_ps((float *)to), fr);
    Vec4 dv;
    _mm_store_ps(&dv.x, d);
    Vec4 v;
    v.x = dv.x * f;
    v.y = dv.y * f;
    v.z = dv.z * f;
    __m128 r = _mm_add_ps(_mm_load_ps((float *)from), *(__m128 *)&v.x);
    _mm_store_ps((float *)out, r);
    return out;
}

// FUNCTION: 0x0076EF00
CameraControllerExplore::~CameraControllerExplore()
{
}

// FUNCTION: 0x0076EF10
bool CameraControllerExplore::IsTacticalView()
{
    return tacticalViewFlag != 0;
}

// FUNCTION: 0x0076EF20
ECBase::ECString CameraControllerExplore::GetModeName()
{
    return ECBase::ECString(L"Exploration Mode");
}

// FUNCTION: 0x0076EF50
bool CameraControllerExplore::IsTacticalCamera()
{
    return tacticalViewFlag == 1;
}

bool CameraControllerExplore::vf3C()
{
    return tacticalViewFlag == 1;
}

bool CameraControllerExplore::vf44()
{
    return tacticalViewFlag == 1;
}

// FUNCTION: 0x0076EF60
bool CameraControllerExplore::IsPanDragging()
{
    int atNoPoint;
    if (panDragAnchor.x == s_noPanDragPoint.x && panDragAnchor.y == s_noPanDragPoint.y)
    {
        atNoPoint = 1;
    }
    else
    {
        atNoPoint = 0;
    }
    unsigned char v = (unsigned char)atNoPoint;
    return !v;
}

// FUNCTION: 0x0076EFA0
void CameraControllerExplore::ApplyOrbit()
{
    Math::Vector4f pivot;
    if (!rig->HasOrbit() || !rig->HasLookAt())
    {
        float orbitPitch = closePitch;
        float farOrbitRadius = farRadius;
        CameraRig *sceneRig = rig;
        float closeOrbitRadius = closeRadius;
        Math::Vector4f *focusPosition = &focus;
        sceneRig->StartOrbit(0xffffffff, reinterpret_cast<Math::Vector4f *>(GetPivotOffset(&pivot.x)), closeOrbitRadius,
                             farOrbitRadius, orbitPitch, focusPosition);
        sceneRig = rig;
        sceneRig->StartLookAt(0xffffffff, reinterpret_cast<__m128 *>(GetPivotOffset(&pivot.x)), &focusPosition->v);
    }
    float orbitPitch = closePitch;
    float farOrbitRadius = farRadius;
    CameraRig *sceneRig = rig;
    float closeOrbitRadius = closeRadius;
    Math::Vector4f *focusPosition = &focus;
    sceneRig->SetOrbit(reinterpret_cast<Math::Vector4f *>(GetPivotOffset(&pivot.x)), closeOrbitRadius, farOrbitRadius,
                       orbitPitch, focusPosition);
    sceneRig = rig;
    sceneRig->SetLookAt(reinterpret_cast<const __m128 *>(GetPivotOffset(&pivot.x)), &focusPosition->v);
    rig->pullInReleaseAllowed = focusEase.active == 0;
}

// FUNCTION: 0x0076F0B0
void CameraControllerExplore::UpdateCollisionMode()
{
    float zoom = Zoom();
    CameraRig *r = rig;
    if (zoom == zoomLeast)
    {
        if (roomLevel != 0)
        {
            r->SetCollisionMode(0, false);
            return;
        }
        r->SetCollisionMode(3, false);
        return;
    }
    if (zoom < s_closeViewZoom)
    {
        r->SetCollisionMode(2, false);
        return;
    }
    r->SetCollisionMode(1, false);
}

// FUNCTION: 0x0076F120
void CameraControllerExplore::UpdateFieldOfView()
{
    float zoom = Zoom();
    if (zoom >= s_closeViewZoom)
    {
        rig->SetFOV(s_closeFieldOfView, 0.0f, 0);
        return;
    }
    float blend = GetViewBlend(true);
    rig->SetFOV((1.0f - blend) * s_closeFieldOfView + s_tacticalFieldOfView * blend, 0.0f, 0);
}

// FUNCTION: 0x0076F1B0
void CameraControllerExplore::UpdatePitch(float dt)
{
    static float s_closePitchEaseSeconds = 0.1f;
    static volatile float s_closeViewMinPitchDegrees = 30.0f;
    static volatile float s_closeViewMaxPitchDegrees = 150.0f;
    float zoom = Zoom();
    if (zoom >= s_closeViewZoom)
    {
        CameraRig *r = rig;
        float minK = s_closeViewMinPitchDegrees * 0.017453279346227646;
        r->pitchMax = s_closeViewMaxPitchDegrees * 0.017453279346227646;
        r->pitchMin = minK;
        return;
    }
    if (zoomLeast < zoom && keptPitchDegrees != 65505.0)
    {
        pitchLock = 0;
        float blend = GetViewBlend(1);
        float sum = (1.0f - blend) * keptPitchDegrees + s_tacticalPitchDegrees * blend;
        rig->SetPitch(sum * 0.017453279346227646);
        return;
    }
    float target = s_closeViewPitchDegrees;
    if (tacticalBlocked)
        target = s_tacticalPitchDegrees;
    float delta = fabsf(target - closePitchDegrees);
    float seconds = s_closePitchEaseSeconds > 1e-6f ? s_closePitchEaseSeconds : 1e-6f;
    float speed = delta / seconds;
    if (delta < 1e-6f)
    {
        closePitchDegrees = target;
    }
    else
    {
        float step = speed * dt < delta ? speed * dt : delta;
        if (target < closePitchDegrees)
            step *= -1.0;
        closePitchDegrees += step;
    }
    closePitch = closePitchDegrees * 0.017453279346227646;
    rig->SetPitch(s_tacticalPitchDegrees * 0.017453279346227646);
    keptPitchDegrees = 65505.0f;
}

// From src/Camera/0x0076F380_CameraControllerExplore_IsTacticalViewClear.cpp
// FUNCTION: 0x0076F380
bool CameraControllerExplore::IsTacticalViewClear(bool wide)
{
    if (roomLevel)
        return true;
    Math::Vector4f pos;
    rig->GetOrbitPlace(&pos.x);
    CameraRig *r = rig;
    if (r->IsSphereClear(&pos, wide))
    {
        World *w = g_clientExoApp->world;
        if (!wide)
            return true;
        Math::Vector4f tmp;
        float *pivot = GetPivotOffset(&tmp.x);
        Math::Vector4f to;
        to.v = _mm_add_ps(focus.v, *(__m128 *)pivot);
        if (w->IsRayClear(&pos, &to, 0x20, 0.0f))
            return true;
    }
    return false;
}

// FUNCTION: 0x0076F420
bool CameraControllerExplore::PanClearsLevel(const Math::Vector4f *pos)
{
    bool result = true;
    if (roomLevel == 0)
    {
        Math::Vector4f offset;
        Math::Vector4f *focusOffset = GetFocusOffset(&offset);
        CameraRig *r = rig;
        Math::Vector4f local;
        __m128 offsetValue = focusOffset->v;
        __m128 delta = _mm_sub_ps(pos->v, offsetValue);
        local.v = _mm_add_ps(delta, r->finalPosition.v);
        result = r->IsSphereClear(&local, false);
    }
    return result;
}

// From src/Camera/0x0076F470_CameraControllerExplore_EaseFocusBackToTarget.cpp

__forceinline float Distance(const __m128 *a, const __m128 *b)
{
    Math::Vector4f d;
    *(__m128 *)&d = _mm_sub_ps(_mm_load_ps((const float *)b), _mm_load_ps((const float *)a));
    return (float)sqrt((float)((d.y * d.y + d.x * d.x) + d.z * d.z));
}

// FUNCTION: 0x0076F470
void CameraControllerExplore::EaseFocusBackToTarget(CCObject *target)
{
    const __m128 *to = (const __m128 *)&target->position;
    const __m128 *from = (const __m128 *)&focus;
    float dist = Distance(to, from);
    if (dist <= 60.0)
    {
        double v = (1.0 - dist / 60.0) * s_focusEaseSeconds;
        float seconds = (s_focusEaseMinSeconds < v) ? v : s_focusEaseMinSeconds;
        focusEase.Start(from, to, seconds);
        ClearPan();
        return;
    }
    ClearPan();
}

// FUNCTION: 0x0076F550
void CameraControllerExplore::SetPitchFromZoom()
{
    float z = GetNormalizedZoom();
    float pitch = (1.0f - z) * s_tacticalPitchDegrees + closePitchDegrees * z;
    rig->SetPitch(pitch * 0.017453279346227646);
}

// FUNCTION: 0x0076F5A0
void CameraControllerExplore::UpdateRoofFade(bool immediate)
{
    float length = s_roofFadeSeconds;
    if (immediate)
    {
        length = 0.0f;
    }
    if (!roofFadeOn || immediate)
    {
        if (static_cast<unsigned char>(IsCameraAboveRoofCutoff()))
        {
            g_clientExoApp->gameModeController->SetRoofFade(true, length, immediate);
            roofFadeOn = 1;
            return;
        }
    }
    if (roofFadeOn || immediate)
    {
        if (!static_cast<unsigned char>(IsCameraAboveRoofCutoff()))
        {
            g_clientExoApp->gameModeController->SetRoofFade(false, length, immediate);
            roofFadeOn = 0;
        }
    }
}

// FUNCTION: 0x0076F640
float *CameraControllerExplore::GetPivotOffset(float *out)
{
    float *__restrict position = out;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    Math::Vector4f value;
    if (heightRamp.active)
    {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = heightRamp.current;
        _mm_store_ps(position, value.v);
    }
    else
    {
        float *baseOffset = CameraControllerBase::GetPivotOffset(&value.x);
        _mm_store_ps(position, _mm_load_ps(baseOffset));
    }
    float zoom = Zoom();
    if (zoom < s_closeViewZoom)
    {
        static float s_tacticalPivotHeight = 1.8f;
        float blend = GetViewBlend(true);
        position[2] = (1.0f - blend) * position[2] + s_tacticalPivotHeight * blend;
    }
    return out;
}

// FUNCTION: 0x0076F6E0
bool CameraControllerExplore::IsCameraAboveRoofCutoff()
{
    __declspec(align(16)) Math::Vector4f diff;
    diff.v = _mm_sub_ps(rig->finalPosition.v, focus.v);
    return diff.z > roofCutoffHeight;
}

// From src/Camera/0x0076F720_Camera_GetCurrentAreaChunkManager.cpp
// FUNCTION: 0x0076F720
void *Camera::GetCurrentAreaChunkManager()
{
    void *result = 0;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        CArea *area = (CArea *)(module->CurrentArea());
        if (area != 0)
        {
            result = area->chunkManager;
        }
    }
    return result;
}

// FUNCTION: 0x0076F750
void CameraControllerExplore::UpdateUsageStats(float dt)
{
    usageTimer = usageTimer + dt;
    if (usageTimer >= 1.0f)
    {
        usageTimer = 0.0f;
        CClientExoApp *app = g_clientExoApp;
        if (app != 0)
        {
            if (app->GetGameMode() == 0 || app->GetGameMode() == 1)
            {
                unsigned int s = usageSeconds;
                if (s < 0xffffffffu)
                {
                    usageSeconds = s + 1;
                    if (zoomSetting < 0.0f)
                    {
                        usageTacticalSeconds = usageTacticalSeconds + 1;
                        return;
                    }
                    usageCloseSeconds = usageCloseSeconds + 1;
                    usageZoomSum = usageZoomSum + zoomSetting;
                }
            }
        }
    }
}

// From src/Camera/0x0076F7F0_Camera_VectorEase_Update.cpp
// FUNCTION: 0x0076F7F0
void Camera::VectorEase::Update(float dt)
{
    if (this->length > 0.0f && this->elapsed < this->length)
    {
        float t = this->elapsed + dt;
        this->elapsed = t;
        if (this->length < this->elapsed)
        {
            this->elapsed = this->length;
        }
        float f = this->elapsed / this->length;
        this->fraction = f;
        if (this->fraction >= 1.0f)
        {
            this->fraction = 1.0f;
            this->active = 0;
        }
        AlignedBuf buf;
        void *r = this->curve.EaseVector(&buf, this, &this->to, this->fraction);
        *(__m128 *)&this->current = *(__m128 *)r;
    }
}

float CameraControllerExplore::s_focusEaseSeconds = 0.6f;

float CameraControllerExplore::s_focusEaseMinSeconds = 0.3f;

// FUNCTION: 0x0076F890
CameraControllerExplore::CameraControllerExplore(CameraRig *sceneCamera)
    : CameraControllerBase(sceneCamera), focus(0, 0, 0), targetLastPosition(0, 0, 0), viewer(0), dragPanOffset(0, 0, 0),
      panOffset(0, 0, 0), flatForward(0, 0, 0), flatRight(0, 0, 0)
{
    tacticalViewFlag = 0;
    zoomSetting = 1.0f;
    closePitchDegrees = s_closeViewPitchDegrees;
    roofFadeOn = 0;
    keptPitchDegrees = 65505.0f;
    roomLevel = 0;
    tacticalBlocked = 0;
    roofCutoffHeight = 0.0f;
    panDragAnchor.x = s_noPanDragPoint.x;
    panDragAnchor.y = s_noPanDragPoint.y;
    partyHeight = 0.0f;
    pullSpeed = 0.0f;
    usageTimer = 0.0f;
    usageCloseSeconds = 0;
    usageZoomSum = 0.0f;
    usageTacticalSeconds = 0;
    usageSeconds = 0;
}

// FUNCTION: 0x0076FAA0
void CameraControllerExplore::OnZoomChanged(float zoom)
{
    if (tacticalViewFlag == 1)
    {
        if (blocked != 0)
        {
            float value = s_closeViewZoom > zoomSetting ? s_closeViewZoom : zoomSetting;
            tacticalBlocked = 1;
            zoomSetting = value;
        }
    }
    else
    {
        if (zoom < 0.0f && !IsTacticalViewClear(false))
        {
            float value = zoomSetting > s_closeViewZoom ? zoomSetting : s_closeViewZoom;
            zoomSetting = value;
        }
        if (zoom > 0.0f)
            tacticalBlocked = 0;
    }
    CameraControllerBase::OnZoomChanged(zoom);
}

// FUNCTION: 0x0076FB60
void CameraControllerExplore::StepFocusEase(float dt, CCObject *target)
{
    focusEase.to.v = target->position.v;
    focusEase.Update(dt);
    heightRamp.to = targetHeight;
    heightRamp.Advance(dt);
}

// FUNCTION: 0x0076FBC0
void CameraControllerExplore::ReleaseBlockedTactical()
{
    if (tacticalBlocked != 0)
    {
        if (IsTacticalViewClear(true))
        {
            float z = zoomLeast;
            tacticalBlocked = 0;
            zoomSetting = z;
        }
    }
}

// FUNCTION: 0x0076FBF0
void CameraControllerExplore::UpdateViewSwitch(float dt)
{
    float fVar1;
    float fVar2 = Zoom();
    if (!(fVar2 < s_closeViewZoom) || !(zoomSetting < s_closeViewZoom) || tacticalViewFlag == 1)
    {
        if (!(!(fVar2 < s_closeViewZoom) || !(zoomSetting > zoomLeast) || tacticalViewFlag == 0))
        {
            if (s_closeViewZoom < zoomSetting)
            {
                fVar1 = zoomSetting;
            }
            else
            {
                fVar1 = s_closeViewZoom;
            }
            zoomSetting = fVar1;
        }
    }
    else
    {
        if (keptPitchDegrees == 65505.0)
        {
            keptPitchDegrees = rig->measuredPitch * 57.29582595825195;
        }
        zoomSetting = zoomLeast;
    }
    if (s_closeViewZoom <= fVar2)
    {
        tacticalViewFlag = 0;
    }
    else
    {
        tacticalViewFlag = 1;
    }
    SetPitchLockForView();
    UpdatePitch(dt);
    UpdateFieldOfView();
}

// FUNCTION: 0x0076FCE0
void CameraControllerExplore::SnapToTarget()
{
    CCCreature *creature = FindCreature(targetId);
    if (creature != 0)
    {
        focus.v = creature->position.v;
    }
    ClearPan();
    EC::ChunkManager *chunkManager = static_cast<EC::ChunkManager *>(Camera::GetCurrentAreaChunkManager());
    if (chunkManager != 0)
    {
        viewer.position.v = focus.v;
        chunkManager->SetViewer(&viewer);
    }
}

// FUNCTION: 0x0076FD30
float CameraControllerExplore::GetRoofCutoffHeight()
{
    static const float s_roofCutoffHeights[3] = {3.0f, 4.0f, 5.5f};
    float result = 5.5f;
    if (roomLevel != 0)
    {
        const EC::ChunkManager *mgr = static_cast<EC::ChunkManager *>(Camera::GetCurrentAreaChunkManager());
        if (mgr != 0)
        {
            unsigned int idx = mgr->i78;
            if (idx <= 2)
            {
                result = s_roofCutoffHeights[idx];
            }
        }
    }
    return result;
}

static __forceinline void ScaleVector(Math::Vector4f &result, const Math::Vector4f &v, float scale)
{
    result.x = v.x * scale;
    result.y = v.y * scale;
    result.z = v.z * scale;
}

// FUNCTION: 0x0076FD70
void CameraControllerExplore::SyncZoomToScene()
{
    CameraControllerBase::SyncZoomToScene();
    roomLevel = CCArea::IsCurrentAreaRoomLevel();
    roofCutoffHeight = GetRoofCutoffHeight();
    void *target = FindCreature(targetId);
    if (target != 0)
    {
        targetLastPosition.v = static_cast<CCObject *>(target)->position.v;
    }
    // 0x0076F720 does not read ecx; this caller passes this there
    typedef void *(__thiscall * ChunkManagerGetter)(CameraControllerExplore *);
    EC::ChunkManager *cm =
        (EC::ChunkManager *)reinterpret_cast<ChunkManagerGetter>(&Camera::GetCurrentAreaChunkManager)(this);
    if (cm != 0)
    {
        viewer.active = true;
        cm->SetViewer(&viewer);
    }
}

// FUNCTION: 0x0076FDD0
void CameraControllerExplore::PullToParty(float dt, bool inView, PartyMembers *party)
{
    static float s_pullRate = 30.0f;
    float offsetSquared = (panOffset.x * panOffset.x + panOffset.y * panOffset.y) + panOffset.z * panOffset.z;
    if (offsetSquared < 1e-6f)
    {
        pullSpeed = 0.0f;
        return;
    }

    if (party->InlineSize() == 0)
        return;

    float bestDistanceSquared = 65505.0f;
    unsigned int nearest = 0;
    for (unsigned int i = 0; i < party->size(); ++i)
    {
        CCObject *member = (*party)[i]->creature;
        Math::Vector4f delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&member->position.x), _mm_load_ps(&focus.x)));
        float z = 0.0f;
        double zSquared = (double)z * z;
        float distanceSquared = (float)((delta.x * delta.x + delta.y * delta.y) + zSquared);
        if (distanceSquared < bestDistanceSquared)
        {
            bestDistanceSquared = distanceSquared;
            nearest = i;
        }
    }

    CCObject *member = (*party)[nearest]->creature;
    const Math::Vector4f *target = &member->position;
    float zero = 0.0f;
    if (inView)
    {
        float reducedSpeed = pullSpeed - s_pullRate * s_pullRate * dt;
        pullSpeed = reducedSpeed;
        pullSpeed = reducedSpeed > zero ? reducedSpeed : zero;
    }
    else
    {
        pullSpeed = s_pullRate * dt + pullSpeed;
    }

    if (pullSpeed > zero)
    {
        Math::Vector4f delta;
        _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&target->x), _mm_load_ps(&focus.x)));
        Math::Vector4f direction;
        Vector3::Normalized(&direction, &delta);
        ScaleVector(delta, direction, pullSpeed);
        ScaleVector(direction, delta, dt);
        panOffset.v = _mm_add_ps(panOffset.v, direction.v);
    }
}

static __forceinline float GreaterHeight(float a, float b)
{
    return a > b ? a : b;
}

// FUNCTION: 0x00770030
void CameraControllerExplore::EaseTacticalHeight(float dt, PartyMembers *party)
{
    static float s_tacticalHeightKeepFraction = 0.75f;
    static float s_tacticalHeightEaseSeconds = 0.33f;
    unsigned count = party->InlineSize();
    if (count != 0)
    {
        float sum = (*party)[0]->creature->position.z;
        float maxh = sum;
        for (unsigned i = 1; i < count; ++i)
        {
            ActivePartyMember *member = (*party)[i];
            sum += member->creature->position.z;
            CCCreature *creature = member->creature;
            if (creature->position.z > maxh)
                maxh = creature->position.z;
        }
        sum = sum / (float)count;
        float ct = (float)cos((double)(float)(s_tacticalPitchDegrees * 0.017453279346227646));
        float x = ct * g_farDistance;
        float f4 = x - s_tacticalHeightKeepFraction * x > 0.0f ? x - s_tacticalHeightKeepFraction * x : 0.0f;
        float m = GreaterHeight(sum, maxh - f4);
        float diff = fabsf(m - partyHeight);
        float secs = GreaterHeight(s_tacticalHeightEaseSeconds, 1e-6f);
        float rate = diff / secs;
        if (diff < 1e-6f)
        {
            partyHeight = m;
            return;
        }
        float step = rate * dt < diff ? rate * dt : diff;
        if (m < partyHeight)
        {
            step = (float)(step * -1.0);
        }
        partyHeight = static_cast<volatile float &>(partyHeight) + step;
    }
}

static __forceinline int *InputAxisPair(int *out, int key)
{
    return Input::Get()->AxisPair(out, &key);
}

static __forceinline bool InputIsDown(int key)
{
    return Input::Get()->IsDown(&key);
}

// The visible x87 body lets VC8 preserve the original XMM load scheduling in
// PartyInView / UpdateFocus. Kept out of line, as in the executable (0x00451A30).
inline __declspec(noinline) Vector3 *Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = ((Vector3 *)&Vector3f::UnitX());
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

// FUNCTION: 0x00770230
bool CameraControllerExplore::PartyInView(CCObject *obj, PartyMembers *party, Math::Vector4f *offset)
{
    static float s_inViewMargin = 0.5f;
    CameraControllerExplore *self = this;
    CCObject *first = obj;
    PartyMembers *list = party;
    Math::Vector4f dir;
    Math::Vector4f diff;
    Math::Vector4f p;
    Math::Vector4f t;
    diff.x = 0.0f;
    diff.y = 0.0f;
    (volatile float &)diff.z = 0.0f;

    if (offset != 0)
    {
        __m128 s = _mm_add_ps(*(__m128 *)&obj->position, *(__m128 *)offset);
        _mm_store_ps(&diff.x, _mm_sub_ps(_mm_load_ps(&self->focus.x), s));
        diff.z = 0.0f;
    }
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    float z = 0.0f;
    float lengthSquared = diff.x * diff.x + diff.y * diff.y + z * z;
    float len = sqrtf(lengthSquared);
    if (len > 0.000001f)
    {
        *(__m128 *)&dir = *(__m128 *)Vector3::Normalized((Vector3 *)&p, (Vector3 *)&diff);
    }
    float m = obj->PersonalSpace() + s_inViewMargin;
    t.x = dir.x * m;
    const double scale = m;
    t.y = dir.y * scale;
    t.z = dir.z * scale;
    *(__m128 *)&p = _mm_add_ps(*(__m128 *)&t, *(__m128 *)&diff);
    if (self->ObjectScreenPosition(obj, (const Math::Vector4f *)&p))
    {
        return true;
    }
    for (unsigned int i = 0; i < list->size(); ++i)
    {
        ActivePartyMember **e = &(*list)[i];
        CCObject *o = (*e)->creature;
        if (o != first)
        {
            float m2 = o->PersonalSpace() + s_inViewMargin;
            t.x = dir.x * m2;
            const double scale = m2;
            t.y = dir.y * scale;
            t.z = dir.z * scale;
            *(__m128 *)&p = _mm_add_ps(*(__m128 *)&t, *(__m128 *)&diff);
            if (self->ObjectScreenPosition(o, (const Math::Vector4f *)&p))
            {
                return true;
            }
        }
    }
    return false;
}

static __forceinline void ClearXYZ(Math::Vector4f &value)
{
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
}

static __forceinline void ScaleXYZ(Math::Vector4f &to, const Math::Vector4f &from, float s)
{
    to.x = from.x * s;
    to.y = from.y * s;
    to.z = from.z * s;
}

static __forceinline void AddToVector4f(Math::Vector4f *dst, const __m128 &delta)
{
    dst->v = _mm_add_ps(delta, dst->v);
}

// The candidate offset is a temporary bound to this reference. A named local
// passed by address cannot share the mouse-hit slot (it follows the plane's EH
// region); the temporary can, which gives the original frame.
static __forceinline bool PanOffsetFits(CameraControllerExplore *controller, CCObject *target,
                                        CameraControllerExplore::PartyMembers *party, const Math::Vector4f &offset)
{
    return controller->PartyInView(target, party, const_cast<Math::Vector4f *>(&offset)) &&
           controller->PanClearsLevel(&offset);
}

template <class T> static __forceinline const Math::Vector3 *AsPlanePoint(const T *p)
{
    return reinterpret_cast<const Math::Vector3 *>(p);
}

static __forceinline Math::Vector3 *AsPlanePointMut(Math::Vector4f *p)
{
    return reinterpret_cast<Math::Vector3 *>(p);
}

// FUNCTION: 0x007703F0
void CameraControllerExplore::PlayerPan(float dt, PanInput *input, CCObject *target, PartyMembers *party)
{
    static float s_arrowPanSpeed = 20.0f;
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    if (camera == 0)
        return;

    Math::Vector4f drag;
    Math::Vector4f pan;
    drag.x = dragPanOffset.x;
    drag.y = dragPanOffset.y;
    drag.z = dragPanOffset.z;
    pan.x = panOffset.x;
    pan.y = panOffset.y;
    pan.z = panOffset.z;

    if (input->x != 0 || input->y != 0)
    {
        if (input->directional)
        {
            double speed = s_arrowPanSpeed * dt;
            Math::Vector4f right;
            ScaleXYZ(right, flatRight, (float)(speed * input->x));
            Math::Vector4f forward;
            ScaleXYZ(forward, flatForward, (float)(speed * input->y));
            pan.v = _mm_add_ps(_mm_add_ps(right.v, forward.v), pan.v);
        }
        else
        {
            int mouse[2];
            InputAxisPair(mouse, 0x2b);
            Math::Vector4f mouseNear;
            Math::Vector4f mouseFar;
            Math::Vector4f anchorNear;
            Math::Vector4f anchorFar;
            ClearXYZ(mouseNear);
            ClearXYZ(mouseFar);
            camera->UnprojectScreenPoint(mouse[0], mouse[1], &mouseNear, &mouseFar);
            int coordinate = panDragAnchor.x;
            if (coordinate == s_noPanDragPoint.x && (coordinate = panDragAnchor.y) == s_noPanDragPoint.y)
            {
                panDragAnchor.x = mouse[0] - input->x;
                panDragAnchor.y = mouse[1] - input->y;
            }
            ClearXYZ(anchorNear);
            ClearXYZ(anchorFar);
            camera->UnprojectScreenPoint(panDragAnchor.x, panDragAnchor.y, &anchorNear, &anchorFar);
            Math::Vector4f mouseHit(0.0f, 0.0f, 0.0f);
            Math::Vector4f anchorHit(0.0f, 0.0f, 0.0f);
            Math::Plane ground(AsPlanePoint(&focus), AsPlanePoint(&Vector3f::UnitZ()));
            ground.IntersectSegment(AsPlanePoint(&mouseNear), AsPlanePoint(&mouseFar), AsPlanePointMut(&mouseHit),
                                    false);
            ground.IntersectSegment(AsPlanePoint(&anchorNear), AsPlanePoint(&anchorFar), AsPlanePointMut(&anchorHit),
                                    false);
            drag.v = _mm_sub_ps(anchorHit.v, mouseHit.v);
        }
    }

    Math::Vector4f delta;
    delta.v = _mm_sub_ps(targetLastPosition.v, target->position.v);
    delta.z = 0.0f;
    pan.v = _mm_add_ps(delta.v, pan.v);
    if (PanOffsetFits(this, target, party, Math::Vector4f(_mm_add_ps(drag.v, pan.v))))
    {
        dragPanOffset.v = drag.v;
        panOffset.v = pan.v;
    }
    else
    {
        int mouse[2];
        InputAxisPair(mouse, 0x2b);
        panDragAnchor.x = mouse[0];
        panDragAnchor.y = mouse[1];
        AddToVector4f(&panOffset, dragPanOffset.v);
        ClearXYZ(dragPanOffset);
    }
}

static __forceinline void Stop(Camera::VectorEase &ease)
{
    ease.active = 0;
    ease.fraction = 0.0f;
    ease.elapsed = 0.0f;
    ease.length = 0.0f;
}

static __forceinline void Stop(FloatRamp &ramp)
{
    ramp.t = 0.0f;
    ramp.active = 0;
    ramp.elapsed = 0.0f;
    ramp.duration = 0.0f;
}

// FUNCTION: 0x007707D0
void CameraControllerExplore::BeginFocusEase(CCObject *param1, CCObject *from)
{
    if (tacticalViewFlag != 0)
        return;
    CCObject *target = param1;
    param1 = (CCObject *)target->CGameObject_data.Get();
    // Reuse the dead argument slots for distance/duration and destination height.
    union {
        bool followed;
        float start;
    } temp;
    temp.followed = followedObjects.Contains(&param1);
    Math::Vector4f *endPosition;
    Math::Vector4f *startPosition;
    if (focusEase.active)
    {
        endPosition = &target->position;
        startPosition = reinterpret_cast<Math::Vector4f *>(&focusEase.current);
        *(float *)&param1 = Math::Vector4f::Distance(*startPosition, *endPosition);
        if (*(float *)&param1 > s_focusEaseMaxDistance)
        {
            Stop(focusEase);
            Stop(heightRamp);
            return;
        }

        double t = (1.0 - *(float *)&param1 / s_focusEaseMaxDistance) * s_focusEaseSeconds;
        *(float *)&param1 = s_focusEaseMinSeconds < t ? t : s_focusEaseMinSeconds;
        focusEase.Start(&startPosition->v, &endPosition->v, *(float *)&param1);
        *(float *)&from = target->GetHeight(temp.followed);
        heightRamp.Begin(&heightRamp.current, (float *)&from, *(float *)&param1);
        return;
    }
    endPosition = &target->position;
    startPosition = &from->position;
    *(float *)&param1 = Math::Vector4f::Distance(*startPosition, *endPosition);
    if (*(float *)&param1 <= s_focusEaseMaxDistance)
    {
        double t = (1.0 - *(float *)&param1 / s_focusEaseMaxDistance) * s_focusEaseSeconds;
        *(float *)&param1 = s_focusEaseMinSeconds < t ? t : s_focusEaseMinSeconds;
        focusEase.Start(&startPosition->v, &endPosition->v, *(float *)&param1);
        *(float *)&from = target->GetHeight(temp.followed);
        temp.start = targetHeight;
        heightRamp.Begin(&temp.start, (float *)&from, *(float *)&param1);
    }
}

// FUNCTION: 0x007709B0
void CameraControllerExplore::OnTargetChanged(void *target, void *p2)
{
    if (target != 0)
    {
        if (tacticalViewFlag == 1)
        {
            panOffset.v = _mm_sub_ps(focus.v, static_cast<CCObject *>(target)->position.v);
            panOffset.z = 0.0f;
        }
        else if (p2 != 0)
        {
            BeginFocusEase(static_cast<CCObject *>(target), static_cast<CCObject *>(p2));
        }
        targetLastPosition.v = static_cast<CCObject *>(target)->position.v;
    }
}

static __forceinline unsigned char IsActive(const Camera::VectorEase &ease)
{
    return ease.active;
}

// FUNCTION: 0x00770A10
bool CameraControllerExplore::IsHostileTargetInCentre(CCObject *leader, PartyMembers *party)
{
    static float s_hostileInCentreMarginFraction = 0.33f;
    bool result = false;
    GroupHostility *gh = g_clientExoApp->groupHostility;
    if (gh != 0)
    {
        ECBase::ECDynArray<unsigned int> ids(0);
        for (unsigned int i = 0; i < party->size(); ++i)
        {
            CCCreature *creature = (*party)[i]->creature;
            unsigned id = creature->combatData->attackTargetId;
            if (ids.IndexOf(id) == -1)
            {
                ids.push_back(id);
            }
        }
        RECT rect;
        EclipseGame::Get()->GetClientRect(&rect);
        float frac = s_hostileInCentreMarginFraction;
        int marginX = (int)(rect.right * frac);
        int marginY = (int)(rect.bottom * frac);
        for (unsigned int k = 0; k < ids.InlineSize(); ++k)
        {
            CCCreature *creature = g_clientExoApp->GetCreatureById(ids[k]);
            if (creature != 0 && (unsigned char)creature->IsActive() && gh->IsCreatureHostile(leader, creature) != 0 &&
                IsObjectOnScreen(creature, 0, marginX, marginY))
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

static __forceinline void AddVec4(Math::Vector4f &dst, const Math::Vector4f &rhs)
{
    dst.v = _mm_add_ps(dst.v, rhs.v);
}

// FUNCTION: 0x00770BB0
void CameraControllerExplore::KeepInView(CCObject *leader, PartyMembers *partyList)
{
    static float s_keepInViewMarginFraction = 0.25f;
    if (panDragAnchor.x != s_noPanDragPoint.x || panDragAnchor.y != s_noPanDragPoint.y)
    {
        panOffset.v = _mm_add_ps(dragPanOffset.v, panOffset.v);
        ((volatile Math::Vector4f *)&dragPanOffset)->x = 0.0f;
        ((volatile Math::Vector4f *)&dragPanOffset)->y = 0.0f;
        ((volatile Math::Vector4f *)&dragPanOffset)->z = 0.0f;
        panDragAnchor.x = s_noPanDragPoint.x;
        panDragAnchor.y = s_noPanDragPoint.y;
    }
    struct Local
    {
        Math::Vector4f delta;
        Vector3 p;
    } local;
    local.delta.v = _mm_sub_ps(targetLastPosition.v, leader->position.v);
    local.delta.z = 0.0f;
    if (IsHostileTargetInCentre(leader, partyList))
    {
        RECT rect;
        EclipseGame::Get()->GetClientRect(&rect);
        int marginX = 0;
        Vector3::ProjectOnto(&local.p, (const Vector3 *)&local.delta, (const Vector3 *)&flatRight);
        float len = sqrtf((local.p.x * local.p.x + local.p.y * local.p.y) + local.p.z * local.p.z);
        if (len > 0.0f)
        {
            marginX = (int)((float)rect.right * s_keepInViewMarginFraction);
        }
        int marginY = 0;
        Vector3::ProjectOnto(&local.p, (const Vector3 *)&local.delta, (const Vector3 *)&flatForward);
        len = sqrtf((local.p.x * local.p.x + local.p.y * local.p.y) + local.p.z * local.p.z);
        if (len > 0.0f)
        {
            marginY = (int)((float)rect.bottom * s_keepInViewMarginFraction);
        }
        PartyMembers &party = *partyList;
        unsigned int i = 0;
        if (party.size() > i)
        {
            do
            {
                if (party[i]->selected)
                {
                    if (!IsObjectOnScreen(party[i]->creature, 0, marginX, marginY))
                    {
                        goto offscreen;
                    }
                }
                i = i + 1;
            } while (i < party.size());
        }
        goto add;
    }
offscreen:
    if (!ObjectScreenPosition(leader, 0))
    {
    add:
        AddVec4(panOffset, local.delta);
    }
    local.delta.v = _mm_sub_ps(focus.v, leader->position.v);
    local.delta.z = 0.0f;
    if ((float)(local.delta.x * local.delta.x + local.delta.y * local.delta.y + local.delta.z * local.delta.z) <
        (float)(panOffset.x * panOffset.x + panOffset.y * panOffset.y + panOffset.z * panOffset.z))
    {
        panOffset.v = local.delta.v;
    }
}

// From
// src/Camera/0x00770E80_CameraControllerExplore_CollectActivePartyMembers.cpp
// FUNCTION: 0x00770E80
ActivePartyList::ActivePartyList() : ECBase::ECDynArray<ActivePartyMember *>(0)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        ECBase::ECDynArray<unsigned int> *selectedIds = &party->selectedIds;
        ECBase::ECDynArray<unsigned int> *activeIds = &party->activePartyIds;
        for (unsigned int i = 0; i < activeIds->size(); ++i)
        {
            CCCreature *creature = g_clientExoApp->GetCreatureById((*activeIds)[i]);
            if (creature != 0)
            {
                ActivePartyMember *entry = new ActivePartyMember();
                entry->creature = creature;
                unsigned int id = creature->CGameObject_data.Get();
                entry->selected = selectedIds->VectorContains(id);
                push_back(entry);
            }
        }
    }
}

template __declspec(noinline) std::vector<ActivePartyMember *>::~vector();

// Owning pointer-array destructor for ActivePartyList (0x00770E80..0x00770FA0).
// FUNCTION: 0x00770FA0
template <> __declspec(noinline) ECBase::ECDynArray<ActivePartyMember *>::~ECDynArray()
{
    DeleteAll(false);
}

// From src/Camera/0x00770FF0_CameraControllerExplore_ResetBehind.cpp
// FUNCTION: 0x00770FF0
void CameraControllerExplore::ResetBehind()
{
    CameraControllerBase::ResetBehind();
    SetPitchFromZoom();
    ClearPan();
    rig->SetCollisionMode(0, true);
    UpdateRoofFade(true);
    if (tacticalViewFlag == 1)
    {
        ActivePartyList party;
        EaseTacticalHeight(65505.0f, &party);
    }
}

// FUNCTION: 0x00771060
void CameraControllerExplore::TacticalStep(float dt, CCObject *target, PartyMembers *party)
{
    Math::Vector4f local;
    float local30;
    unsigned x;
    int y;
    char directional;
    EaseTacticalHeight(dt, party);
    if (!focusEase.active)
    {
        if (zoomSetting > zoomLeast)
        {
            const Math::Vector4f *offset = GetFocusOffset(&local);
            float sq = offset->y * offset->y + offset->x * offset->x + offset->z * offset->z;
            if (sq > 0.0f)
            {
                EaseFocusBackToTarget(target);
            }
        }
        else
        {
            bool inView = PartyInView(target, party, 0);
            PullToParty(dt, inView, party);
            if (inView)
            {
                rig->orientation.GetYAxis(reinterpret_cast<Vector3 *>(&local));
                *(__m128 *)&flatForward = *(__m128 *)&local;
                flatForward.z = 0.0f;
                Vector3 *n = Vector3::Normalized((Vector3 *)&local, (Vector3 *)&flatForward);
                *(__m128 *)&flatForward = *(__m128 *)n;
                Vector3 *uz = (Vector3 *)&Vector3f::UnitZ();
                Vector3 *c = Vector3::Cross((Vector3 *)&local, (Vector3 *)&flatForward, (Vector3 *)uz);
                *(__m128 *)&flatRight = *(__m128 *)c;
                local30 = 65505.0f;
                x = 0;
                y = 0;
                directional = 0;
                // Keep the input and key temporaries in distinct stack slots under VC8.
                typedef void (CameraControllerBase::*ReadCameraInput)(float *, float *, float *, float, unsigned *,
                                                                      int *, char *);
                const ReadCameraInput readCameraInput = &CameraControllerBase::ReadInput;
                (this->*readCameraInput)(&local30, &local30, &local30, dt, &x, &y, &directional);
                bool d1 = InputIsDown(0xe);
                bool d2 = InputIsDown(0x10);
                if (!d1 && (d2 || directional))
                {
                    PanInput *v = (PanInput *)&local;
                    v->x = x;
                    v->y = y;
                    v->directional = directional;
                    PlayerPan(dt, v, target, party);
                    return;
                }
                KeepInView(target, party);
            }
        }
    }
}

static __forceinline unsigned int GetTargetId(const CameraControllerBase &controller)
{
    return controller.targetId;
}

static __forceinline void GetCameraYAxis(CameraRig &camera, AxisVector3 &axis)
{
    camera.orientation.GetYAxis(reinterpret_cast<Vector3 *>(&axis));
}

// FUNCTION: 0x00771250
void CameraControllerExplore::UpdateFocus(float dt)
{
    CCObject *target = FindCreature(GetTargetId(*this));
    if (!target)
        return;

    Math::Vector4f base;
    Math::Vector4f offset;
    ActivePartyList party;
    TacticalStep(dt, target, &party);
    StepFocusEase(dt, target);

    if (IsActive(focusEase))
    {
        base.v = focusEase.current;
    }
    else
    {
        Math::Vector4f *focusOffset = GetFocusOffset(&offset);
        base.v = _mm_add_ps(target->position.v, focusOffset->v);
        float zoom = Zoom();
        if (zoom < s_closeViewZoom)
        {
            float weight = GetViewBlend(1);
            base.z = (1.0f - weight) * base.z + weight * partyHeight;
        }
    }

    AxisVector3 cameraAxis;
    GetCameraYAxis(*rig, cameraAxis);
    {
        AlignedVector crossInput;
        const Vector3f &unitZ = Vector3f::UnitZ();
        const AxisVector3 &axis = cameraAxis;
        Vector3 cross(unitZ.y * axis.z - unitZ.z * axis.y, axis.x * unitZ.z - unitZ.x * axis.z,
                      unitZ.x * axis.y - unitZ.y * axis.x);
        crossInput.xyz.x = cross.x;
        crossInput.xyz.y = cross.y;
        crossInput.xyz.z = cross.z;
        Vector3::Normalized(reinterpret_cast<Vector3 *>(&offset), &crossInput.xyz);
    }
    Vector3f flat;
    flat.x = offset.x;
    flat.y = offset.y;
    flat.z = 0.0f;
    Vector3f sideways = flat * s_sidewaysFocusFactor;
    Math::Vector4f extra;
    float blend = GetViewBlend(0);
    const float scaledX = sideways.x * blend;
    const float scaledY = sideways.y * blend;
    const float scaledZ = sideways.z * blend;
    extra.x = scaledX;
    extra.y = scaledY;
    extra.z = scaledZ;
    _mm_store_ps(&focus.x, _mm_add_ps(extra.v, base.v));
    viewer.position.v = focus.v;
    targetLastPosition.v = target->position.v;
}

// FUNCTION: 0x007714B0
void CameraControllerExplore::Update(float dt)
{
    zoomStep = g_ClientOptions->mouseZoomSensitivity.Get() * s_wheelStepScale;
    closeRadius = g_closeDistance;
    farRadius = g_farDistance;
    UpdateViewSwitch(dt);
    CameraControllerBase::Update(dt);
    UpdateFocus(dt);
    ApplyOrbit();
    UpdateRoofFade(false);
    UpdateCollisionMode();
    ReleaseBlockedTactical();
    UpdateUsageStats(dt);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void CameraControllerBase::vf28(int, int)
{
}

bool CameraControllerBase::vf40()
{
    return true;
}

float CameraControllerExplore::s_closeViewZoom = 0.5f;

float CameraControllerExplore::s_closeFieldOfView = 60.0f;

float CameraControllerExplore::s_tacticalFieldOfView = 42.5f;

float CameraControllerExplore::s_wheelStepScale = 0.05f;

float CameraControllerExplore::g_farDistance = 20.0f;

float CameraControllerExplore::g_closeDistance = 3.0f;

float CameraControllerExplore::s_tacticalPitchDegrees = 45.0f;

float CameraControllerExplore::s_closeViewPitchDegrees = 85.0f;

float CameraControllerExplore::s_roofFadeSeconds = 0.2f;

float CameraControllerExplore::s_focusEaseMaxDistance = 15.0f;

float CameraControllerExplore::s_sidewaysFocusFactor;

void CameraControllerExplore::vf18()
{
    CameraControllerBase::vf18();
}

CameraControllerExplore::Point2i CameraControllerExplore::s_noPanDragPoint(-2147483647 - 1, -2147483647 - 1);

// FUNCTION: 0x00AD2AF0 `dynamic initializer for 'DAT_00c376f4''
// FUNCTION: 0x00AD7D80 `dynamic atexit destructor for 'DAT_00c376f4''
MapWithDescriptor DAT_00c376f4((LocString()));
// FUNCTION: 0x00AD2B20 `dynamic initializer for 'DAT_00c3772c''
// FUNCTION: 0x00AD7D90 `dynamic atexit destructor for 'DAT_00c3772c''
MapWithDescriptor DAT_00c3772c((LocString()));
// FUNCTION: 0x00AD2B50 `dynamic initializer for 'DAT_00c37764''
// FUNCTION: 0x00AD7DA0 `dynamic atexit destructor for 'DAT_00c37764''
MapWithDescriptor DAT_00c37764((LocString()));
// FUNCTION: 0x00AD2B80 `dynamic initializer for 'DAT_00c3779c''
// FUNCTION: 0x00AD7DB0 `dynamic atexit destructor for 'DAT_00c3779c''
MapWithDescriptor DAT_00c3779c((LocString()));
// FUNCTION: 0x00AD2C70 `dynamic initializer for 'DAT_00c378c0''
// FUNCTION: 0x00AD7E00 `dynamic atexit destructor for 'DAT_00c378c0''
MapWithDescriptor DAT_00c378c0((LocString()));
// FUNCTION: 0x00AD2CA0 `dynamic initializer for 'DAT_00c378f8''
// FUNCTION: 0x00AD7E10 `dynamic atexit destructor for 'DAT_00c378f8''
MapWithDescriptor DAT_00c378f8((LocString()));
// FUNCTION: 0x00AD2CD0 `dynamic initializer for 'DAT_00c37930''
// FUNCTION: 0x00AD7E20 `dynamic atexit destructor for 'DAT_00c37930''
MapWithDescriptor DAT_00c37930((LocString()));
// FUNCTION: 0x00AD2D00 `dynamic initializer for 'DAT_00c37968''
// FUNCTION: 0x00AD7E30 `dynamic atexit destructor for 'DAT_00c37968''
MapWithDescriptor DAT_00c37968((LocString()));
// FUNCTION: 0x00AD2D30 `dynamic initializer for 'DAT_00c379a4''
// FUNCTION: 0x00AD7E40 `dynamic atexit destructor for 'DAT_00c379a4''
MapWithDescriptor DAT_00c379a4((LocString()));
// FUNCTION: 0x00AD2D60 `dynamic initializer for 'DAT_00c379dc''
// FUNCTION: 0x00AD7E50 `dynamic atexit destructor for 'DAT_00c379dc''
MapWithDescriptor DAT_00c379dc((LocString()));
// FUNCTION: 0x00AD2D90 `dynamic initializer for 'DAT_00c37a14''
// FUNCTION: 0x00AD7E60 `dynamic atexit destructor for 'DAT_00c37a14''
MapWithDescriptor DAT_00c37a14((LocString()));
// FUNCTION: 0x00AD2DC0 `dynamic initializer for 'DAT_00c37a4c''
// FUNCTION: 0x00AD7E70 `dynamic atexit destructor for 'DAT_00c37a4c''
MapWithDescriptor DAT_00c37a4c((LocString()));
