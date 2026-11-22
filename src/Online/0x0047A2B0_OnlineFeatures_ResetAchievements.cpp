// Candidate for 0x0047A2B0 OnlineFeatures::ResetAchievements.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
void* FUN_0041E250();

class Service {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual Service* vf3C();
};

namespace ECBase {

}
struct Achievement {
    char pad0[0x10C];
    unsigned char unk10C;
    unsigned char unk10D;
    unsigned char unk10E;
    unsigned char unk10F;
    int unk110;
    int unk114;
    char pad1[0x124 - 0x118];
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T* At(unsigned int i) {
        if (first == 0 || !(i < size())) return &s_default;
        T* volatile* p = (T* volatile*)&first;
        return &(*p)[i];
    }
    static T s_default;
    T* first;
    T* last;
};
}

class OnlineFeatures {
public:
    void ResetAchievements();
private:
    char pad6[0x6EF4];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A2B0
void OnlineFeatures::ResetAchievements()
{
    if (FUN_0041E250() != 0) {
        Service* s = (Service*)FUN_0041E250();
        if (s->vf3C() != 0) {
            Service* t = ((Service*)FUN_0041E250())->vf3C();
            t->vf10();
        }
    }
    int zero = 0;
    for (unsigned int n = 0; n < achievements.size(); ++n) {
        Achievement* e = achievements.At(n);
        e->unk10F = (unsigned char)zero;
        e = achievements.At(n);
        e->unk10E = (unsigned char)zero;
        e = achievements.At(n);
        e->unk10C = (unsigned char)zero;
        e = achievements.At(n);
        e->unk114 = zero;
        e = achievements.At(n);
        ((ECBase::ECString*)((char*)e + 0xD4))->Assign(L"");
    }
}


