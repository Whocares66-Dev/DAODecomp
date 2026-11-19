// Candidate for 0x007CD2D0 EC::Cutscene::Actor::ActionSound::Stop.

class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
};

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionSound {
public:
    void Stop();
    char pad0[0x28];
    SoundEventInstance* unk28;  // +0x28
    char pad1[0x48 - 0x2c];
    unsigned char unk48;        // +0x48
};
}
}
}

// FUNCTION: 0x007CD2D0
void EC::Cutscene::Actor::ActionSound::Stop()
{
    if (unk28 != 0) {
        unk28->Stop(1);
        unk48 = 0;
    }
}
