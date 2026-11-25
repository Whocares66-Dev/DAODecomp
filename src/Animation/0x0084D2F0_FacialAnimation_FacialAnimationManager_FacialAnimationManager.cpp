// Candidate for 0x0084D2F0 FacialAnimation::FacialAnimationManager::~FacialAnimationManager.

#include <vector>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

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
    ECBase::ECDynArray<void*> vecs50;
    Unk60Obj unk60;
    char pad61[0xa8 - 0x61];
    Multithreading::Mutex mutexA8;
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint(int*, int*);
};
}

template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}
template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() { if (_Myfirst != 0) { _Destroy(_Myfirst, _Mylast); this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst); } _Myfirst = 0, _Mylast = 0, _Myend = 0; }
// FUNCTION: 0x0084D2F0
FacialAnimation::FacialAnimationManager::~FacialAnimationManager()
{
}
