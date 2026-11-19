// Candidate for 0x005CE340 IRoomLayout::SetFogMaxIntensity. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class IRoomLayout {
public:
    int pad0[0x68 / 4];
    float unk68;
    void SetFogMaxIntensity(float value);
};

// FUNCTION: 0x005CE340
void IRoomLayout::SetFogMaxIntensity(float value)
{
    unk68 = value;
}
