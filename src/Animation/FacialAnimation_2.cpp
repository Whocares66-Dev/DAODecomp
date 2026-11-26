#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include <vector>

namespace Multithreading {

}

namespace OC3Ent {
namespace Face {
class FxMemoryAllocationPolicy {
public:
    int pad0[5];
    FxMemoryAllocationPolicy(int a, int b, void* allocFn, void* allocDbgFn, void* freeFn);
    ~FxMemoryAllocationPolicy();
};
void __cdecl FxSDKStartup(FxMemoryAllocationPolicy* policy);
}
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    char pad0[5];
    unsigned char flag5;
    char pad6[0xa8 - 6];
    int mutexA8;
    static unsigned int s_allocatedBytes;
    static void* __cdecl Allocate(unsigned int size);
    static void* __cdecl AllocateDebug(unsigned int size);
    static void __cdecl Free(void* p, unsigned int size);
    bool Initialize();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();


namespace FacialAnimation {
namespace FacialAnimationPlayer {
struct Bone { int data[22]; };
struct BoneArray {
    std::vector<Bone> bones;
    Bone* At(unsigned int i);
    static Bone s_default;
};
}
}

using FacialAnimation::FacialAnimationPlayer::BoneArray;
using FacialAnimation::FacialAnimationPlayer::Bone;

// From src/Animation/0x0084C720_FacialAnimation_FacialAnimationManager_Initialize.cpp
// FUNCTION: 0x0084C720
bool FacialAnimation::FacialAnimationManager::Initialize()
{
    if (flag5 != 1) {
        Multithreading::ScopedLock lock((void*)&mutexA8, false);
        lock.Lock(-1);
        s_allocatedBytes = 0;
        OC3Ent::Face::FxMemoryAllocationPolicy policy(2, 1, (void*)Allocate, (void*)AllocateDebug, (void*)Free);
        OC3Ent::Face::FxSDKStartup(&policy);
        flag5 = 1;
    }
    return true;
}

// From src/Animation/0x0084E960_FacialAnimation_FacialAnimationPlayer_BoneArray_At.cpp
// FUNCTION: 0x0084E960
Bone* BoneArray::At(unsigned int i)
{
    if (i < bones.size())
        return &bones[i];
    return &s_default;
}
