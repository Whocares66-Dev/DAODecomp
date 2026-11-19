// Candidate for 0x00402010 EclipseGame::ShutdownGraphics.

namespace Graphics { class ISceneInstance; }

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual bool unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20(int flag);
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(Graphics::ISceneInstance* scene);
};

extern GraphicsDevice* g_graphics;

namespace Eclipse {
class PlatformWin32 {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual bool DestroyMainWindow();
};
}

class EclipseGame {
public:
    bool ShutdownGraphics();
    char pad0[0x4c];
    Graphics::ISceneInstance* mainScene;
    char pad1[0xc8 - 0x50];
    Eclipse::PlatformWin32* platform;
};

// FUNCTION: 0x00402010
bool EclipseGame::ShutdownGraphics()
{
    g_graphics->unk38(mainScene);
    mainScene = 0;
    g_graphics->unk20(0);
    bool a = g_graphics->unkC();
    bool b = platform->DestroyMainWindow();
    bool r = a & b;
    return r;
}
