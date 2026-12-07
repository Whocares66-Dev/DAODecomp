#pragma once
#include "General/Token.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/ShaderConstantTable.h"

namespace Graphics
{
struct ShaderTokenVtable
{
    void *slot0;
    void *slot1;
    void *slot2;
    void *slot3;
    void *slot4;
};

class ShaderHolder
{
  public:
    ShaderTokenVtable *vftablePtr;
};

struct ShaderHolderPointer
{
    ShaderHolder *pointer;
    operator ShaderHolder *() const
    {
        return pointer;
    }
    operator unsigned int() const
    {
        return reinterpret_cast<unsigned int>(pointer);
    }
    ShaderHolder *operator->() const
    {
        return pointer;
    }
    bool operator!=(int value) const
    {
        return pointer != reinterpret_cast<ShaderHolder *>(value);
    }
};

class Shader : public General::Token
{
  public:
    int unk4;
    virtual ~Shader()
    {
    }
    virtual int vf04() = 0;
    // Slots 2..9 are the same on the pixel and vertex shaders.
    virtual D3DDriver::ShaderParameter *GetParameterByName(const ECBase::PoolCharString &name) = 0; // 0x008740A0
    virtual void SetParameterData(D3DDriver::ShaderParameter *parameter, const unsigned int *data, unsigned int size) = 0;
    virtual void SetParameterBool(D3DDriver::ShaderParameter *parameter, bool value) = 0;
    virtual void SetParameterMatrix(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual void SetParameterVector(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual void SetParameterVector2(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual void SetParameterScalar(D3DDriver::ShaderParameter *parameter, const float *data) = 0;
    virtual bool IsValid() const = 0; // 0x008740B0

    void GetMemoryFootprint(MemoryFootprintTally *tally); // 0x00872820
};
} // namespace Graphics
