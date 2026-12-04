#pragma once

namespace GraphicsStructures
{
class IObjectNodeFunctor
{
  public:
    virtual ~IObjectNodeFunctor()
    {
    }                                        // slot 0, 0x00542CC0
    virtual bool operator()(void *node) = 0; // slot 1
};
} // namespace GraphicsStructures
