// Candidate for 0x00795A30 CreaturePropertyAttribute::AddModifier. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreaturePropertyAttribute {
public:
    int pad0[21];        // +0x00..+0x53
    float modifier;      // +0x54
    void AddModifier(float value);
};

// FUNCTION: 0x00795A30
void CreaturePropertyAttribute::AddModifier(float value)
{
    modifier = value + modifier;
}
