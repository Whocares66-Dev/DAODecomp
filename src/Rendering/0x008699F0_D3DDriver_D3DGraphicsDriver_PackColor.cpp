namespace D3DDriver {
class D3DGraphicsDriver {
public:
    static unsigned int __stdcall PackColor(const float* color);
};
}

// proposed dao_x87.h helper (test only)
__forceinline int DAO_FloatToInt(float f)
{
    __asm cvttss2si eax, f
}

// FUNCTION: 0x008699F0
unsigned int __stdcall D3DDriver::D3DGraphicsDriver::PackColor(const float* color)
{
    int a = DAO_FloatToInt(color[3]);
    int r = DAO_FloatToInt(color[0]);
    int g = DAO_FloatToInt(color[1]);
    int b = DAO_FloatToInt(color[2]);
    return ((((r & 0xff) | (a << 8)) << 8 | (g & 0xff)) << 8) | (b & 0xff);
}
