#pragma once
#include "Renderer/EclipseUmbraServices.h"

namespace Umbra
{
namespace LibraryDefs
{
}
} // namespace Umbra

namespace Renderer
{
}

namespace Renderer
{
class EclipseToolsetUmbraServices : public Renderer::EclipseUmbraServices
{
  public:
    explicit EclipseToolsetUmbraServices(IUmbraRenderer *driverRenderer = 0) : EclipseUmbraServices(driverRenderer)
    {
    }
    virtual void *allocateMemory(unsigned int size); // override slot 2, matched, 0x00469510
    virtual void deallocateMemory(void *block);      // override slot 3, matched, 0x00469520
};
} // namespace Renderer
