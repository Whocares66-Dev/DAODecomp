#pragma once
#include <string>
#include <windows.h>

#include "TwoDimArrayCache/Entry.h"

class ProjectileCache : public TwoDimArrayCache {
public:
    class ProjectileEntry : public TwoDimArrayCache::Entry {
    public:
        ProjectileEntry();
        virtual ~ProjectileEntry();
        virtual void Load();
        std::wstring modelName;
        float acceleration;
        float minSpeed;
        float topSpeed;
        float impactTimeout;
        bool staticCollisions;
        bool dynamicCollisions;
        bool simulation;
        bool alphaFade;
    };
    virtual ProjectileEntry* CreateEntry();
};
