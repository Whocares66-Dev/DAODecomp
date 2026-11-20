class GFxVertexInterface_XY16i {
public:
    void vfunction2(short* out, float x, float y, int unused);
};

// FUNCTION: 0x009E3230
void GFxVertexInterface_XY16i::vfunction2(short* out, float x, float y, int unused)
{
    out[0] = (short)x;
    out[1] = (short)y;
}
