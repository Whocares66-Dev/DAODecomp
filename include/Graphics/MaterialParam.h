#pragma once
#include "Graphics/IMemoryFootprint.h"

#include "ECBase/ECString.h"

namespace D3DDriver
{
class ShaderParameter;
}
namespace Graphics
{
class MaterialParameterBlock;
class GraphicsDriver;
class VertexShader;
class PixelShader;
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
    virtual bool Apply(VertexShader *vs, PixelShader *ps, MaterialParameterBlock *block, GraphicsDriver *driver) = 0;
    virtual int GetType() = 0;
    virtual void *GetValueReference();
    virtual void SetValue(const void *data, unsigned int size, MaterialParameterBlock *block) = 0;
    virtual void *GetValueAddress();
    virtual unsigned int GetValueSize(); // new slot 10: the value's size in bytes
                                         // (TemplateShaderParam<Math::Matrix4x4f>
                                         // 0x0050FCA0 returns 0x40)
    void SetName(const ECBase::ECString *name);
    ECBase::ECString *GetName();
    MaterialParam(int kind);
    unsigned int nameId;                            // +0x4
    D3DDriver::ShaderParameter *vertexShaderHandle; // +0x08
    D3DDriver::ShaderParameter *pixelShaderHandle;  // +0x0C
    unsigned short vertexBlockOffset;               // +0x10 in Vector4f slots
    unsigned short vertexRegister;                  // +0x12
    unsigned short vertexRegisterCount;             // +0x14
    unsigned short pixelBlockOffset;                // +0x16 in Vector4f slots
    unsigned short pixelRegister;                   // +0x18
    unsigned short pixelRegisterCount;              // +0x1A
    bool columnMajor;                               // +0x1C
    bool shaderControlsAsFloat;                     // +0x1D
    char pad_001E[0x2];                             // +0x1E unproven
    int usage;                                      // +0x20
};
} // namespace Graphics
