#pragma once

#include <string>

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Graphics {
class MaterialParam : public Graphics::IMemoryFootprint {
public:
    virtual ~MaterialParam();  // slot 0, 0x008386E0
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);  // override slot 1, matched, 0x0050F850
    virtual unsigned short GetSamplerIndex();  /* new slot 2, not yet matched, named after Graphics::MaterialTextureParam::GetSamplerIndex */
    virtual void SetSamplerIndex(unsigned short index);  /* new slot 3, not yet matched, named after Graphics::MaterialTextureParam::SetSamplerIndex */
    virtual std::string GetSamplerName() const;  // new slot 4, matched, 0x005107F0
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver) = 0;
    virtual void vf18() = 0;
    virtual void vf1C();  /* new slot 7, not yet matched */
    virtual void SetValue(const void* data, unsigned int size, void* block) = 0;
    virtual void vf24();  /* new slot 9, not yet matched */
    virtual /*?*/ void GetValueSize(/* signature not read: see the disassembly */);  /* new slot 10, not yet matched, named after Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize */
    void SetName(void* name);
    void* GetName();
    MaterialParam(int kind);
    unsigned int nameId;  // +0x4 own, 4 files; also: unsigned char flag1D (base-of-matched, 1 files)
    unsigned int unk8;  // +0x8 own, 1 files; also: int usage20 (base-of-matched, 1 files)
    unsigned int unkC;  // +0xC own, 1 files
    unsigned short s10;  // +0x10 own, 1 files
    unsigned short s12;  // +0x12 own, 1 files
    unsigned short s14;  // +0x14 own, 1 files
    unsigned short s16;  // +0x16 own, 1 files
    unsigned short s18;  // +0x18 own, 1 files
    unsigned short s1A;  // +0x1A own, 1 files
    unsigned char flag1C;  // +0x1C own, 1 files
    unsigned char flag;  // +0x1D own, 4 files
    char pad_001E[0x2];  // +0x1E unproven
    int usage;  // +0x20 own, 5 files; also: int usage20 (base-of-matched, 1 files)
};
}

