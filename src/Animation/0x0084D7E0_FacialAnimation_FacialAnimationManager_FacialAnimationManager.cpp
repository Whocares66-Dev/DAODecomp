// Candidate for 0x0084D7E0 FacialAnimation::FacialAnimationManager::FacialAnimationManager.

#include <vector>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}



namespace FacialAnimation {
class StringMap {
public:
    int pad[0x48 / 4];
    StringMap(int pred);
    ~StringMap();
};
}


namespace FacialAnimation {
class FacialAnimationManager : public Graphics::IMemoryFootprint {
public:
    unsigned char flag4;
    unsigned char flag5;
    StringMap unk8;
    ECBase::ECDynArray<void*> vecs50;
    StringMap unk60;
    Multithreading::Mutex mutexA8;
    unsigned char flagC8;
    FacialAnimationManager();
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint(int*, int*);
};
}

template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}
template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() { if (_Myfirst != 0) { _Destroy(_Myfirst, _Mylast); this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst); } _Myfirst = 0, _Mylast = 0, _Myend = 0; }
// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : flag4(0), flag5(0), unk8(0), vecs50(0), unk60(0), mutexA8(true, 0), flagC8(0)
{
}
