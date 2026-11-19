// Candidate for 0x0084D7E0 FacialAnimation::FacialAnimationManager::FacialAnimationManager.

namespace Multithreading {
class Mutex {
public:
    int pad[0x20 / 4];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(int alloc);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace FacialAnimation {
class StringMap {
public:
    int pad[0x48 / 4];
    StringMap(int pred);
    ~StringMap();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};
}

namespace FacialAnimation {
class FacialAnimationManager : public Graphics::IMemoryFootprint {
public:
    unsigned char flag4;
    unsigned char flag5;
    StringMap unk8;
    std::vector<void*> vecs50;
    StringMap unk60;
    Multithreading::Mutex mutexA8;
    unsigned char flagC8;
    FacialAnimationManager();
    virtual ~FacialAnimationManager();
};
}

// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : flag4(0), flag5(0), unk8(0), vecs50(0), unk60(0), mutexA8(true, 0), flagC8(0)
{
}
