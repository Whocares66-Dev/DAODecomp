#pragma once
// Vector3: the engine's plain 3-vector, 12 bytes, 4-aligned (the library names its members Vector3::, global).
// Evidence (dev/2026-11-23-math-types.md):
// - Size 12, alignment 4: Vector3::Zero 0x004D4F10's guarded static is 0x00C2C028..0x00C2C033 (8 mod 16), with its guard
//   at 0x00C2C034, right after 12 bytes. structs.csv has a Vector3 member at AnimBase +0x1C.
// - Its default constructor zeroes x, y and z: Zero builds its static with three inline fldz stores and no atexit
//   (no destructor). Out of line it folds into 0x00451950 with Vector3f's (INFERRED). master's ObjectNode.h copy, whose
//   units match, has the same constructor.
// - CopyXYZ 0x004D4580 copies x, y and z with fld/fstp and returns this.
// - The 16-byte, 16-aligned 3-vector of the stride-0x10 arrays (Endian::SwapVector3Array 0x004D45F0, the vector
//   constructor iterator callers of 0x00451950) is Vector3f (Math/Vector3f.h), not this type.
// Members are declared here as their users move onto this header; each with its address.

struct Vector3 {
    float x, y, z;

    __forceinline Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static __forceinline const Vector3& Zero() { static Vector3 s_vector; return s_vector; }  // 0x004D4F10 out of line
    void* CopyXYZ(void* src);                                                                // 0x004D4580
};
