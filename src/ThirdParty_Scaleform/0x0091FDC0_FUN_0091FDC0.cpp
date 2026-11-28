// Candidate for 0x0091FDC0 FUN_0091FDC0. Check: python tools/daocheck.py <this
// file>

class GFxASCharacter
{
  public:
    char pad0[0x8e];
    unsigned char unk8E;
    void vfunction40(unsigned char v);
};

// FUNCTION: 0x0091FDC0
void GFxASCharacter::vfunction40(unsigned char v)
{
    unk8E = v;
}
