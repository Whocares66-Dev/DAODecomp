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
    bool UnbindBones();
    char pad0[0x14];
    BoneArray boneArray;
    void* poseStore;
};
}

// FUNCTION: 0x0084EB70
bool FacialAnimation::FacialAnimationPlayer::UnbindBones()
{
    for (unsigned int i = 0; i < boneArray.bones.size(); ++i) {
        boneArray.At(i)->data[0] = 0;
        boneArray.At(i)->data[21] = 2;
    }
    poseStore = 0;
    return true;
}
