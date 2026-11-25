#include <vector>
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

// FUNCTION: 0x0084E960
Bone* BoneArray::At(unsigned int i)
{
    if (i < bones.size())
        return &bones[i];
    return &s_default;
}
