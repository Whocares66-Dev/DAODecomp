// Candidate for 0x0079C420 CreatureProperty::ClearModified. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreatureProperty {
public:
    int pad0[11];           // +0x00..+0x2B
    float minimum;          // +0x2C
    float minimumAsCleared; // +0x30
    float maximum;          // +0x34
    float maximumAsCleared; // +0x38

    void ClearModified();
};

// FUNCTION: 0x0079C420
void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}
