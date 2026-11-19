// Candidate for 0x0050F420 Graphics::MaterialArtVector4f::~MaterialArtVector4f. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};

class MaterialArtParameter : public IMemoryFootprint {
public:
    virtual void GetType() = 0;
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault(void* text);
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
};

class MaterialArtVector4f : public MaterialArtParameter {
public:
    virtual void GetValuePointer();
    virtual ~MaterialArtVector4f();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetDefault(void* text);
    virtual bool Validate();
    int pad0[4];
    std::vector<void*> items;
};
}

// FUNCTION: 0x0050F420
Graphics::MaterialArtVector4f::~MaterialArtVector4f()
{
}
