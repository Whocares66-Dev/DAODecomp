// Candidate for 0x00A5C9E0 AnimBase::IsVoicePlaying. Check: python tools/daocheck.py <this file>

class SoundEventInstance {
public:
    bool IsPlaying(int arg);
};

class AnimBase {
public:
    char pad0[0x1ac];
    SoundEventInstance* voiceEvent;
    bool IsVoicePlaying();
};

// FUNCTION: 0x00A5C9E0
bool AnimBase::IsVoicePlaying()
{
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1)) {
            return true;
        }
    }
    return false;
}
