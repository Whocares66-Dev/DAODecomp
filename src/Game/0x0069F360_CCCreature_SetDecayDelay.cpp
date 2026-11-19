// Candidate for 0x0069F360 CCCreature::SetDecayDelay.

extern int g_timeBeforeDecay;

class CCCreature {
public:
    int pad0[0xC88 / 4];        // 0x000 - 0xC87
    int decayTime;              // 0xC88
    bool decayDelaySet;         // 0xC8C
    static int s_corpseFadeMs;
    void SetDecayDelay(int delay);
};

// FUNCTION: 0x0069F360
void CCCreature::SetDecayDelay(int delay)
{
    int now = g_timeBeforeDecay;
    int fade = s_corpseFadeMs;
    int elapsed = now - decayTime;
    decayDelaySet = true;
    if (elapsed >= fade)
    {
        decayTime = now - fade - delay - 1;
    }
}
