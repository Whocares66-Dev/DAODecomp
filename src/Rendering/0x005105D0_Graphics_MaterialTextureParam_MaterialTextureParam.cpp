// Candidate for 0x005105D0 Graphics::MaterialTextureParam::MaterialTextureParam.

#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class MaterialTextureParam : public MaterialParam {
public:
    MaterialTextureParam(unsigned short stage, void* name, const std::string& samplerName, int usage);
    virtual ~MaterialTextureParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual std::string GetSamplerName() const;
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void vf1C();
    virtual void SetValue(const void* texture, unsigned int bytes, void* pass);
    char pad1[0x28 - 0x24];
    unsigned short unk28;
    std::string unk2C;
};
}

// FUNCTION: 0x005105D0
Graphics::MaterialTextureParam::MaterialTextureParam(unsigned short stage, void* name, const std::string& samplerName, int usage)
    : Graphics::MaterialParam(usage), unk28(stage), unk2C(samplerName)
{
    SetName(name);
}
