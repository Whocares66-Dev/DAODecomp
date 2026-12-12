#pragma once
// Unaligned light data stored by LightState. The resize overload at 0x0046C2F0 passes a 16-byte element by value.

namespace Math
{

struct Float4
{
    float x, y, z, w;
    __forceinline Float4()
    {
    } // trivial: resize(n) 0x0046C420 builds one with no stores
    Float4(const Float4 &other);            // out of line, code folded with VectorUA4f's
                                            // 0x00933D70 (_Insert_n 0x0046C090)
    Float4 &operator=(const Float4 &other); // out of line, code folded with VectorUA4f's
                                            // 0x00933D70 (erase 0x0046C010)
};

} // namespace Math
