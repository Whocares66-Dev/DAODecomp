// Candidate for 0x004632F0 Renderer::LightManagerDefault::~LightManagerDefault. Check: python tools/daocheck.py <this file>

namespace Renderer {
class LightList {
public:
    char unk0[0x18];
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
    virtual void AddLights(void* object) = 0;
    virtual void vf18();
    virtual void RemoveLights(void* object) = 0;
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
    virtual void AddLights(void* object);
    virtual void RemoveLights(void* object);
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
