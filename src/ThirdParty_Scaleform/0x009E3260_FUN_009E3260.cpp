class GFxVertexInterface_XY16i {
public:
    void vfunction3(short* out, float x, float y);
};

// FUNCTION: 0x009E3260
void GFxVertexInterface_XY16i::vfunction3(short* out, float x, float y) {
    out[0] = (short)x;
    out[1] = (short)y;
}
