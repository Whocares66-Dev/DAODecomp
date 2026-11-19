namespace Graphics {
class MaterialPass {
public:
    static void ResetFrameStat();
    static void ResetParameterPool();
};

class ISceneInstance {
public:
    int* GetDword_0xC0();
    void PrepareFrame();
    void BeginAnimationUpdate(void* frame);
    void WaitAnimationUpdate();
    void UpdateObjects();
    void UpdatePhysics();
    void BeginEmitterUpdate(void* frame);
    void WaitEmitterUpdate();
};
}

namespace GraphicsStructures {
void AdvanceFrameStamp();
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    static FacialAnimationManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13(double value);
    virtual void slot14();
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void TickScene(void* scene, bool tickFaces, bool stepWorld, bool frameFirst);
    void WaitForRenderThread();
    void FlushDeferredDeletes();

    char pad0[0x48];
    double field48;
    char pad1[0x58 - 0x50];
    void* field58;
};
}

// FUNCTION: 0x0052A090
void Eclipse::IGraphicsInternal::TickScene(void* scene, bool tickFaces, bool stepWorld, bool frameFirst)
{
    void* saved = field58;
    field58 = scene;
    Graphics::ISceneInstance* s = (Graphics::ISceneInstance*)scene;
    int* cfg = s->GetDword_0xC0();
    Graphics::MaterialPass::ResetFrameStat();
    GraphicsStructures::AdvanceFrameStamp();
    s->PrepareFrame();
    s->BeginAnimationUpdate((void*)((void**)cfg)[1]);
    s->WaitAnimationUpdate();
    if (tickFaces) {
        FacialAnimation::FacialAnimationManager::Get()->slot13(field48);
        FacialAnimation::FacialAnimationManager::Get()->slot14();
    }
    s->UpdateObjects();
    if (stepWorld) {
        s->UpdatePhysics();
    }
    if (frameFirst) {
        WaitForRenderThread();
        FlushDeferredDeletes();
        Graphics::MaterialPass::ResetParameterPool();
    }
    s->BeginEmitterUpdate((void*)((void**)cfg)[1]);
    s->WaitEmitterUpdate();
    field58 = saved;
}
