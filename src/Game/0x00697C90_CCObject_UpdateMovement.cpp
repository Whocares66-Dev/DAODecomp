// Candidate for 0x00697C90 CCObject::UpdateMovement. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct AnimationRequest {
    unsigned int animId;    // +0x00
    int durationMs;         // +0x04
    float speed;            // +0x08
    int unk0C;              // +0x0C
    int state;              // +0x10
    int counter;   // +0x14
};

class AnimBase {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void PlayAnimationById(unsigned int animId, float speed, float a, float b, float c, void* d, bool e); // +0x58
    virtual void vf5C();
    virtual void StopAnimationById(unsigned int animId); // +0x60
};

#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Size() const { return this->size(); }
    __forceinline T& At(unsigned index) {
        if (index < Size()) return (*this)[index];
        return s_default;
    }
    void RemoveAt(unsigned index);
};
}
class CCObject {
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void UpdateMovement(float dt);  // +0x110 (slot 68)
    virtual void OnAnimationPlayed();       // +0x114 (slot 69)
    virtual void ApplyRootMotion(float dt); // +0x118 (slot 70)

    char pad04[0x154 - 0x04];
    AnimBase* animBase;                                                 // +0x154
    char pad158[0x168 - 0x158];
    ECBase::ECDynArray<AnimationRequest*> animationRequestsOnce;        // +0x168
    ECBase::ECDynArray<AnimationRequest*> animationRequestsLooping;     // +0x178
    char pad188[0x2C5 - 0x188];
    unsigned char active;                                               // +0x2C5

    int GetPlayingAnimation();
};

// FUNCTION: 0x00697C90
void CCObject::UpdateMovement(float dt)
{
    if (!active) {
        return;
    }
    ApplyRootMotion(dt);
    if (!GetPlayingAnimation()) {
        return;
    }

            if (animationRequestsOnce.Size() != 0) {
        for (int i = animationRequestsOnce.Size() - 1; i >= 0; --i) {
            AnimationRequest* req = animationRequestsOnce.At(i);
            if (req) {
                if (req->state == 0 && animBase) {
                    animBase->PlayAnimationById(req->animId, req->speed, 0.0f, 1.0f, 1.0f, 0, true);
                    req->state = 1;
                } else if (req->state == 1) {
                    req->counter += (int)(dt * -1000.0);
                    if (req->counter < 0) {
                        req->state = 0;
                        animationRequestsOnce.RemoveAt(i);
                        delete req;
                    }
                }
            }
        }
    }

    if (animationRequestsLooping.Size() != 0) {
        for (int i = animationRequestsLooping.Size() - 1; i >= 0; --i) {
            AnimationRequest* req = animationRequestsLooping.At(i);
            if (req) {
                if (req->state == 0 && animBase) {
                    animBase->PlayAnimationById(req->animId, req->speed, 0.0f, 1.0f, 1.0f, 0, true);
                    req->state = 1;
                    req->counter = req->durationMs;
                } else if (req->state == 1) {
                    if (req->counter != -1) {
                        req->counter -= (int)(dt * 1000.0);
                    }
                    if (req->counter < 0 && animBase) {
                        animBase->StopAnimationById(req->animId);
                        req->state = 0;
                        animationRequestsLooping.RemoveAt(i);
                        delete req;
                    }
                }
            }
        }
    }
}
