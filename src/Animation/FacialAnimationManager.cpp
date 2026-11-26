#include "FacialAnimation/FacialAnimationManager.h"
#include <intrin.h>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

unsigned int FacialAnimation::FacialAnimationManager::s_allocatedBytes;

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


// From src/Animation/0x0084C600_FacialAnimation_FacialAnimationManager_Allocate.cpp
// FUNCTION: 0x0084C600
void * __cdecl FacialAnimation::FacialAnimationManager::Allocate(unsigned int size)
{
    void *p = ::operator new(size);
    if (p != 0) {
        s_allocatedBytes = s_allocatedBytes + size;
    }
    return p;
}

// From src/Animation/0x0084C620_FacialAnimation_FacialAnimationManager_AllocateDebug.cpp
// FUNCTION: 0x0084C620
void * __cdecl FacialAnimation::FacialAnimationManager::AllocateDebug(unsigned int size)
{
    void *p = Allocate(size);
    _ReadWriteBarrier();
    return p;
}

// From src/Animation/0x0084C630_FacialAnimation_FacialAnimationManager_Free.cpp
// FUNCTION: 0x0084C630
void __cdecl FacialAnimation::FacialAnimationManager::Free(void *p, unsigned int size)
{
    ::operator delete(p);
    s_allocatedBytes = s_allocatedBytes - size;
}

// From src/Animation/0x0084CB60_FacialAnimation_FacialAnimationManager_Update.cpp
// FUNCTION: 0x0084CB60
bool FacialAnimation::FacialAnimationManager::Update(double dt)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    return UpdatePlayers(dt);
}

// From src/Animation/0x0084D370_FacialAnimation_FacialAnimationManager_SetIgnoreVoicePosition.cpp
// FUNCTION: 0x0084D370
void FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition(unsigned char flag)
{
    ignoreVoicePosition = flag;
}

// From src/Animation/0x0084D3A0_FacialAnimation_FacialAnimationManager_CreatePlayer.cpp
// FUNCTION: 0x0084D3A0
void* FacialAnimation::FacialAnimationManager::CreatePlayer(void* blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    blueprint = FacialAnimationPlayer::Create((FacialAnimationBlueprint*)blueprint);
    if (!blueprint) {
        return 0;
    }
    reinterpret_cast<std::vector<unsigned int>*>(&players)->push_back(*reinterpret_cast<unsigned int*>(&blueprint));
    return blueprint;
}

// From src/Animation/0x0084D7E0_FacialAnimation_FacialAnimationManager_FacialAnimationManager.cpp
// FUNCTION: 0x0084D7E0
FacialAnimation::FacialAnimationManager::FacialAnimationManager()
    : flag4(0), flag5(0), unk8(0), players(0), unk60(0), mutexA8(true, 0), ignoreVoicePosition(0)
{
}

// From src/Animation/0x0084DCB0_FacialAnimation_FacialAnimationManager_Get.cpp
// FUNCTION: 0x0084DCB0
FacialAnimation::FacialAnimationManager* FacialAnimation::FacialAnimationManager::Get()
{
    static FacialAnimationManager s_instance;
    return &s_instance;
}
