// Returns the byte at +0x131 scaled by 1/16 as a float.
class ScaleformStandIn {
public:
    int pad0[0x4C];          // +0x000 .. +0x12F
    unsigned char pad1;      // +0x130
    unsigned char byte131;   // +0x131
    float Scaled();
};

// FUNCTION: 0x0092A780
float ScaleformStandIn::Scaled()
{
    float f = (float)byte131;
    return f * 0.0625;
}
