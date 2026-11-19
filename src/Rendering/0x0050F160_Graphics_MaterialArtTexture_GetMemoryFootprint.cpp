// Candidate for 0x0050F160 Graphics::MaterialArtTexture::GetMemoryFootprint.

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children) = 0;
};
}

namespace Graphics {
class MaterialArtParameter : public Graphics::IMemoryFootprint {
public:
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault();
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();
    virtual bool HasSameStage(void* other);
};
}

namespace Graphics {
class MaterialArtTexture : public Graphics::MaterialArtParameter {
public:
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault();
    virtual bool Validate();
};
}

// FUNCTION: 0x0050F160
void Graphics::MaterialArtTexture::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x34;
}
