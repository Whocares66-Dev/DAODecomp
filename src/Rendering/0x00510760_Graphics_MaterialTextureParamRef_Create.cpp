// Candidate for 0x00510760 Graphics::MaterialTextureParamRef::Create.

namespace Graphics {
class MaterialTextureParam {
public:
    MaterialTextureParam(unsigned short stage, void* name, void* samplerName, int usage);
    virtual ~MaterialTextureParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void* GetSamplerName(void* out);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetValue(void* texture, unsigned int bytes, void* pass);
    char pad0[0x48 - 0x04];
};

class MaterialTextureParamRef : public MaterialTextureParam {
public:
    MaterialTextureParamRef(unsigned short stage, void* name, void* samplerName)
        : MaterialTextureParam(stage, name, samplerName, 0) {
        unk48 = 0;
    }
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void vf18();
    virtual void vf1C();
    static void* Create(void* name, void* samplerName, unsigned short stage);
    unsigned int unk48;
};
}

// FUNCTION: 0x00510760
void* Graphics::MaterialTextureParamRef::Create(void* name, void* samplerName, unsigned short stage)
{
    return new MaterialTextureParamRef(stage, name, samplerName);
}
