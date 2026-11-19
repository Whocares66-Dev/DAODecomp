// Candidate for 0x0053A7A0 Graphics::GraphicsDriver::BindSwapSurface.

class SwapSurfaceStandIn {
public:
    virtual ~SwapSurfaceStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual int slot3();
};

namespace Graphics {

class GraphicsDriver {
public:
    int BindSwapSurface(void *surface);
};

}

// FUNCTION: 0x0053A7A0
int Graphics::GraphicsDriver::BindSwapSurface(void *surface)
{
    return ((SwapSurfaceStandIn *)surface)->slot3();
}
