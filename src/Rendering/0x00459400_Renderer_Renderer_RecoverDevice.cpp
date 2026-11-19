// Candidate for 0x00459400 Renderer::Renderer::RecoverDevice.

namespace Graphics {
class GraphicsDriver {
public:
    virtual void vfn0(); virtual void vfn1(); virtual void vfn2(); virtual void vfn3();
    virtual void vfn4(); virtual void vfn5(); virtual void vfn6(); virtual void vfn7();
    virtual void vfn8(); virtual void vfn9(); virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30(); virtual void vfn31();
    virtual void vfn32(); virtual void vfn33(); virtual void vfn34(); virtual void vfn35();
    virtual void vfn36(); virtual void vfn37(); virtual void vfn38(); virtual void vfn39();
    virtual void vfn40(); virtual void vfn41(); virtual void vfn42(); virtual void vfn43();
    virtual void vfn44(); virtual void vfn45(); virtual void vfn46(); virtual void vfn47();
    virtual void vfn48(); virtual void vfn49(); virtual void vfn50(); virtual void vfn51();
    virtual void vfn52(); virtual void vfn53(); virtual void vfn54(); virtual void vfn55();
    virtual void vfn56(); virtual void vfn57(); virtual void vfn58(); virtual void vfn59();
    virtual void vfn60(); virtual void vfn61(); virtual void vfn62(); virtual void vfn63();
    virtual void vfn64(); virtual void vfn65(); virtual void vfn66(); virtual void vfn67();
    virtual void vfn68(); virtual void vfn69(); virtual void vfn70(); virtual void vfn71();
    virtual void vfn72(); virtual void vfn73(); virtual void vfn74(); virtual void vfn75();
    virtual void vfn76(); virtual void vfn77(); virtual void vfn78(); virtual void vfn79();
    virtual void vfn80(); virtual void vfn81(); virtual void vfn82(); virtual void vfn83();
    virtual void vfn84(); virtual void vfn85(); virtual void vfn86(); virtual void vfn87();
    virtual void vfn88();
};
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void ReloadTextures(bool all);
};
}

namespace Renderer {
void __cdecl CreateMainRenderTarget(unsigned int size);

class Renderer {
public:
    int pad0[0x8 / 4];
    Graphics::GraphicsDriver* device;
    void RecoverDevice();
};
}

extern Graphics::GraphicsDriver* g_graphics;

// FUNCTION: 0x00459400
void Renderer::Renderer::RecoverDevice()
{
    device->vfn88();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    ::Renderer::CreateMainRenderTarget(1);
    if (g_graphics != 0) {
        g_graphics->vfn53();
    }
}
