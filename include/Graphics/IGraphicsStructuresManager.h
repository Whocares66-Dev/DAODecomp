#pragma once
#include "Graphics/IMemoryFootprint.h"

namespace Graphics
{
// RTTI (.?AVIGraphicsStructuresManager, typeinfo 0x00BF8940): the class
// hierarchy descriptor of GraphicsStructures::GraphicsStructuresManager lists
// IMemoryFootprint, IGraphicsStructuresManager, then the manager. The exe has
// no vftable of this class (no code stores it: the manager's constructor
// 0x0057B150 stores its own vftable 0x00AFA474 directly), so its own slot list
// is not proven; the manager declares the slots 2..41.
class IGraphicsStructuresManager : public IMemoryFootprint
{
  public:
    virtual ~IGraphicsStructuresManager()
    {
    }
};
} // namespace Graphics
