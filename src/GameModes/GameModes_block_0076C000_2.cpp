#include "Input.h"
#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include <GameModeExplore.h>

// Supplement Quaternion.h with the member declared in 0x004D4EF0_Vector3_NotEquals.cpp.

struct __declspec(align(16)) Vector4 {
    Vector3 xyz;
    float w;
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


class GameModeFlyCam : public GameMode {
public:
    static float s_fastSpeedFactor;
    static float s_slowSpeedFactor;
    bool UpdateMouseLook();
    bool UpdateAnalogInput(float dt);
    virtual void Update(float dt);
};

class CDataArrays {
public:
    int data[8];
    void SetObject(int index, void* obj);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad[0x50 - 0x28];
};



class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field4;
};



extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();

class GameModeDead {
public:
    static bool __stdcall HandleMessage_DeathResurrectPartyMessage(void* message);
};

class GameModeCombat : public GameModeExplore {
public:
    void Update(float dt);
};

// From src/GameModes/0x0076DDF0_GameModeFlyCam_Update.cpp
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

// From src/GameModes/0x0076E400_GameModeDead_HandleMessage_DeathResurrectPartyMessage.cpp
// FUNCTION: 0x0076E400
bool __stdcall GameModeDead::HandleMessage_DeathResurrectPartyMessage(void* message)
{
    CCModule* module = g_clientExoApp->GetModule();
    void* attr = module->field4.Get();
    char* creature = (char*)GetControlledCreature();
    if (creature != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->unk24 = attr;
        void* value = ((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 4))->Get();
        ev->SetObject(0, value);
        ev->unk20 = 0x3d;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr, (int)attr, 10, (int)ev);
    }
    return true;
}

// From src/GameModes/0x0076E6C0_GameModeCombat_Update.cpp
// FUNCTION: 0x0076E6C0
void GameModeCombat::Update(float dt)
{
    GameModeExplore::Update(dt);
}
