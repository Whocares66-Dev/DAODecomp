class CCCreature {
public:
    void SetAppearance(int a, int b, int c, int d);
    int LoadAppearance(int a, int b, int c, int d);
};

// FUNCTION: 0x006C1E00
int CCCreature::LoadAppearance(int a, int b, int c, int d)
{
    SetAppearance(a, b, c, d);
    return 1;
}
