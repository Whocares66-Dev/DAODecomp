#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Physics
{
class ClothMeshPrototype : public Graphics::IMemoryFootprint
{
  public:
    virtual void GetMemoryFootprint(int *size, int *extra);

  private:
    char pad04[0x34];
};
} // namespace Physics
