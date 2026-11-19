// Candidate for 0x005CE330 IRoomLayout::SetFogMinDistance. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class IRoomLayout {
public:
    void SetFogMinDistance(float value);
    int pad0[0x19];        // +0x00 .. +0x63
    float fogMinDistance;  // +0x64
};

// FUNCTION: 0x005CE330
void IRoomLayout::SetFogMinDistance(float value)
{
    fogMinDistance = value;
}
