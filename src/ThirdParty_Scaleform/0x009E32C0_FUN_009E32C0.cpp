class GFxVertexInterface_XY32f {
public:
    static void __stdcall vfunction2(float* out, float x, float y, float unused);
};

// FUNCTION: 0x009E32C0
void __stdcall GFxVertexInterface_XY32f::vfunction2(float* out, float x, float y, float unused)
{
    out[0] = x;
    out[1] = y;
}
