#include <windows.h>
// InputModes.h describes the string storage but omits the literal constructor.
// Supplement its declaration locally, without introducing another string type.
#define cap cap; wstring(const wchar_t*)
#include "InputModes.h"
#undef cap
#include "Quaternion.h"
#define Vector3 SceneVector3
#define Vec4 SceneVec4
#define Quaternion SceneQuaternion
#define Vector4f SceneVector4f
#include <utility>
namespace SceneStd { using ::std::pair; }
#define std SceneStd
#include "Graphics/ISceneInstance.h"
#undef std
#undef Vector4f
#undef Quaternion
#undef Vec4
#undef Vector3

struct Vec3f { float x, y, z; float pad; Vec3f() : x(0.0f),y(0.0f),z(0.0f) {} };
struct Vec3 { float x,y,z; __forceinline Vec3& operator=(const Vec3& v) { x=v.x; y=v.y; z=v.z; return *this; } };

class CutscenePlayer {
public:
    void GetCameraView(void* outPosition, void* outOrientation, float* outFov);
    bool Start();
};
class MovementController { public: void HardStop(); };
class CameraRig {
public:
    char pad0[0x70];
    Vec3 finalPosition;
    char pad1[0x90 - 0x7c];
    Quaternion orientation;
    float fieldOfViewDegrees;
    void SetCutscenePlayer(CutscenePlayer* player);
    void SetCollisionMode(int mode, bool clearPullIn);
};
class CCParty { public: void RemoveMembersAreaEntries(); };
class GameModeController { public: void ShowRoofsForScene(bool restore); };
namespace Graphics { class IGraphicsInternal; }
class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    CCParty* GetParty();
    void SetWorldClocksStopped(bool paused);
};
namespace SmartData { class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned crc, void* obj);
}; }
namespace GameModes { void ClearType2EffectVisualsInArea(); }
unsigned int Crc32Wide(void* data, int length);
class CCreature { public: char pad0[0xa30]; MovementController movementController; };
CCreature* GetControlledCreature();

class GameMode {
public:
    virtual void Enter();
    char pad0[0x58 - 4];
    CameraRig* cameraRig;
    char pad1[0x84 - 0x5c];
};

class GameModeCutscene : public GameMode {
public:
    Vec3 savedCameraPosition;
    Quaternion savedCameraOrientation;
    float savedCameraFov;
    int subtitleText[10];
    bool finished;
    bool skipTelemetrySent;
    char pad2[2];
    CutscenePlayer* player;
    CutscenePlayer* pendingPlayer;
    void Enter();
};

extern Graphics::IGraphicsInternal* g_graphics;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00692980
void GameModeCutscene::Enter()
{
    typedef void (__thiscall *FnV)(void*);
    typedef void (__thiscall *FnVArg)(void*, void*);

    ((FnV)(*(void***)g_graphics)[0xfc / 4])(g_graphics);

    int zero = 0;
    finished = false;
    skipTelemetrySent = false;
    player = pendingPlayer;
    pendingPlayer = (CutscenePlayer*)zero;

    GameMode::Enter();

    g_clientExoApp->gameModeController->ShowRoofsForScene(false);

    {
        std::wstring s(L"");
        ((FnVArg)(*(void***)&subtitleText)[0x54 / 4])(&subtitleText, &s);
    }

    CCreature* creature = GetControlledCreature();
    if (creature != 0) {
        creature->movementController.HardStop();
    }

    savedCameraPosition = cameraRig->finalPosition;
    savedCameraOrientation = cameraRig->orientation;
    float fov = cameraRig->fieldOfViewDegrees;
    savedCameraFov = fov;
    CutscenePlayer* p = player;

    if (p != 0) {
        float camFov;
        __declspec(align(16)) Vec3f pos;
        Quaternion orient(0.0f, 0.0f, 0.0f, 1.0f);
        p->GetCameraView(&pos, &orient, &camFov);
        cameraRig->SetCutscenePlayer(player);
        cameraRig->SetCollisionMode(0, true);
        g_clientExoApp->SetWorldClocksStopped(true);
        Animation::AnimationManager* am = Animation::AnimationManager::Get();
        ((void (__thiscall*)(void*, bool))(*(void***)am)[0x14 / 4])(am, false);
        Graphics::IGraphicsInternal* graphics = g_graphics;
        void* scene = ((void* (__thiscall*)(void*))(*(void***)graphics)[0x24 / 4])(graphics);
        if (scene != 0) {
            void* phys = ((Graphics::ISceneInstance*)scene)->GetPhysicsScene(0);
            if (phys != 0) {
                static_cast<Physics::PhysicsScene*>(phys)->vf64();
            }
        }
        ((void (__thiscall*)(void*, int))(*(void***)graphics)[0x6c / 4])(graphics, 0);
        player->Start();
    }

    {
        std::wstring token(L"Cutscene");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        const wchar_t* data = *(const wchar_t**)&token.pad0[1];
        if (token.cap < 8) data = (const wchar_t*)&token.pad0[1];
        unsigned crc = Crc32Wide((void*)data, token.len);
        tm->SetObject(crc, this);
        void** inner = (void**)((char*)tm + 4);
        ((void (__thiscall*)(void*, void*, unsigned))(*(void***)inner)[0x14 / 4])(inner, &token, crc);
    }

    ((FnV)(*(void***)*(void**)((char*)g_clientExoApp + 0x158))[0x88 / 4])(*(void**)((char*)g_clientExoApp + 0x158));

    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->RemoveMembersAreaEntries();
    }
    GameModes::ClearType2EffectVisualsInArea();

    {
        std::wstring name(L"GameModeCutscene");
        int slot = 0;
        static_cast<InputModes*>(InputModes::Get())->Activate(&slot, &name);
    }
}
