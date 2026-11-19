// Candidate for 0x006A21A0 CCCreature::PersonalSpace.

class CAppearance {
public:
    int pad0[0x60 / 4];
    float personalSpace;   // 0x60
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;   // 0x7B0
    float PersonalSpace();
};

// FUNCTION: 0x006A21A0
float CCCreature::PersonalSpace()
{
    if (appearance != 0)
        return appearance->personalSpace;
    return 0.0f;
}
