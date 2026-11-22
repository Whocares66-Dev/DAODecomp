// Candidate for 0x0084D2F0 FacialAnimation::FacialAnimationManager::~FacialAnimationManager.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
namespace Multithreading {

}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace FacialAnimation {
class Unk8Obj {
public:
    ~Unk8Obj();
};
class Unk60Obj {
public:
    ~Unk60Obj();
};

class FacialAnimationManager : public Graphics::IMemoryFootprint {
public:
    int pad4;
    Unk8Obj unk8;
    char pad9[0x50 - 0x09];
    std::vector<void*> vecs50;
    Unk60Obj unk60;
    char pad61[0xa8 - 0x61];
    Multithreading::Mutex mutexA8;
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint(int*, int*);
};
}

// FUNCTION: 0x0084D2F0
FacialAnimation::FacialAnimationManager::~FacialAnimationManager()
{
}
