class ScaleformStandIn {
public:
    int pad0[0x4C];
    unsigned char pad130[2];
    unsigned char byte132;
    float Scaled();
};

// FUNCTION: 0x0092A7A0
float ScaleformStandIn::Scaled()
{
    float f = (float)byte132;
    return f * 0.0625;
}
