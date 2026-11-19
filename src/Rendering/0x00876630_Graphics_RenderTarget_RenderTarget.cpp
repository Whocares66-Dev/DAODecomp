// Candidate for 0x00876630 Graphics::RenderTarget::~RenderTarget. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class RenderTarget : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~RenderTarget();
    virtual void vf04();
    virtual void vf08();
    virtual void BindAsRenderTarget() = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile() = 0;
    virtual void vf18() = 0;
};
}

// FUNCTION: 0x00876630
Graphics::RenderTarget::~RenderTarget() {}
