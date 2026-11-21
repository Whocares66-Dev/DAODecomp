#pragma once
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
class __declspec(dllexport) RenderTarget : public General::Token, public IMemoryFootprint {
public:
    virtual ~RenderTarget();
    virtual int vf04();
    virtual int vf08();
    virtual void BindAsRenderTarget(int index, bool colour, bool depth) = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile() = 0;
    virtual void vf18() = 0;


    int pad0[2];
    void* viewport;
    unsigned int flags;
    int width;
    int height;
    int pad1[3];
    unsigned int depthFormat;
    int pad2;
    void* texture;
    int pad3;
    void* colorSurface;
    void* depthSurface;
    int backBufferIndex;
    int pad4[2];
    char pad5;
    bool depthSurfaceNotOwned;
};
}

