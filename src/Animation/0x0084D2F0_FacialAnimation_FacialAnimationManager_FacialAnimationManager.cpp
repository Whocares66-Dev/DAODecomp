// Candidate for 0x0084D2F0 FacialAnimation::FacialAnimationManager::~FacialAnimationManager.

#include "FacialAnimation/FacialAnimationManager.h"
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

}

template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}
template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() { if (_Myfirst != 0) { _Destroy(_Myfirst, _Mylast); this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst); } _Myfirst = 0, _Mylast = 0, _Myend = 0; }
// FUNCTION: 0x0084D2F0
FacialAnimation::FacialAnimationManager::~FacialAnimationManager()
{
}
