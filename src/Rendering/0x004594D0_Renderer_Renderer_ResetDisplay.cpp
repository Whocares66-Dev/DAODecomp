#include <windows.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2(void* a, int b, int c);
};

class MaterialManager {
public:
    static MaterialManager* Get();
    void ReloadShaders();
};

class GraphicsObject {
public:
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
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
};
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void ReloadTextures(bool all);
};
}

class RenderObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7(int flags);
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
};

extern Graphics::GraphicsObject* g_graphics;

namespace Renderer {

class Renderer {
public:
    virtual void ApplyCamera(void* camera, void* viewState);
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool AttachWindow(void* hwnd, int* width, int* height, int flag);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual RenderObject* slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16(int a);
    void ResetDisplay();
    static void __cdecl CreateMainRenderTarget(unsigned int size);
    int pad0;
    Graphics::GraphicsDriver* device;
    void* swapChain;
    RenderObject* r10;
};

}

// FUNCTION: 0x004594D0
void Renderer::Renderer::ResetDisplay()
{
    if (slot13() != 0) {
        slot13()->vfn7(1);
    }
    device->s1();
    TexManager::TextureManager::Get()->ReloadTextures(true);
    CreateMainRenderTarget(2);
    if (g_graphics != 0) {
        g_graphics->slot53();
    }
    Graphics::MaterialManager::Get()->ReloadShaders();
    if (slot13() != 0) {
        slot13()->vfn13();
        slot13()->vfn7(0);
    }
}
