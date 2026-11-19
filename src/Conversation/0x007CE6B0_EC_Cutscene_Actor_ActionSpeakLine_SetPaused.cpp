class SoundEventInstance {
public:
    bool IsPlaying(int arg);
    bool Pause();
    bool Resume();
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
        void SetPaused(bool paused);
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

// FUNCTION: 0x007CE6B0
void EC::Cutscene::Actor::ActionSpeakLine::SetPaused(bool paused)
{
    if (actor->GetFacialAnimationPlayer() == 0) {
        if (unk64 != 0) {
            if (unk64->IsPlaying(1)) {
                if (paused) {
                    unk64->Pause();
                    return;
                }
                unk64->Resume();
            }
        }
    }
}
