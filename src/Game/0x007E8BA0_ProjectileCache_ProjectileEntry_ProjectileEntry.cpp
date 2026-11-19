namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};
}

namespace TwoDimArrayCache {
class Entry {
public:
    virtual ~Entry() {}
    virtual void Load() = 0;
    unsigned key;
    unsigned referenceCount;
};
}

namespace ProjectileCache {
class __declspec(novtable) ProjectileEntry : public TwoDimArrayCache::Entry {
public:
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

// FUNCTION: 0x007E8BA0
ProjectileCache::ProjectileEntry::~ProjectileEntry()
{
}
