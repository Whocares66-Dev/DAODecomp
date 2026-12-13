#include "PCH/ResourcesPCH.h"
#include "Endian.h"
#include <limits>
#include <string.h>

// FUNCTION: 0x00ACEE30 `dynamic initializer for 'DAT_00c301f0''
// FUNCTION: 0x00ACEE40 `dynamic initializer for 'DAT_00c301e8''
extern const float DAT_00c301f0 = std::numeric_limits<float>::infinity();
extern const double DAT_00c301e8 = std::numeric_limits<double>::infinity();

// From src/Core/0x004E9930_Endian_SwapUInt64.cpp
// FUNCTION: 0x004E9930
void Endian::SwapUInt64(void *p)
{
    const unsigned __int64 &value = *static_cast<const unsigned __int64 *>(p);
    const unsigned char *bytes = static_cast<const unsigned char *>(p);
    unsigned __int64 high = (value << 16) | (value & 0xff00ULL);
    high = (high << 16) | (value & 0xff0000ULL);
    high = (high << 16) | (value & 0xff000000ULL);
    unsigned __int64 low =
        bytes[7] | ((value >> 40) & 0xff00ULL) | ((value >> 24) & 0xff0000ULL) | ((value >> 8) & 0xff000000ULL);
    unsigned __int64 swapped = (high << 8) | low;
    memcpy(p, &swapped, sizeof(swapped));
}

// From src/Core/0x004E99E0_Endian_SwapUInt32.cpp
// FUNCTION: 0x004E99E0
void Endian::SwapUInt32(void *p)
{
    const unsigned int &value = *static_cast<const unsigned int *>(p);
    const unsigned char *bytes = static_cast<const unsigned char *>(p);
    unsigned int high = (value << 16) | (value & 0xff00);
    unsigned int swapped = (high << 8) | ((value >> 8) & 0xff00) | bytes[3];
    memcpy(p, &swapped, sizeof(swapped));
}

// FUNCTION: 0x004E9A10
void Endian::SwapUInt16(void *p)
{
    const char *bytes = static_cast<const char *>(p);
    unsigned short value = bytes[1] & 0xff;
    value |= (bytes[0] & 0xff) << 8;
    memcpy(p, &value, sizeof(value));
}

static inline void SwapArray(void *p, int count, unsigned stride, void (*swap)(void *))
{
    if (count <= 0)
        return;

    unsigned char *bytes = static_cast<unsigned char *>(p);
    do
    {
        swap(bytes);
        bytes += stride;
    } while (--count);
}

// From src/Core/0x004E9A20_Endian_SwapUInt64Array.cpp
// FUNCTION: 0x004E9A20
void Endian::SwapUInt64Array(void *p, int count)
{
    SwapArray(p, count, sizeof(unsigned __int64), SwapUInt64);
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
    SwapArray(p, count, sizeof(unsigned int), SwapUInt32);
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
    SwapArray(p, count, sizeof(unsigned short), SwapUInt16);
}

// FUNCTION: 0x004E9AD0
void Endian::SwapWordArray(void *p, int count)
{
    SwapUInt16Array(p, count);
}
