namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};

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

class MaterialArtTexture : public Graphics::MaterialArtParameter {
public:
    MaterialArtTexture();
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
    virtual void SetDefault();
    virtual bool Validate();
    virtual bool HasSameStage(void* other);

    unsigned short unk10;
    int pad14;
    volatile unsigned char unk18;
    int pad1c[3];
    volatile int unk28;
    volatile int unk2c;
    int unk30;
    static int s_invalidId;
};
}

__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter()
{
    unk4 = false;
    unk8 = 0;
    unkC = true;
}

// FUNCTION: 0x0050F320
Graphics::MaterialArtTexture::MaterialArtTexture()
{
    unk10 = 0xffff;
    unk28 = 0;
    unk2c = 0xf;
    unk18 = 0;
    unk30 = s_invalidId;
}
