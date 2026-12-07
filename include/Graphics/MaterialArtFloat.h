#pragma once
#include "Graphics/MaterialArtParameter.h"
namespace Graphics
{

// vftable 0x00AF5000, 12 slots: GetType is folded return one; slot 9 returns min
// (fld [ecx+0x14], folded with GMatrix2D::GetY 0x00977C30), slot 10 GetMax
// 0x0050F1E0, slot 11 the value's address (folded get address 0x10). 0x1C bytes
// (GetMemoryFootprint 0x0050F1F0).
class MaterialArtFloat : public MaterialArtParameter
{
  public:
    MaterialArtFloat();
    virtual ~MaterialArtFloat();
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType();
    virtual void SetDefault(ECBase::ECString *text);
    virtual void SetMin(ECBase::ECString *text);
    virtual void SetMax(ECBase::ECString *text);
    virtual bool Validate();
    virtual float GetMin();
    virtual float GetMax();
    virtual float *GetValuePointer();
    float value; // +0x10, 1.0 by default
    float min;   // +0x14
    float max;   // +0x18, 1.0 by default
};
} // namespace Graphics
