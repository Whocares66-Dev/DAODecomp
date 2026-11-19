class SoundEventInstance {
public:
    bool IsPlaying(int arg);
    void Stop(unsigned char immediate);
};

class FacialAnimationPlayer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C(int a, int b);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    FacialAnimationPlayer* GetFacialAnimationPlayer();

    class ActionSpeakLine {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void Stop();
        int pad4[3];
        Actor* actor;   // +0x10
        char pad14[0x60 - 0x14];
        unsigned char unk60;
        unsigned char unk61;
        unsigned char unk62;
        unsigned char pad63;
        SoundEventInstance* unk64;
    };
};
}
}

// FUNCTION: 0x007CE660
void EC::Cutscene::Actor::ActionSpeakLine::Stop()
{
    FacialAnimationPlayer* p = actor->GetFacialAnimationPlayer();
    if (p != 0) {
        p->vf1C(1, 1);
    }
    if (unk64 != 0) {
        if (unk64->IsPlaying(1)) {
            unk64->Stop(1);
        }
    }
    unk60 = 0;
    unk61 = 0;
    unk62 = 0;
}
