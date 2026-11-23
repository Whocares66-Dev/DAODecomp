// best attempt, score 435 (0 = match), Claude Haiku (subscription): Best score 435 of 0 (431 of 806 bytes differ), first difference at +0x47: the original keeps the 0.0 stored to weight on the x87 stack (fst dword [esp+0x3c]) and reuses it for the delta > 0 compare; ours pops it (fstp) and the fadeOutStartTime compare keeps its own zero (fcom, not fcomp). Frame (sub esp, 0xa8 and local offsets 0x3b/0x3c/0x40/0x44/0x4c/0x68), animatable/actor tests, ApplyPose and Tick argument shapes, the FxName/PlayAnim order and the c_str layout (write myres >= 16 ? bx[0] : &bx[0] to get jb/mov/jmp) all line up. Tried for the fst: 0.0 < fo (fld fo first, worse), !(fo <= 0.0) (436), !(0.0 >= fo) (691), 0 < fo (691), weight = 0.0 double literal (436). Second open block, GetPlaybackPositionMs conversion at +0x15b..+0x18e: the original reads lo first and stores it back, masks hi in place, fild, sets hi to the sign and lo to 0, fild, then fchs + faddp then fmul 0.0010000000474974513; ours folds the negation into fsubp, and reordering the lo/hi loads made it 436. Not tried: the x87 zero reuse in the rest of the function, the FxName/PlayAnim EH state stores (unchecked, the shift hides them). Names and types for the checker: DAT_00b2b56c for Update::s_stopFadeSeconds (float 2.0, named by address); std::string (narrow: FxName takes const char*, the dtor is std::string::~string at 0x4013F0, FUN_004C3AE0 returns the string by value through a hidden pointer and returns it in eax); the packet's std::wstring for animationName and animationGroupName looks wrong (0x1C bytes, narrow data). No name complaints from the checker.
// Candidate for 0x00850FB0 FacialAnimation::FacialAnimationPlayer::Update. Check: python tools/daocheck.py <this file>

#include "FacialAnimation/IFaceAnimatable.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    unsigned char GetPlaybackPositionMs(unsigned long long* position);
    void Stop(unsigned char immediate);
    bool Start(int startArg, bool cutsceneScale);
};

namespace std {
class string {
public:
    int pad0;
    int bx[4];
    unsigned mysize;
    unsigned myres;
    const char* c_str() const { return myres >= 16 ? (const char*)bx[0] : (const char*)&bx[0]; }
    string FUN_004C3AE0() const;
    ~string();
};
}

namespace OC3Ent {
namespace Face {
class FxName {
public:
    int handle;
    FxName(const char* name);
    ~FxName();
};

class FxActorInstance {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    int Tick(double now, float delta);
    bool PlayAnim(FxName* group, FxName* anim, bool loop);
    char pad4[9];
    bool flagD;
    char padE[0x26];
    int state;
};
}
}

namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    char pad0[4];
    OC3Ent::Face::FxActorInstance* actor;
    char pad8[4];
    IFaceAnimatable* animatable;
    SoundEventInstance* soundInstance;
    char pad14[0x54];
    double fadeOutStartTime;
    double currentTime;
    char pad78[4];
    bool looping;
    bool fadingOut;
    char pad7E[2];
    int field80;
    std::string animationGroupName;
    std::string animationName;
    bool Update(double now, bool flag);
    void ApplyPose(double time, float weight, bool a, bool b);
};
}

extern float DAT_00b2b56c;

// FUNCTION: 0x00850FB0
bool FacialAnimation::FacialAnimationPlayer::Update(double now, bool flag)
{
    if (animatable == 0) {
        return false;
    }
    currentTime = now;
    float weight = 0;
    if (fadeOutStartTime >= 0.0) {
        float delta = (float)(now - fadeOutStartTime);
        if (delta > 0 && delta < DAT_00b2b56c) {
            weight = (float)(1.0 - delta * 0.5);
        }
    }
    if (fadingOut) {
        // MarkDirtyIfShown returns a bool through slot 4.
        typedef bool (__thiscall *MarkDirtyIfShownFunction)(IFaceAnimatable*);
        if (reinterpret_cast<MarkDirtyIfShownFunction>(
                (*reinterpret_cast<void***>(animatable))[4])(animatable)) {
            ApplyPose(0.0, weight, true, false);
        }
        fadingOut = false;
        return true;
    }
    bool bVar5 = false;
    if (actor == 0) {
        return false;
    }
    bool bVar12 = actor->state != 2;
    if (bVar12 || actor->flagD) {
        float delta = -1.0f;
        if (!flag && soundInstance != 0 && bVar12) {
            union {
                unsigned long long q;
                struct { unsigned lo; unsigned hi; } p;
            } pos;
            if (soundInstance->GetPlaybackPositionMs(&pos.q)) {
                delta = (float)(pos.q * 0.0010000000474974513);
            }
        }
        int r = actor->Tick(now, delta);
        if (r == 2) {
            if (looping) {
                bVar5 = true;
            }
        } else if (r == 0 && soundInstance != 0 && bVar12) {
            soundInstance->Start(0, false);
        }
        actor->Slot4();
        ApplyPose(now, weight, false, r == 2);
        actor->Slot5();
        if (bVar5) {
            if (soundInstance != 0) {
                soundInstance->Stop(false);
            }
            OC3Ent::Face::FxName animFx(animationName.FUN_004C3AE0().c_str());
            OC3Ent::Face::FxName groupFx(animationGroupName.FUN_004C3AE0().c_str());
            return actor->PlayAnim(&groupFx, &animFx, false);
        }
    } else if (weight > 0) {
        ApplyPose(now, weight, true, false);
    }
    return true;
}

