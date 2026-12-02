#pragma once
#include "Graphics/IMemoryFootprint.h"

#include "ECBase/ECString.h"

namespace Graphics
{
class MaterialParam : public Graphics::IMemoryFootprint
{
  public:
    virtual ~MaterialParam(); // slot 0, 0x008386E0
    virtual void GetMemoryFootprint(int *own,
                                    int *children);        // override slot 1, matched, 0x0050F850
    virtual unsigned short GetSamplerIndex();              /* new slot 2, not yet matched, named after
                                                              Graphics::MaterialTextureParam::GetSamplerIndex */
    virtual void SetSamplerIndex(unsigned short index);    /* new slot 3, not yet matched, named after
                                                              Graphics::MaterialTextureParam::SetSamplerIndex */
    virtual ECBase::PoolCharString GetSamplerName() const; // new slot 4, matched, 0x005107F0
    virtual bool Apply(void *vs, void *ps, void *unknown, void *driver) = 0;
    virtual int GetType() = 0;
    virtual void *GetValueReference();
    virtual void SetValue(const void *data, unsigned int size, void *block) = 0;
    virtual void *GetValueAddress();
    virtual unsigned int GetValueSize(); // new slot 10: the value's size in bytes
                                         // (TemplateShaderParam<Math::Matrix4x4f>
                                         // 0x0050FCA0 returns 0x40)
    void SetName(void *name);
    void *GetName();
    MaterialParam(int kind);
    unsigned int nameId;                // +0x4 own, 4 files; also: unsigned char flag1D
                                        // (base-of-matched, 1 files)
    unsigned int vertexShaderHandle;    // +0x08
    unsigned int pixelShaderHandle;     // +0x0C
    unsigned short s10;                 // +0x10 own, 1 files
    unsigned short vertexRegister;      // +0x12 own, 1 files
    unsigned short vertexRegisterCount; // +0x14 own, 1 files
    unsigned short s16;                 // +0x16 own, 1 files
    unsigned short pixelRegister;       // +0x18 own, 1 files
    unsigned short pixelRegisterCount;  // +0x1A own, 1 files
    unsigned char flag1C;               // +0x1C own, 1 files
    unsigned char flag;                 // +0x1D own, 4 files
    char pad_001E[0x2];                 // +0x1E unproven
    int usage;                          // +0x20 own, 5 files; also: int usage20 (base-of-matched, 1 files)
};
} // namespace Graphics
