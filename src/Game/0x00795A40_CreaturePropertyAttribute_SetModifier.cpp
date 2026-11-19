// Candidate for 0x00795A40 CreaturePropertyAttribute::SetModifier. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreaturePropertyAttribute {
public:
    int pad0[21];        // +0x00..+0x53
    float modifier;      // +0x54
    void SetModifier(float value);
};

// FUNCTION: 0x00795A40
void CreaturePropertyAttribute::SetModifier(float value)
{
    modifier = value;
}
