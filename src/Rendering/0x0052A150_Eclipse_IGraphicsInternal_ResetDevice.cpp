namespace Renderer {
class ScaleformRenderer {
public:
    bool LoadShaders();
};
void SelectDepthPath();
}

namespace Core {
class VectorRangeHolder {
public:
    void GetVectorRange(void** begin, void** end);
};
}

class SceneDataSink {
public:
    virtual void s0();
    virtual void s1();
    virtual void Slot2(void* a, void* b, bool c);
};

class RenderableItem {
public:
    virtual void s0();
    virtual void s1();
    virtual void Draw();
};

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(void* effect);
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void SetCurrentScene(void* scene);
    virtual void* GetCurrentScene();
    virtual void SetPlayerPosition();
    virtual void* CreateSceneCamera(void* name);
    virtual void vf30();
    virtual void* CreateScene();
    virtual void DestroyScene(void* scene);
    virtual int GetFrequency();
    virtual int vf40();

    void WaitForRenderThread();
    void BuildMixGuiQuad();
    void BuildVignetteMesh();
    void ResetDevice();

    char pad0[0xb8];
    SceneDataSink* sceneSink;      // 0xbc
    char pad1[0x4];
    bool f_c4;                     // 0xc4
    char pad2[0x6];
    bool f_cb;                     // 0xcb
    char pad3[0x24];
    Renderer::ScaleformRenderer* scaleform;  // 0xf0
    char pad4[0x20];
    bool f_114;                    // 0x114
    bool f_115;                    // 0x115
    char pad5[0x6];
    Core::VectorRangeHolder vecRange;  // 0x11c
};
}

// FUNCTION: 0x0052A150
void Eclipse::IGraphicsInternal::ResetDevice()
{
    WaitForRenderThread();
    int a = vf40();
    int b = GetFrequency();
    sceneSink->Slot2(&a, &b, f_c4 == 0);
    if (scaleform != 0)
        scaleform->LoadShaders();
    if (f_114) {
        BuildMixGuiQuad();
        BuildVignetteMesh();
    }
    void* begin;
    void* end;
    vecRange.GetVectorRange(&begin, &end);
    void** it = (void**)begin;
    void** last = (void**)end;
    for (; it < last; ++it) {
        ((RenderableItem*)*it)->Draw();
    }
    f_cb = true;
    f_115 = true;
    Renderer::SelectDepthPath();
}
