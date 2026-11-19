// Candidate for 0x0040AFE0 EclipseGame::CreateScenes. Check: python tools/daocheck.py <this file>

class ISceneInstance;

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void SetScene(ISceneInstance* scene);
};

extern GraphicsDevice* g_graphics;

class Stub {
public:
    void NoOp_4(const wchar_t* name);
    void* GetDword_0xC0();
};

class GuiObject {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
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
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void* GetScene();
};

class ISceneInstance {
public:
    virtual void unk0();
};

class EclipseGame {
public:
    ISceneInstance* CreateScene(bool a, bool b);
    char pad0[0x4c];
    ISceneInstance* mainScene;
    void* guiScene;
    void CreateScenes();
};

// FUNCTION: 0x0040AFE0
void EclipseGame::CreateScenes()
{
    ISceneInstance* s = CreateScene(true, true);
    mainScene = s;
    ((Stub*)s)->NoOp_4(L"MainScene");
    void* g = ((Stub*)mainScene)->GetDword_0xC0();
    guiScene = ((GuiObject*)g)->GetScene();
    ((Stub*)guiScene)->NoOp_4(L"GUIScene");
    g_graphics->SetScene(mainScene);
}
