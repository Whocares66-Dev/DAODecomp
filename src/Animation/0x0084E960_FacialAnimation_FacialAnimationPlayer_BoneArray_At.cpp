extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    char _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(_Myfirst + n); }
};
}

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
