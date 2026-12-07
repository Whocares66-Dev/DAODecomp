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

    void GetMemoryFootprint(MemoryFootprintTally *tally); // 0x00872820
    D3DDriver::ShaderParameter *GetParameterByName(const ECBase::PoolCharString &name); // 0x008740A0
    bool IsValid() const;                                 // 0x008740B0
};
} // namespace Graphics
