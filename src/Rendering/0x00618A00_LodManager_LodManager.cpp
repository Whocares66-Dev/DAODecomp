// Candidate for 0x00618A00 LodManager::~LodManager.

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class LodBand {
public:
    float data[15];
    ~LodBand();
};

class ILodRecycler {
public:
    virtual ~ILodRecycler() {}
    virtual bool AcquireObject(unsigned int level, unsigned int id) = 0;
    virtual void ReleaseObject(unsigned int level, unsigned int id) = 0;
};

class LodManager : public ILodRecycler {
public:
    char pad0[0x2c - 4];
    std::vector<void*> lists[3];
    LodBand bands[4];
    std::vector<void*> tail;
    virtual ~LodManager();
    virtual bool AcquireObject(unsigned int level, unsigned int id);
    virtual void ReleaseObject(unsigned int level, unsigned int id);
};

// FUNCTION: 0x00618A00
LodManager::~LodManager()
{
}
