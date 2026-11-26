#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationBlueprint.h"  // verified class header (tools/adopt.py)
#include <vector>

namespace Multithreading {

}

class Core {
public:
    template<class T> void VectorRemoveValue(T* value);
};

class UnkPlayer {
public:
    virtual void unk0(int arg);
};

namespace FacialAnimation {
class FacialAnimationManager {
public:
    char pad0[0x50];
    Core vecs50;
    char pad1[0xa8 - 0x50 - 4];
    int mutexA8;
    bool DestroyPlayer(void* player);
};
}

namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    struct Bone { int data[22]; };
    class BoneArray {
    public:
        std::vector<Bone> bones;
        Bone* At(unsigned int i) {
            if (i < bones.size())
                return &bones[i];
            return &s_default;
        }
        static Bone s_default;
    };
    bool BindBone(void* name, void* node, int level);
    int pad0[2];
    FacialAnimationBlueprint* blueprint;
    int padC[2];
    BoneArray boneArray;
    void* poseStore;
};
}

// From src/Animation/0x0084D060_FacialAnimation_FacialAnimationManager_DestroyPlayer.cpp
// FUNCTION: 0x0084D060
bool FacialAnimation::FacialAnimationManager::DestroyPlayer(void* player)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    UnkPlayer* p = (UnkPlayer*)player;
    *(void* volatile*)&player = p;
    if (p == 0) {
        return false;
    }
    vecs50.VectorRemoveValue<void*>(&player);
    p->unk0(1);
    return true;
}

// From src/Animation/0x0084EA30_FacialAnimation_FacialAnimationPlayer_BindBone.cpp
// FUNCTION: 0x0084EA30
bool FacialAnimation::FacialAnimationPlayer::BindBone(void* name, void* node, int level) {
    unsigned index = blueprint->GetBoneIndex(name);
    if (index == -1) return false;
    boneArray.At(index)->data[0] = (int)node;
    boneArray.At(index)->data[21] = level;
    return true;
}
