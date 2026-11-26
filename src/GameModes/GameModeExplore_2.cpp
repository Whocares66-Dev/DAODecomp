#include <GameModeExplore.h>
#include "Input.h"
#include "GameModeController.h"
#include "CameraRig.h"
#include "GameModeExplore.h"
#include <math.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "CClientExoApp.h"
#include "GameMode.h"

class FloatyLayer {
public:
    static FloatyLayer* Get();
    int pad0[5];
    char pad14;
    unsigned char unk15;
};

// the exe passes the key by address (const int& key at the call site)
static __forceinline bool InputIsDown(Input* input, int key) { return input->IsDown(&key); }

// Angle operations absent from the shared Vector3 declaration.
namespace VectorAngle {
struct Vector3 {
    static float __cdecl Elevation(const ::Vector3* v);
    static float __cdecl ToAngle(const ::Vector3& v);
};
}

namespace Angle {
float Wrap(float angle, float lo, float hi);
}





class CCCreature {
public:
    char pad0[0x130];
    float f130;
    float f134;
    float f138;
    void SetLookAtOffset(float yaw, float pitch);
};

class CameraControllerExplore {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual bool IsCameraAboveRoofCutoff();
};






CCCreature* GetControlledCreature();

class CCParty {
public:
    void Select(unsigned int id, unsigned char add);
};





struct SelectMessage {
    int pad0;
    unsigned char add;
};

// From src/GameModes/0x0070AAE0_GameModeExplore_HandleMessage_HideAllFloatiesMessage.cpp
// FUNCTION: 0x0070AAE0
bool GameModeExplore::HandleMessage_HideAllFloatiesMessage(const ::HideAllFloatiesMessage& messageRef)
{
    void* message = (void*)&messageRef;
    FloatyLayer* layer = FloatyLayer::Get();
    layer->unk15 = 1;
    return true;
}

// From src/GameModes/0x0070B7D0_GameModeExplore_UpdateLookAtOffset.cpp
// FUNCTION: 0x0070B7D0
void GameModeExplore::UpdateLookAtOffset()
{
    CCCreature* creature = GetControlledCreature();
    if (creature != 0) {
        float a,b; a = 0.0f;
        b = 0.0f;
        Input* input = Input::Get();
        if (!InputIsDown(input, 0x19) && this->cameraRig != 0) {
            __declspec(align(16)) Vector3 v;
            v.x = creature->f130;
            v.y = creature->f134;
            v.z = creature->f138;
            float pitch = Quaternion::Pitch(&this->cameraRig->orientation);
            a = Angle::Wrap(pitch - VectorAngle::Vector3::Elevation(&v), -180.0f, 180.0f);
            CameraRig* rig = this->cameraRig;
            float yaw = Quaternion::Yaw(&rig->orientation);
            b = Angle::Wrap(yaw - VectorAngle::Vector3::ToAngle(v), -180.0f, 180.0f);
            float absB = fabsf(b);
            if (120.0 < absB) {
                a = 0.0f;
                b = 0.0f;
            }
        }
        CameraControllerExplore* cc = g_clientExoApp->gameModeController->cameraController;
        if (cc->IsCameraAboveRoofCutoff()) {
            a = 0.0f;
        }
        creature->SetLookAtOffset(b, a);
    }
}

// From src/GameModes/0x0070C0B0_GameModeExplore_HandleMessage_SelectPartyMemberUnderCursorMessage.cpp
// FUNCTION: 0x0070C0B0
bool GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage(const ::SelectPartyMemberUnderCursorMessage& messageRef)
{
    void* message = (void*)&messageRef;
    SelectMessage* msg = (SelectMessage*)message;
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, msg->add);
    return true;
}

// From src/GameModes/0x0070C5A0_GameModeExplore_GameModeExplore_constGameModeExplore.cpp
// FUNCTION: 0x0070C5A0 GameModeExplore::GameModeExplore
GameModeExplore* EmitCopy(const GameModeExplore& other)
{
    return new GameModeExplore(other);
}
