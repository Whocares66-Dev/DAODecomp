class CCArea;
class CCCreature;
class CDataArrays;
class CameraControllerBase;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    void SetPosition(void* position, bool force);
};

class SyncAlign {
public:
    void ReverseIfPositive();
};

namespace SmartData {
class Attribute {
public:
    int value;
    unsigned int Get();
};
}

class CCCreature {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual CCArea* GetArea();
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void Play(int a, float b, float c, int d);
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C();
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void vf140(); virtual void vf144(); virtual void vf148(); virtual void vf14C();
    virtual void vf150(); virtual void vf154(); virtual void vf158(); virtual void vf15C();
    virtual void vf160(); virtual void vf164(); virtual void vf168(); virtual void vf16C();
    virtual void vf170(); virtual void vf174();
    virtual void EndManualPlacement();
    void* Movement();
    int HasRangedWeapon();
    void ClearRootMotionFlags();
    void SetControllerInteractionCount(unsigned char count);
    SmartData::Attribute field4;
    int pad8[(0x120 - 8) / 4];
    int position[9];
    int pad144[(0x744 - 0x144) / 4];
    SyncAlign syncAlign;
};

class CDataArrays {
public:
    int GetFlag(unsigned int index);
};

class CameraControllerBase {
public:
    void SetObjectFollowed(unsigned int objectId, bool follow);
};

class GameModeController {
public:
    int pad0[0x60 / 4];
    CameraControllerBase* cameraController;
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
    void ReleaseTimeScale(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int GetSafeLocation(void* position, float maxRadius, void* path, int reachable, void* out, bool snap, int creatureCheck, float minRadius);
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
            CCCreature* c = ((CCObject*)object)->GetCreature();
            if (c != 0) {
                if (arr->GetFlag(1)) {
                    g_clientExoApp->gameModeController->cameraController->SetObjectFollowed(c->field4.Get(), false);
                }
                g_clientExoApp->ReleaseTimeScale(c->field4.Get());
                c->SetControllerInteractionCount(1);
                c->EndManualPlacement();
                c->syncAlign.ReverseIfPositive();
                Vec3 pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                float minRadius = 0.0f;
                int ok = c->GetArea()->GetSafeLocation(&c->position, 5.0f, c->Movement(), 0, &pos, false, 0, minRadius);
                if (ok != 0) {
                    ((CCObject*)c)->SetPosition(&pos, false);
                }
            }
        }
    }
    return EndShared(command, object);
}
