// Candidate for 0x0089A000 FUN_0089A000. Check: python tools/daocheck.py <this
// file>

class CLCDStreamingText
{
  public:
    char pad0[0x40];
    int field40;
    char pad1[0xC];
    int field50;
    void vfunction27(int param_1);
};

// FUNCTION: 0x0089A000
void CLCDStreamingText::vfunction27(int param_1)
{
    field40 = param_1 - field50;
}
