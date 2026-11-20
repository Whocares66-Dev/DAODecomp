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
class FacialAnimationBlueprint {
public:
    virtual ~FacialAnimationBlueprint();
    virtual void GetMemoryFootprint();
    virtual unsigned GetBoneIndex(void* name);
};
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
