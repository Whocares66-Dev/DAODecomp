// best attempt, score 4 (0 = match), Claude Haiku: NAME: 0x00569490 Graphics::IMemoryFootprint::scalar deleting destructor cannot be right because 0 bytes differ and the vftable slot 0 of MaterialArtParameter (0xAF4FD8+0) points there: the derived class's implicit deleting destructor is byte-identical to the base's and folded into it, so the library name is the base's; the derived class cannot truthfully declare that name. Tried: base dtor declared, base dtor inline {}, derived explicit virtual ~MaterialArtParameter() {}. Code bytes all match; only the reference name check fails (score 4).
// Candidate for 0x0050F250 Graphics::MaterialArtParameter::MaterialArtParameter. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class MaterialArtParameter : public Graphics::IMemoryFootprint {
public:
    MaterialArtParameter();
    virtual ~MaterialArtParameter() {}
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault();
    virtual void SetMin(void* text);
    virtual void SetMax(void* text);
    virtual bool Validate();

    bool unk4;
    int unk8;
    bool unkC;
};
}

// FUNCTION: 0x0050F250
Graphics::MaterialArtParameter::MaterialArtParameter()
{
    unk4 = false;
    unk8 = 0;
    unkC = true;
}
