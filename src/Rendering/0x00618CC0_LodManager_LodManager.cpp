// Candidate for 0x00618CC0 LodManager::LodManager.

namespace std {
template<class T> struct vector {
    int pad[4];
    vector();
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<class A, class B> struct pair {
    A first;
    B second;
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    int pad[4];
    ECDynArray();
    void _Tidy() throw();
    ~ECDynArray() throw() { _Tidy(); }
};
}

class LodBand {
public:
    float pad0[6];
    int unk18;
    float rest[8];
    LodBand();
    ~LodBand();
};

class ILodRecycler {
public:
    ILodRecycler();
    virtual ~ILodRecycler() {}
    virtual bool AcquireObject(unsigned int level, unsigned int id) = 0;
    virtual void ReleaseObject(unsigned int level, unsigned int id) = 0;
};

struct Vector4f { float x,y,z,w; Vector4f() : x(0.0f), y(0.0f), z(0.0f) {} };
class LodManager : public ILodRecycler {
public:
    char pad0[0x10 - 4];
    Vector4f origin;
    float unk20;
    float unk24;
    bool unk28;
    bool skipDistanceScale;
    std::vector<void*> lists[3];
    LodBand bands[4];
    std::vector<void*> tail;
    bool unk15C;
    int unk160;
    LodManager();
    virtual ~LodManager();
    virtual bool AcquireObject(unsigned int level, unsigned int id);
    virtual void ReleaseObject(unsigned int level, unsigned int id);
};

// FUNCTION: 0x00618CC0
LodManager::LodManager()
    : unk20(1.0f), unk24(0.0f), unk28(true), skipDistanceScale(false), tail(0)
{
    unk15C = false;
    unk160 = 0;
    bands[0].unk18 = 0;
    bands[1].unk18 = 1;
    bands[2].unk18 = 2;
    bands[3].unk18 = 3;
}

