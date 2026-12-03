#pragma once
// Math::Float4: a plain 16-byte 4-vector: 4-aligned, trivially constructed,
// destroyed and copied. INFERRED: nothing in the exe names it
// (dev/2026-11-23-math-types.md).
// - The library's std::vector<Math::Vector4f> (0x0046C2F0 resize(unsigned int,
// T), 0x0046C420 resize(unsigned int),
//   push_back 0x00507D70 ...) holds it: resize takes the element by value on
//   the stack, which VC8 refuses for a 16-aligned type (C2719), and resize(n)
//   passes a default-constructed one with no stores at all.
// - Not VectorUA4f (out-of-line constructors, a destructor) nor PointUA4f
// ((0,0,0,1), a destructor).

namespace Math
{

struct Float4
{
    float x, y, z, w;
    __forceinline Float4()
    {
    } // trivial: resize(n) 0x0046C420 builds one with no stores
    Float4(float x_, float y_, float z_,
           float w_);                       // out of line, code folded with VectorUA4f's 0x004D4DD0
    Float4(const Float4 &other);            // out of line, code folded with VectorUA4f's
                                            // 0x00933D70 (_Insert_n 0x0046C090)
    Float4 &operator=(const Float4 &other); // out of line, code folded with VectorUA4f's
                                            // 0x00933D70 (erase 0x0046C010)
    // 0x004D4E50 (INFERRED here): a guarded unaligned static (0x00C2C014) built
    // through the (x, y, z, w) constructor code 0x004D4DD0 (folded with
    // VectorUA4f's), with no atexit, so of a 16-byte unaligned type with no
    // destructor.
    static const Float4 *__cdecl Zero();
};

} // namespace Math
