#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace FacialAnimation
{
// Abstract interface base proven by FacialAnimationManager RTTI (0x00B2B4EC:
// FacialAnimationManager -> IFacialAnimationManager ->
// Graphics::IMemoryFootprint).
class IFacialAnimationManager : public Graphics::IMemoryFootprint
{
  public:
    virtual ~IFacialAnimationManager()
    {
    }
};
} // namespace FacialAnimation
