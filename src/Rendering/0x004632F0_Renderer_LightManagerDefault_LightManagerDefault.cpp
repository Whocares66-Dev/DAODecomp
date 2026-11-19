namespace Renderer {
class LightList {
public:
    int unk0[6];
    ~LightList();
};
}

namespace Graphics {
class ISceneSubManager {
public:
    virtual ~ISceneSubManager();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind);
    int kind;
    void* scene;
};
}

namespace Renderer {
class LightManagerDefault : public Graphics::ISceneSubManager {
public:
    virtual ~LightManagerDefault();
    virtual void PrepareFrame();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
    LightList levelDynamic;
    LightList levelStatic;
    LightList probes;
    LightList ambient;
    LightList figureStatic;
    LightList figureDynamic;
};
}

// FUNCTION: 0x004632F0
Renderer::LightManagerDefault::~LightManagerDefault()
{
}
