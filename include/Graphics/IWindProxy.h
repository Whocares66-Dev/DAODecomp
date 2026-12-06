#pragma once

namespace Graphics
{
// The wind proxy interface: vftable 0x00AF6ED4 (RTTI
// .?AVIWindProxy@Graphics@@), implemented by
// GraphicsStructures::SpeedTreeWorld::WindProxy (vftable 0x00AF7084).
class IWindInstance;
class IWindProxy
{
  public:
    IWindProxy()
    {
    }
    virtual ~IWindProxy()
    {
    }
    virtual void SetPosition(void *position) = 0;
    virtual IWindInstance *GetWindInstance() = 0;
};
} // namespace Graphics
