#include "FacialAnimation/FacialAnimationBlueprint.h"  // verified class header (tools/adopt.py)
#include <vector>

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

// FUNCTION: 0x0084EA30
bool FacialAnimation::FacialAnimationPlayer::BindBone(void* name, void* node, int level) {
    unsigned index = blueprint->GetBoneIndex(name);
    if (index == -1) return false;
    boneArray.At(index)->data[0] = (int)node;
    boneArray.At(index)->data[21] = level;
    return true;
}
