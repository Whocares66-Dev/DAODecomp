namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class Resources {
public:
    Resources(const Resources& other);
    ~Resources();
    int size;
};

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int pad4[4];
    unsigned strongCount;
};

template<class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
    int unk8;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other) = 0;
};
}

struct Vec16 {
    Vec16() : a(0), b(0), c(0), d(0) {}
    int a, b, c, d;
};

namespace Animation {
class ModelAnimation : public Multithreading::SynchSafePointerList<ModelAnimation>, public Graphics::IMemoryFootprint {
public:
    ModelAnimation(Resources* res1, Resources* res2);
    virtual ~ModelAnimation();
    virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
    void Load();
private:
    std::wstring name;
    int unk28;
    unsigned char flag2c;
    unsigned char flag2d;
    unsigned char flag2e;
    Resources r30;
    Resources r34;
    Vec16 unk38;
    int unk48;
    int unk4C;
};
}

// FUNCTION: 0x00816770
Animation::ModelAnimation::ModelAnimation(Resources* res1, Resources* res2)
    : Multithreading::SynchSafePointerList<ModelAnimation>(), name(), r30(*res1), r34(*res2),
      unk38()
{
    unk28 = 1;
    flag2c = 0;
    flag2d = 0;
    unk48 = 0;
    flag2e = 0;
    Load();
}
