// x87 sequences the game's own source wrote in inline assembly, which plain C++
// cannot produce with VC2005. Use these helpers (never your own __asm): they
// compile to exactly the original instructions.
//
// DAO_SinCos: the original's `fld angle; fsincos; mov ebx, <cos ptr>; fstp
// [ebx]; mov ebx, <sin ptr>; fstp [ebx]` (it also makes the function save ebx).
// Seen in Math::Matrix4x4f::RotateX 0x00A56900.
#ifndef DAO_X87_H
#define DAO_X87_H

__forceinline void DAO_SinCos(float angle, float *sinOut, float *cosOut)
{
    __asm {
        fld angle
        fsincos
        mov ebx, cosOut
        fstp dword ptr [ebx]
        mov ebx, sinOut
        fstp dword ptr [ebx]
    }
}

// DAO_FloatToInt: the original's truncating float-to-int through SSE from a
// stack copy of the float
// (`fld [src]; fstp [esp+n]; cvttss2si eax, [esp+n]`): an inline-asm helper
// taking the float by value, as plain C++ gives _ftol2 and the intrinsic gives
// movss. Seen in D3DGraphicsDriver::PackColor 0x008699F0 and
// GraphicsStructures::CreatePrimitiveMesh 0x00558A20.
__forceinline int DAO_FloatToInt(float f)
{
    __asm cvttss2si eax, f
}

#endif
