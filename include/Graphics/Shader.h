#pragma once
#include "General/Token.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/ShaderConstantTable.h"

namespace Graphics
{
class Shader : public General::Token
{
  public:
    int shaderType; // +0x04: 1 for pixel shaders, 2 for vertex shaders (their constructors)
    virtual ~Shader()
    {
    }
    virtual int GetShaderType() = 0;
    // Slots 2..9 are the same on the pixel and vertex shaders.
    virtual D3DDriver::ShaderParameter *GetParameterByName(const ECBase::PoolCharString &name) = 0;
    virtual void SetParameterData(D3DDriver::ShaderParameter *parameter, const void *data, unsigned int size) = 0;
    virtual void SetParameterBool(D3DDriver::ShaderParameter *parameter, bool value) = 0;
    virtual void SetParameterMatrix(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual void SetParameterVector(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual void SetParameterVector2(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual void SetParameterScalar(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual bool IsValid() const = 0;
};
} // namespace Graphics
