class GFxVertexInterface_XY16iCF32 {
public:
    void vfunction2(short* out, float x, float y, unsigned value);
};

// FUNCTION: 0x009E3350
void GFxVertexInterface_XY16iCF32::vfunction2(short* out, float x, float y, unsigned value)
{
    out[0] = (short)x;
    out[1] = (short)y;
    *(unsigned*)(out + 2) = value;
    *(unsigned*)(out + 4) = 0;
}
