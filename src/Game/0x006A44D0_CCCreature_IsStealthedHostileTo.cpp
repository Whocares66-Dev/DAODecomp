// Candidate for 0x006A44D0 CCCreature::IsStealthedHostileTo.

class CCCreature {
public:
    int pad0[0x7F0 / 4];       // 0x000 - 0x7EF
    int stealthMode;           // 0x7F0
    int IsHostileTo(int otherId);
    int IsStealthedHostileTo(int otherId);
};

// FUNCTION: 0x006A44D0
int CCCreature::IsStealthedHostileTo(int otherId)
{
    if (stealthMode != 0)
    {
        if (IsHostileTo(otherId) != 0)
        {
            return 1;
        }
    }
    return 0;
}
