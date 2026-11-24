#pragma once
#include "Graphics/MaterialParam.h"
#include "Graphics/IMemoryFootprint.h"
namespace Graphics {


class MaterialTextureParam : public MaterialParam {
public:
    MaterialTextureParam(unsigned short stage, void* name, void* samplerName, int usage);
    virtual ~MaterialTextureParam();
    virtual void GetMemoryFootprint(int*, int*);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short);
    virtual std::string GetSamplerName() const;
    virtual bool Apply(void*, void*, void*, void*);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetValue(const void*, unsigned int, void*);
    static MaterialTextureParam* Create(void* name, void* samplerName, unsigned short stage);  // 0x00510660
    char pad24[0x24];
};
class MaterialTextureParamRef : public MaterialTextureParam {
public:
    MaterialTextureParamRef(unsigned short stage, void* name, void* samplerName)
        : MaterialTextureParam(stage, name, samplerName, 0) { unk48 = 0; }
    virtual void GetMemoryFootprint(int* own, int* children);
    virtual void vf18();
    virtual void vf1C();
    static void* Create(void* name, void* samplerName, unsigned short stage);
    unsigned int unk48;
};
}
