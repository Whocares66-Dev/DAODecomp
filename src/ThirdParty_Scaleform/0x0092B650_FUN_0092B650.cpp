// Candidate for 0x0092B650 FUN_0092B650. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GFxColorTransform {
public:
    char pad0[0x134];
    unsigned char unk134;
    void Set(float value);
};

// FUNCTION: 0x0092B650
void GFxColorTransform::Set(float value) {
    unsigned rounded = (unsigned)(value * 16.0 + 0.5);
    if (rounded >= 0xff) rounded = 0xff;
    unk134 = (unsigned char)rounded;
}
