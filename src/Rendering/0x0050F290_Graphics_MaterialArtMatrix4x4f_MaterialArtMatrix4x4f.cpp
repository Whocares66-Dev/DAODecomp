namespace Graphics {

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialArtParameter : public IMemoryFootprint {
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

class MaterialArtMatrix4x4f : public MaterialArtParameter {
public:
    MaterialArtMatrix4x4f();
    virtual void vf24();
    virtual ~MaterialArtMatrix4x4f() {}
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual void GetType();
    virtual void SetDefault();
    virtual bool Validate();
};

}

__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter()
{
    unk4 = false;
    unk8 = 0;
    unkC = true;
}

// FUNCTION: 0x0050F290
Graphics::MaterialArtMatrix4x4f::MaterialArtMatrix4x4f()
    : Graphics::MaterialArtParameter()
{
}
