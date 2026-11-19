// Candidate for 0x0086BCC0 D3DDriver::D3DDisplaySettings::SetFlags.

namespace D3DDriver {
class D3DDisplaySettings {
public:
    char pad0[0x39];
    unsigned char flag39;
    unsigned char flag3A;
    unsigned char flag3B;
    unsigned char flag3C;
    void SetFlags(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
};
}

// FUNCTION: 0x0086BCC0
void D3DDriver::D3DDisplaySettings::SetFlags(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    flag39 = r;
    flag3A = g;
    flag3B = b;
    flag3C = a;
}
