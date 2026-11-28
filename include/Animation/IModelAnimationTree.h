#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Animation
{
// Abstract interface base proven by ModelAnimationTree RTTI (0x00B26674:
// ModelAnimationTree -> IModelAnimationTree -> Graphics::IMemoryFootprint).
class IModelAnimationTree : public Graphics::IMemoryFootprint
{
  public:
    virtual ~IModelAnimationTree()
    {
    }
};
} // namespace Animation
