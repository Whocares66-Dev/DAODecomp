namespace Umbra {
class Commander {
public:
    Commander();
    virtual ~Commander();
    int unk04;
};

class NullCommander : public Commander {
public:
    virtual void unk04();
};

class Camera {
public:
    void setParameters(int a, int b);
    void resolveVisibility(Commander* c, int mode, float t);
};
}

class GraphicsDevice {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual int unk3C(int mode, float a, float b);
    virtual int unk40();
};

extern GraphicsDevice* g_graphics;

namespace Renderer {
class EclipseUmbraScene {
public:
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[8];
    Umbra::Camera* camera;
    void BuildSceneDatabase();
};
}

// FUNCTION: 0x00466880
void Renderer::EclipseUmbraScene::BuildSceneDatabase()
{
    Umbra::NullCommander cmd;
    GraphicsDevice* g = g_graphics;
    this->camera->setParameters(g->unk40(), g_graphics->unk3C(3, 1.0f, 1.0f));
    this->camera->resolveVisibility(&cmd, 1, 0.0f);
}
