// Candidate for 0x007CD2F0 EC::Cutscene::Actor::ActionSound::SetPaused.

class SoundEventInstance {
public:
    void Pause();
    void Resume();
};

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionSound {
public:
    void SetPaused(bool paused);
    char pad0[0x28];
    SoundEventInstance* unk28;  // +0x28
};
}
}
}

// FUNCTION: 0x007CD2F0
void EC::Cutscene::Actor::ActionSound::SetPaused(bool paused)
{
    if (unk28 != 0) {
        if (paused) {
            unk28->Pause();
            return;
        }
        unk28->Resume();
    }
}
