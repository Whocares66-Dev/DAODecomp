// Candidate for 0x00870240 Graphics::RenderStream::~RenderStream. Check: python tools/daocheck.py <this file>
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
class RenderStream : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~RenderStream();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x00870240
Graphics::RenderStream::~RenderStream() {
}
