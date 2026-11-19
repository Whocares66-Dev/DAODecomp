#include <windows.h>

namespace Stub {
struct Folded {
    void ZeroDwords_4_8();
};
}

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace TwoDimArrayCache {
class Entry {
public:
    Entry() { ((Stub::Folded*)this)->ZeroDwords_4_8(); }
    virtual ~Entry() {}
    virtual void Load() = 0;
    unsigned key;
    unsigned referenceCount;
};
}

namespace ProjectileCache {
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
}

// FUNCTION: 0x007E8AB0
ProjectileCache::ProjectileEntry::ProjectileEntry()
{
    acceleration = 0.0f;
    staticCollisions = false;
    minSpeed = 0.0f;
    dynamicCollisions = false;
    topSpeed = 0.0f;
    simulation = false;
    impactTimeout = 0.0f;
    alphaFade = false;
}
