// Candidate for 0x0050F4E0 Graphics::MaterialArtVector4f::MaterialArtVector4f.

namespace std {
template<class T>
struct vector {
    vector(unsigned int count);
    int pad[4];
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
    MaterialArtParameter();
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
    MaterialArtVector4f();
    virtual void GetValuePointer();
    virtual ~MaterialArtVector4f();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetDefault(void* text);
    virtual bool Validate();
    int pad0[4];
    std::vector<void*> items;
    unsigned char flag24;
};
}

// FUNCTION: 0x0050F4E0
Graphics::MaterialArtVector4f::MaterialArtVector4f()
    : MaterialArtParameter(), items(0)
{
    flag24 = 0;
}
