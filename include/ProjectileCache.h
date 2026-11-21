#pragma once
#include <windows.h>

namespace Stub {
struct Folded { void ZeroDwords_4_8(); };
}
namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}
class TwoDimArrayCache {
public:
    class Entry {
    public:
        Entry() { ((Stub::Folded*)this)->ZeroDwords_4_8(); }
        virtual ~Entry() {}
        virtual void Load() = 0;
        unsigned key;
        unsigned referenceCount;
    };
    virtual Entry* CreateEntry() = 0;
    virtual ~TwoDimArrayCache();
    char pad04[0x34];
};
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
