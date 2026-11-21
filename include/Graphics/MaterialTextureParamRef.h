#pragma once
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0;
};
class MaterialParam : public IMemoryFootprint {
public:
    virtual ~MaterialParam();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short);
    virtual void* GetSamplerName(void*);
    virtual bool Apply(void*, void*, void*, void*) = 0;
    virtual void vf18() = 0;
    virtual void vf1C();
    virtual void SetValue(void*, unsigned int, void*) = 0;
    virtual void vf24();
    virtual void GetValueSize();
    char pad0[0x20];
};
class MaterialTextureParam : public MaterialParam {
public:
    MaterialTextureParam(unsigned short stage, void* name, void* samplerName, int usage);
    virtual ~MaterialTextureParam();
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short);
    virtual void* GetSamplerName(void*);
    virtual bool Apply(void*, void*, void*, void*);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetValue(void*, unsigned int, void*);
    char pad24[0x24];
};
class MaterialTextureParamRef : public MaterialTextureParam {
public:
    MaterialTextureParamRef(unsigned short stage, void* name, void* samplerName)
        : MaterialTextureParam(stage, name, samplerName, 0) { unk48 = 0; }
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void vf18();
    virtual void vf1C();
    static void* Create(void* name, void* samplerName, unsigned short stage);
    unsigned int unk48;
};
}
