// Candidate for 0x0084D7E0 FacialAnimation::FacialAnimationManager::FacialAnimationManager.

#include "FacialAnimation/FacialAnimationManager.h"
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




template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}
template<> inline __declspec(noinline) void std::vector<void*>::_Tidy() { if (_Myfirst != 0) { _Destroy(_Myfirst, _Mylast); this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst); } _Myfirst = 0, _Mylast = 0, _Myend = 0; }
// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : flag4(0), flag5(0), unk8(0), players(0), unk60(0), mutexA8(true, 0), ignoreVoicePosition(0)
{
}
