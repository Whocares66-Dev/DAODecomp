void* __cdecl operator_new(unsigned int size);

namespace Renderer {

class Renderer {
public:
    virtual void slot0();
    virtual bool slot1();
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
    virtual void slot16(int a);
    Renderer(void* device);
    int pad0[(0x80 - 4) / 4];
};

}

// FUNCTION: 0x0045AF20
void* __cdecl Renderer_CreateOverlayRenderer(void* main_renderer)
{
    Renderer::Renderer* d = new Renderer::Renderer(((void**)main_renderer)[2]);
    if (!d->slot1()) {
        d->slot16(1);
        return 0;
    }
    return d;
}
