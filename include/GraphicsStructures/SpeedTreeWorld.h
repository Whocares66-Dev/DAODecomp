#pragma once
#include "Graphics/SceneContainers.h"
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
#include "Graphics/IWindWorld.h"
#include "Graphics/IWindProxy.h"
#include "Graphics/IWindInstanceContainer.h"
namespace GraphicsStructures
{
class SpeedTreeWorld : public Graphics::IWindWorld
{
  public:
    class WindProxy : public Graphics::IWindProxy
    {
      public:
        WindProxy(SpeedTreeWorld *, float *);
        virtual ~WindProxy()
        {
        }
        virtual void SetPosition(const Math::Vector4f *);
        virtual Graphics::IWindInstance *GetWindInstance();
        void UpdateWind();
        SpeedTreeWorld *world;
        Graphics::IWindInstance *wind;
        Pathfinding::Vector4f position; // +0x10
        float fraction;                 // +0x20
    };
    SpeedTreeWorld();
    virtual ~SpeedTreeWorld();
    virtual void SetWind(Graphics::IWindInstanceContainer *);
    virtual void Update();
    virtual Graphics::IWindProxy *CreateWindProxy(float *);
    virtual void DestroyWindProxy(Graphics::IWindProxy *);
    Graphics::IWindInstance *GetWindByFraction(const Math::Vector4f *, float);
    void UpdateWindProxies();
    Graphics::IWindInstanceContainer *windWorld; // +0x4
    float lastWindTime;
    ECBase::ECDynArray<WindProxy *> windProxies;
};
} // namespace GraphicsStructures
