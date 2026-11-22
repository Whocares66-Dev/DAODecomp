#include "Math/VectorUA4f.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    char _Alval; T* _Myfirst; T* _Mylast; T* _Myend;
    unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    T& operator[](unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(_Myfirst + n); }
};
}
namespace OC3Ent { namespace Face {
class FxActorInstance { public: char pad0[0x34]; int state; void StopAnim(); };
} }
class SoundEventInstance { public: bool Stop(unsigned char); };
namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    struct Vec3 { float x,y,z; Vec3& operator=(const Vec3& v) { x=v.x; y=v.y; z=v.z; return *this; } };
    struct Vec4 { float x,y,z,w; Vec4& operator=(const Vec4& v) { x=v.x; y=v.y; z=v.z; w=v.w; return *this; } };
    struct Bone { void* node; Vec4 a; Vec3 b; Vec3 c; Vec4 d; Vec3 e; Vec3 f; int level; };
    class BoneArray {
    public:
        std::vector<Bone> bones;
        Bone* At(unsigned i) { if (i < bones.size()) return &bones[i]; return &s_default; }
        static Bone s_default;
    };
    bool StopAnimation(bool fade, bool stopSound);
    char pad0[4]; OC3Ent::Face::FxActorInstance* actorInstance; int unk8; int unkC;
    SoundEventInstance* soundInstance; BoneArray boneArray; void* poseStore;
    Math::VectorUA4f v28,v38,v48,v58;
    double fadeOutStartTime, currentTime;
    char pad78[5]; bool fadingOut;
};
}
// FUNCTION: 0x0084EC40
bool FacialAnimation::FacialAnimationPlayer::StopAnimation(bool fade, bool stopSound)
{
    fadingOut = fade;
    if (!actorInstance || actorInstance->state == 2) return false;
    actorInstance->StopAnim();
    fadeOutStartTime = currentTime;
    v28.Math::VectorUA4f::VectorUA4f((const void*)&v48);
    v38.Math::VectorUA4f::VectorUA4f((const void*)&v58);
    for (unsigned i = 0; i < boneArray.bones.size(); ++i) {
        boneArray.At(i)->b = boneArray.At(i)->e;
        boneArray.At(i)->a = boneArray.At(i)->d;
        boneArray.At(i)->c = boneArray.At(i)->f;
    }
    if (soundInstance && stopSound) soundInstance->Stop(0);
    soundInstance = 0;
    return true;
}
