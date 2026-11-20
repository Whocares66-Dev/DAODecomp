class GFxVertexInterface_XY32f {
public:
    void vfunction3(float* out, float x, float y);
};

// FUNCTION: 0x009E32E0
void GFxVertexInterface_XY32f::vfunction3(float* out, float x, float y)
{
    out[0] = x;
    out[1] = y;
}
