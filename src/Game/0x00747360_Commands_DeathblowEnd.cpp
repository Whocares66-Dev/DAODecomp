// SyncAlign.h supplies the creature layout but not these two nonvirtual
// member declarations. Add them at the last field without changing its ABI.
#include "CCCreature.h"
#include "CCArea.h"
#include "CDataArrays.h"
#include "CClientExoApp.h"
class CameraControllerBase;

class CameraControllerBase {
public:
    void SetObjectFollowed(unsigned int objectId, bool follow);
};

class GameModeController {
public:
    int pad0[0x60 / 4];
    CameraControllerBase* cameraController;
};

__declspec(align(16)) struct Vec3 {
    float x, y, z;
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    int DeathblowEnd(void* command, void* object);
};

// FUNCTION: 0x00747360
int Commands::DeathblowEnd(void* command, void* object)
{
    if (command != 0 && object != 0) {
        CDataArrays* arr = *(CDataArrays**)((char*)command + 4);
        if (arr != 0) {
            CCCreature* c = (CCCreature*)((CCObject*)object)->GetCreature();
            if (c != 0) {
                if (arr->GetFlag(1)) {
                    g_clientExoApp->gameModeController->cameraController->SetObjectFollowed(c->CGameObject_data.Get(), false);
                }
                g_clientExoApp->ReleaseTimeScale(c->CGameObject_data.Get());
                c->SetControllerInteractionCount(1);
                ((CCObject*)c)->EndManualPlacement();
                c->syncAlign.ReverseIfPositive();
                Vec3 pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                float minRadius = 0.0f;
                int ok = ((CCObject*)c)->GetArea()->GetSafeLocation(&c->position, 5.0f, c->Movement(), 0, (Math::Vector4f*)&pos, false, 0, minRadius);
                if (ok != 0) {
                    ((CCObject*)c)->SetPosition((Math::Vector4f*)&pos, false);
                }
            }
        }
    }
    return EndShared(command, object);
}
