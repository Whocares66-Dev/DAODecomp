#include "FacialAnimation/FacialAnimationManager.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "StringMap.h"
#include "Multithreading/ScopedLock.h"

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

namespace OC3Ent { namespace Face { void FxSDKShutdown(); } }

template<class T, class K>
static __forceinline void BeginIter(StringMap<T, K>& m, typename StringMap<T, K>::Iterator& out)
{
    if (!m.map.empty()) {
        out.it = m.map.begin();
        out.valid = true;
    } else {
        out.valid = false;
    }
}

// From src/Animation/0x0084D2F0_FacialAnimation_FacialAnimationManager_FacialAnimationManager.cpp
// FUNCTION: 0x0084D2F0
FacialAnimation::FacialAnimationManager::~FacialAnimationManager()
{
}

// From src/Animation/0x0084DDB0_FacialAnimation_FacialAnimationManager_Shutdown.cpp
// FUNCTION: 0x0084DDB0
bool FacialAnimation::FacialAnimationManager::Shutdown()
{
    if (flag5 != 0) {
        Multithreading::ScopedLock lock(&mutexA8, false);
        lock.Lock(-1);
        flag5 = 0;
        typedef StringMap<OC3Ent::Face::FxAnimSet*, ECBase::ECString> AnimSetMap;
        AnimSetMap::Iterator it((AnimSetMap::Iterator::UninitTag()));
        BeginIter(unk8, it);
        while (it.valid) {
            void* key = (void*)&it.it->first;
            UnloadAnimSet(key);
            BeginIter(unk8, it);
        }
        DeleteAllBlueprints(unk60.map);
        players.DeleteAll(false);
        OC3Ent::Face::FxSDKShutdown();
        flag4 = 1;
    }
    return true;
}
