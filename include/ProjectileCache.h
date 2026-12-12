#pragma once
#include "ECBase/ECString.h"
#include <windows.h>

#include "TwoDimArrayCache.h"
#include "VC8StringOperations.h"
#include "CRules.h"

class ProjectileCache : public TwoDimArrayCache
{
  public:
    __forceinline ProjectileCache() : TwoDimArrayCache(20)
    {
    }
    class ProjectileEntry : public TwoDimArrayCache::Entry
    {
      public:
        ProjectileEntry();
        virtual ~ProjectileEntry();
        virtual void Load();
        ECBase::ECString modelName;
        float acceleration;
        float minSpeed;
        float topSpeed;
        float impactTimeout;
        unsigned char staticCollisions;
        unsigned char dynamicCollisions;
        unsigned char simulation;
        unsigned char alphaFade;
    };
    virtual ProjectileEntry *CreateEntry();
};
extern CRules *g_rules;
