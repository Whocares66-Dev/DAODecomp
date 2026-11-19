// Candidate for 0x00750F70 CCPlaceable::SetMaxHealth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCPlaceable {
public:
    int pad0[0x670 / 4];
    int maxHealth;
    void SetMaxHealth(int value);
};

// FUNCTION: 0x00750F70
void CCPlaceable::SetMaxHealth(int value)
{
    maxHealth = value;
}
