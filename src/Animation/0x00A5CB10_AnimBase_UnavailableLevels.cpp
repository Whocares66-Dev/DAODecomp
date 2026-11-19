// Candidate for 0x00A5CB10 AnimBase::UnavailableLevels.

class AnimBase {
public:
    char pad0[0x15c];
    unsigned int unavailableLevels;
    unsigned int UnavailableLevels();
};

// FUNCTION: 0x00A5CB10
unsigned int AnimBase::UnavailableLevels()
{
    return unavailableLevels | 2;
}
