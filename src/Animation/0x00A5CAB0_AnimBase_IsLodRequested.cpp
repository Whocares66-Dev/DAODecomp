// Candidate for 0x00A5CAB0 AnimBase::IsLodRequested. Check: python tools/daocheck.py <this file>

class AnimBase {
public:
    char pad0[0x158];
    unsigned int requestedLodMask;
    bool IsLodRequested(unsigned int level);
};

// FUNCTION: 0x00A5CAB0
bool AnimBase::IsLodRequested(unsigned int level)
{
    return (requestedLodMask & (1u << level)) != 0;
}
