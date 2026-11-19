// Candidate for 0x0079C490 CreaturePropertyDepletable::SetMinimumCurrent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CreaturePropertyDepletable {
public:
    char pad0[0x78];
    float minimumCurrent;
    void SetMinimumCurrent(float value);
};

// FUNCTION: 0x0079C490
void CreaturePropertyDepletable::SetMinimumCurrent(float value)
{
    minimumCurrent = value;
}
