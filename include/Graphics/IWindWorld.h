#pragma once
namespace Graphics
{
class IWindProxy;
class IWindInstanceContainer;
} // namespace Graphics

namespace Graphics
{
class IWindWorld
{
  public:
    virtual ~IWindWorld()
    {
    }
    virtual void SetWind(Graphics::IWindInstanceContainer *wind) = 0;
    virtual void Update() = 0;
    virtual Graphics::IWindProxy *CreateWindProxy(float *position) = 0; // returns the new proxy
                                                                        // (SpeedTreeWorld::CreateWindProxy
                                                                        // 0x00536570: ret 4, proxy in eax)
    virtual void DestroyWindProxy(Graphics::IWindProxy *proxy) = 0;
};
} // namespace Graphics
