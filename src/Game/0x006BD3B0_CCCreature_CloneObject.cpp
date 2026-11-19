// Candidate for 0x006BD3B0 CCCreature::CloneObject.

class CCCreature {
public:
    CCCreature(const CCCreature& other);
    void* CloneObject();
    int pad0[0xD20 / 4];
};

// FUNCTION: 0x006BD3B0
void* CCCreature::CloneObject()
{
    return new CCCreature(*(CCCreature*)((char*)this - 0x18));
}
