#pragma once

// Gff4 passes the address of the current value in ECX to the vector swaps.
// The same helpers operate on vectors, quaternions and colors.
class Endian
{
  public:
    static void SwapColorArray(void *p, int count);   // 0x004EDD00
    static void SwapUInt16(void *p);                  // 0x004E9A10
    static void SwapUInt16Array(void *p, int count);  // 0x004E9AA0
    static void SwapUInt32(void *p);                  // 0x004E99E0
    static void SwapUInt32Array(void *p, int count);  // 0x004E9A60
    static void SwapUInt64(void *p);                  // 0x004E9930
    static void SwapUInt64Array(void *p, int count);  // 0x004E9A20
    static void SwapQWordArray(void *p, int count);   // 0x004E9A50
    static void SwapDoubleArray(void *p, int count);  // 0x004E9A50 (folded)
    static void SwapDWordArray(void *p, int count);   // 0x004E9A90
    static void SwapFloatArray(void *p, int count);   // 0x004E9A90 (folded)
    static void SwapWordArray(void *p, int count);    // 0x004E9AD0
    static void __fastcall SwapVector3(void *value);  // 0x004D45E0
    static void SwapVector3Array(void *p, int count); // 0x004D45F0
    static void __fastcall SwapVector4(void *value);  // 0x004CB480
    static void SwapVector4Array(void *p, int count); // 0x004D4620
};
