#include "PCH/ResourcesPCH.h"
#include "Endian.h"
#include <limits>

// FUNCTION: 0x00ACEE30 `dynamic initializer for 'DAT_00c301f0''
// FUNCTION: 0x00ACEE40 `dynamic initializer for 'DAT_00c301e8''
extern const float DAT_00c301f0 = std::numeric_limits<float>::infinity();
extern const double DAT_00c301e8 = std::numeric_limits<double>::infinity();

// From src/Core/0x004E9930_Endian_SwapUInt64.cpp
// FUNCTION: 0x004E9930
void Endian::SwapUInt64(void *p)
{
    unsigned __int64 &v = *(unsigned __int64 *)p;
    unsigned __int64 l = ((((((v << 16) | (v & 0xff00ULL)) << 16) | (v & 0xff0000ULL)) << 16) | (v & 0xff000000ULL))
                         << 8;
    unsigned __int64 r = (unsigned __int64)((unsigned char *)p)[7] | ((v >> 40) & 0xff00ULL) |
                         ((v >> 24) & 0xff0000ULL) | ((v >> 8) & 0xff000000ULL);
    v = l | r;
}

// From src/Core/0x004E99E0_Endian_SwapUInt32.cpp
// FUNCTION: 0x004E99E0
void Endian::SwapUInt32(void *p)
{
    unsigned int &v = *(unsigned int *)p;
    v = ((v << 16 | (v & 0xff00)) << 8) | ((v >> 8) & 0xff00) | ((unsigned char *)p)[3];
}

// FUNCTION: 0x004E9A10
void Endian::SwapUInt16(void *p)
{
    char *b = (char *)p;
    unsigned short v = b[1] & 0xff;
    v |= (b[0] & 0xff) << 8;
    *(unsigned short *)p = v;
}

// From src/Core/0x004E9A20_Endian_SwapUInt64Array.cpp
// FUNCTION: 0x004E9A20
void Endian::SwapUInt64Array(void *p, int count)
{
    if (count > 0)
    {
        unsigned __int64 *q = (unsigned __int64 *)p;
        do
        {
            SwapUInt64(q);
            q += 1;
            count = count - 1;
        } while (count != 0);
    }
}

// FUNCTION: 0x004E9A50
void Endian::SwapQWordArray(void *p, int count)
{
    SwapUInt64Array(p, count);
}

// Folded with Endian::SwapQWordArray (0x004E9A50).
void Endian::SwapDoubleArray(void *p, int count)
{
    SwapUInt64Array(p, count);
}

// From src/Core/0x004E9A60_Endian_SwapUInt32Array.cpp
// FUNCTION: 0x004E9A60
void Endian::SwapUInt32Array(void *p, int count)
{
    if (count > 0)
    {
        unsigned int *q = (unsigned int *)p;
        do
        {
            SwapUInt32(q);
            q += 1;
            count = count - 1;
        } while (count != 0);
    }
}

// FUNCTION: 0x004E9A90
void Endian::SwapDWordArray(void *p, int count)
{
    SwapUInt32Array(p, count);
}

// Folded with Endian::SwapDWordArray (0x004E9A90).
void Endian::SwapFloatArray(void *p, int count)
{
    SwapUInt32Array(p, count);
}

// From src/Core/0x004E9AA0_Endian_SwapUInt16Array.cpp
// FUNCTION: 0x004E9AA0
void Endian::SwapUInt16Array(void *p, int count)
{
    if (count > 0)
    {
        unsigned short *q = (unsigned short *)p;
        do
        {
            SwapUInt16(q);
            q += 1;
            count = count - 1;
        } while (count != 0);
    }
}

// FUNCTION: 0x004E9AD0
void Endian::SwapWordArray(void *p, int count)
{
    SwapUInt16Array(p, count);
}
