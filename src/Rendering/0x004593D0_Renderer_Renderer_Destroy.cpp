namespace Renderer {
class Renderer {
public:
    static void Destroy(void* obj);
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
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16(int flags);
};

// FUNCTION: 0x004593D0
void Renderer::Renderer::Destroy(void* obj)
{
    if (obj != 0) {
        static_cast<RenderObject*>(obj)->vfn16(1);
    }
}
