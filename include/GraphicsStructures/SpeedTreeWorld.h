#pragma once
#include "Graphics/SceneContainers.h"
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
        virtual void SetPosition(void *);
        virtual Graphics::IWindInstance *GetWindInstance();
        void UpdateWind();
        SpeedTreeWorld *world;
        Graphics::IWindInstance *wind;
        int unk0C;
        float position[4];
        float fraction;
        int unk24[3];
    };
    SpeedTreeWorld();
    virtual ~SpeedTreeWorld();
    virtual void SetWind(void *);
    virtual void Update();
    virtual Graphics::IWindProxy *CreateWindProxy(float *);
    virtual void DestroyWindProxy(void *);
    Graphics::IWindInstance *GetWindByFraction(void *, float);
    void UpdateWindProxies();
    union {
        Graphics::IWindInstanceContainer *windWorld;
        void *unk4;
    }; // +4: the wind set by SetWind (a CSpeedTreeWind)
    float unk8;
    ECBase::ECDynArray<WindProxy *> windProxies;
};
} // namespace GraphicsStructures
