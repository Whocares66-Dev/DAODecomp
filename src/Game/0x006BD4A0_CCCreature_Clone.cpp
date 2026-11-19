// Candidate for 0x006BD4A0 CCCreature::Clone.

class CCCreature {
public:
    void * CloneObject();
    void * Clone();
};

// FUNCTION: 0x006BD4A0
void * CCCreature::Clone()
{
    void * p = CloneObject();
    if (p != 0)
        return (char*)p + 0x18;
    return 0;
}
