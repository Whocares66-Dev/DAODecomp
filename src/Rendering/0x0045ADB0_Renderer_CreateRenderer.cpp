// Candidate for 0x0045ADB0 Renderer::CreateRenderer.

class Renderer {
public:
    virtual void slot0();
    virtual bool IsValid();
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
    virtual ~Renderer();
    int pad0[(0x80 - 4) / 4];
    Renderer(void* driver, void* window, int width, int height, int a5, int offscreen, int depth, int stencil, int a11);
};

// FUNCTION: 0x0045ADB0
void* __cdecl Renderer_CreateRenderer(void* driver, void* window, void* name, int width, int height, int a6, int a7, int depth, int stencil, int offscreen, int a11)
{
    Renderer* r = new Renderer(driver, window, width, height, 1, offscreen, depth, stencil, a11);
    if (!r->IsValid()) {
        delete r;
        return 0;
    }
    return r;
}
