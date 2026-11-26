#include "CCModule.h"
#include "CClientExoApp.h"

namespace World {
class HitResult {
public:
    float unk0;
    float unk4;
    float unk8;
    int unkC;
    int unk10;
    int unk14;
    char unk18;
    int unk1C;
    HitResult();
};
}

class ISceneInstance {
public:
    void* GetPhysicsScene(int unused);
};

class CCArea {
public:
    int pad0[0x62c / 4];
    ISceneInstance* physicsScene;
};






namespace World {

// From src/World/0x00648B10_World_HitResult_HitResult.cpp
// FUNCTION: 0x00648B10
World::HitResult::HitResult()
{
    float z = 0.0f;
    unk0 = z;
    unk4 = z;
    unk10 = 0;
    unk8 = z;
    unk14 = -1;
    unk18 = 0;
    unk1C = 0;
}

// From src/World/0x00648B30_World_CurrentScene.cpp
// FUNCTION: 0x00648B30
void* CurrentScene()
{
    void* result = 0;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0) {
            ISceneInstance* scene = area->physicsScene;
            if (scene != 0) {
                result = scene->GetPhysicsScene(0);
            }
        }
    }
    return result;
}
}
