// Candidate for 0x007E9910 CCVisualEffect::ResetVisualState.

class SoundEventInstance {
public:
    ~SoundEventInstance();
};

class ECMemory {
public:
};

class CCObject {
public:
    void ResetVisualState();
};

class CCVisualEffect : public CCObject {
public:
    int pad0[0x458 / 4];
    SoundEventInstance* durationSound; // +0x458
    void ResetVisualState();
};

// FUNCTION: 0x007E9910
void CCVisualEffect::ResetVisualState()
{
    SoundEventInstance* snd = durationSound;
    if (snd != 0) {
        snd->~SoundEventInstance();
        ::operator delete(snd);
        durationSound = 0;
    }
    CCObject::ResetVisualState();
}
