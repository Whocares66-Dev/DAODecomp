#pragma once
#include "Graphics/MaterialArtParameter.h"
#include "ECBase/ECDynArray.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"
namespace Math { struct Float4; }

namespace Graphics
{

// vftable 0x00AF508C, 10 slots: GetType 0x0050F0B0 (3 for an array, else 2),
// slot 9 GetValuePointer 0x00920030 (this+0x14). 0x28 bytes (GetMemoryFootprint
// 0x0050F210). The values are an ECDynArray<Math::VectorUA4f>: the constructor
// 0x0050F4E0 calls its (count) constructor 0x0046C3B0, SetDefault 0x0050F540
// its Clear 0x00507F00 and push_back 0x00507D70.
class MaterialArtVector4f : public MaterialArtParameter
{
  public:
    MaterialArtVector4f();
    virtual ~MaterialArtVector4f();
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType();
    virtual void SetDefault(ECBase::ECString *text);
    virtual bool Validate();
    virtual ECBase::ECDynArray<Math::VectorUA4f> *GetValuePointer();

    unsigned int count;                      // +0x10, the declared vector count
    ECBase::ECDynArray<Math::VectorUA4f> values; // +0x14
    bool flag24;                             // +0x24
};

} // namespace Graphics
