#pragma once
struct Vec4;
#include "Graphics/SceneContainers.h"
namespace Graphics {
class IWindWorld {
public:
 virtual ~IWindWorld() {}
 virtual void SetWind(void*) = 0;
 virtual void Update() = 0;
 virtual void* CreateWindProxy(void*) = 0;
 virtual void DestroyWindProxy(void*) = 0;
};
class IWindProxy {
public:
 virtual ~IWindProxy();
 virtual void SetPosition(void*) = 0;
 virtual void vf08() = 0;
};
}
class IWindWorld {
public:
 virtual void vf00();
 virtual unsigned vf04();
 virtual void* vf08(unsigned);
 virtual void vf0C(float, Vec4*, int, int);
};
namespace GraphicsStructures {
class SpeedTreeWorld : public Graphics::IWindWorld {
public:
 class WindProxy : public Graphics::IWindProxy {
 public:
  WindProxy(SpeedTreeWorld*, void*);
  virtual ~WindProxy() {}
  virtual void SetPosition(void*);
  virtual void vf08();
  void UpdateWind();
  SpeedTreeWorld* world; void* wind; int unk0C; float position[4]; float fraction; int unk24[3];
 };
 SpeedTreeWorld();
 virtual ~SpeedTreeWorld();
 virtual void SetWind(void*);
 virtual void Update();
 virtual void* CreateWindProxy(void*);
 virtual void DestroyWindProxy(void*);
 void DestroyWindProxy(WindProxy*);
 void* GetWindByFraction(void*, float);
 void UpdateWindProxies();
 union { ::IWindWorld* windWorld; void* unk4; };
 float unk8;
 ECBase::ECDynArray<WindProxy*> windProxies;
};
}


