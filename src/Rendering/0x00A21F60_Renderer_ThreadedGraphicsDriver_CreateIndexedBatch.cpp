namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
    virtual void vfunction1() {}
    virtual void vfunction2() {}
    virtual void vfunction3() {}
    virtual void vfunction4() {}
    virtual void vfunction5() {}
    virtual void vfunction6() {}
    virtual void vfunction7() {}
    virtual void vfunction8() {}
    virtual void vfunction9() {}
    virtual void vfunction10() {}
    virtual void vfunction11() {}
    virtual void vfunction12() {}
    virtual void vfunction13() {}
    virtual void vfunction14() {}
    virtual void vfunction15() {}
    virtual void vfunction16() {}
    virtual void vfunction17() {}
    virtual void vfunction18() {}
    virtual void vfunction19() {}
    virtual void vfunction20() {}
    virtual void vfunction21() {}
    virtual void vfunction22() {}
    virtual void vfunction23() {}
    virtual void* vfunction24(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
};
}

namespace Renderer {
class GraphicsCommandRing;

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void* CreateIndexedBatch(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
};
}

// FUNCTION: 0x00A21F60
void* ::Renderer::ThreadedGraphicsDriver::CreateIndexedBatch(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
    return ((Graphics::GraphicsDriver*)wrappedDriver)->vfunction24(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}
