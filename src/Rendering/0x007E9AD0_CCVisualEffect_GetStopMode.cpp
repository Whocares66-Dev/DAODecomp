// Candidate for 0x007E9AD0 CCVisualEffect::GetStopMode.

class CCObject {
public:
    int AnimationLength(int id);
};

class CCVisualEffect : public CCObject {
public:
    int GetStopMode();
};

// FUNCTION: 0x007E9AD0
int CCVisualEffect::GetStopMode()
{
    if (AnimationLength(0x1f5) <= 0 && AnimationLength(0x1f6) > 0) {
        return 1;
    }
    return 2;
}
