// Candidate for 0x005D5540 CClientExoApp::SetWorldClocksStopped.

namespace Graphics {
class PhysicsScene {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64();
};

class ISceneInstance {
public:
    void* GetPhysicsScene(int unused);
};
}

namespace EC {
class WorldTimer {
public:
    void Freeze();
    void Advance();
    unsigned long long TotalMicroseconds();
    void Unfreeze();
    char pad0[0x30];
    unsigned long long previousWorldMicroseconds;
};
}

namespace Animation {
class AnimationManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10();
    virtual void SetPaused(bool paused);
    static AnimationManager* Get();
};
}

class GraphicsObj {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20();
    virtual Graphics::ISceneInstance* vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34();
    virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54();
    virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64();
    virtual void vf68();
    virtual void SetPausedGraphics(bool paused);
};

extern GraphicsObj* g_graphics;

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0xd4 - 4];
    EC::WorldTimer* worldTimer;
    char pad1[0x100 - 0xd8];
    bool worldClocksStopped;

    void SetWorldClocksStopped(bool paused);
};

// FUNCTION: 0x005D5540
void CClientExoApp::SetWorldClocksStopped(bool paused)
{
    if (worldClocksStopped != paused) {
        if (paused == true) {
            worldTimer->Freeze();
            worldTimer->Advance();
            worldTimer->Advance();
        } else {
            worldTimer->Advance();
            EC::WorldTimer* t = worldTimer;
            t->previousWorldMicroseconds = t->TotalMicroseconds();
            worldTimer->Unfreeze();
        }
        Animation::AnimationManager* anim = Animation::AnimationManager::Get();
        anim->SetPaused(paused);
        GraphicsObj* g = g_graphics;
        Graphics::ISceneInstance* scene = g->vf24();
        if (scene != 0) {
            Graphics::PhysicsScene* ps = (Graphics::PhysicsScene*)scene->GetPhysicsScene(0);
            if (ps != 0) {
                if (paused) {
                    ps->vf60();
                } else {
                    ps->vf64();
                }
            }
        }
        g->SetPausedGraphics(paused);
        worldClocksStopped = paused;
    }
}
