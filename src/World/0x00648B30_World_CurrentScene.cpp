class ISceneInstance {
public:
    void* GetPhysicsScene(int unused);
};

class CCArea {
public:
    int pad0[0x62c / 4];
    ISceneInstance* physicsScene;
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

namespace World {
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
