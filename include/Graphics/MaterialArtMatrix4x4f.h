#pragma once
#include "Graphics/MaterialArtParameter.h"
namespace Graphics
{

// vftable 0x00AF5034, 10 slots: GetType is folded return five; Validate
// 0x0050F2D0 (also the texture's and the vector's); slot 9 the matrix's address
// (folded get address 0x10). 0x60 bytes (GetMemoryFootprint 0x0050F230).
class MaterialArtMatrix4x4f : public MaterialArtParameter
{
  public:
    MaterialArtMatrix4x4f();
    virtual ~MaterialArtMatrix4x4f();
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType();
    virtual void SetDefault(ECBase::ECString *text);
    virtual bool Validate();
    virtual float *GetValuePointer();
    float matrix[16]; // +0x10
    char pad50[0x10];
};
} // namespace Graphics
