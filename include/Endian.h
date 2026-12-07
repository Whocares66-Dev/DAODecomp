#pragma once
// Drafted by tools/gen_headers.py for Endian: verify and fix; every line is
// from what matched files prove. sizeof 0x1 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>

class Endian
{
  public:
    static void SwapColorArray(void *p, int count);   // 0x004EDD00
    static void SwapUInt16(unsigned short *p);                  // 0x004E9A10
    static void SwapUInt16Array(void *p, int count);  // 0x004E9AA0
    static void SwapUInt32(void *p);                  // 0x004E99E0
    static void SwapUInt32Array(void *p, int count);  // 0x004E9A60
    static void SwapUInt64(unsigned long long *p);                  // 0x004E9930
    static void SwapUInt64Array(unsigned long long *p, int count);  // 0x004E9A20
    static void SwapQWordArray(unsigned long long *p, int count);   // 0x004E9A50
    static void SwapDoubleArray(unsigned long long *p, int count);  // 0x004E9A50 (folded)
    static void SwapDWordArray(void *p, int count);   // 0x004E9A90
    static void SwapFloatArray(void *p, int count);   // 0x004E9A90 (folded)
    static void SwapWordArray(void *p, int count);    // 0x004E9AD0
    void SwapVector3();                               // 0x004D45E0
    static void SwapVector3Array(void *p, int count); // 0x004D45F0
    void SwapVector4();                               // 0x004CB480
    static void SwapVector4Array(void *p, int count); // 0x004D4620

    char pad_0000[0x1]; // +0x0 to the end, nothing proves a field
};
typedef char Endian_size[sizeof(Endian) == 0x1 ? 1 : -1];
