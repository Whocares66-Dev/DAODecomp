namespace std {
template<class T> struct vector {
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    ECDynArray(unsigned int n);
    void Reserve(unsigned int n);
    ~ECDynArray();
    int pad[4];
};
}

struct ObjectId {
    unsigned int id;
};

class CCVisualEffectPool {
public:
    CCVisualEffectPool(unsigned int n);
    ~CCVisualEffectPool();
    int pad[0x11];
};

class VfxManager {
public:
    VfxManager();
    CCVisualEffectPool pool;
    std::vector<unsigned int> list44;
    std::vector<ObjectId> pendingLoads;
    ECBase::ECDynArray<unsigned int> kept;
    unsigned int keptCap;
    bool flag78;
};

// FUNCTION: 0x0079E790
VfxManager::VfxManager()
    : pool(0x14), list44(0), pendingLoads(0), kept(0)
{
    flag78 = false;
    keptCap = 0x10;
    kept.Reserve(0x10);
}
