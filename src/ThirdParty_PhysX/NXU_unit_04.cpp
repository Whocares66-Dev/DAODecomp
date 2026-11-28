#include "NXU/SchemaStream.h"

// From src/ThirdParty_PhysX/0x008B7C40_FUN_008B7C40.cpp
// FUNCTION: 0x008B7C40
void NXU::SchemaStream::write(const unsigned int *param, unsigned int count)
{
    if (swapBytes)
    {
        for (; count > 0; count = count - 1)
        {
            FUN_008B7AB0(const_cast<unsigned int *>(param));
            param = param + 1;
        }
    }
    else
    {
        readMem(param, count * 4);
    }
}

#include "NXU/TiXmlBase.h"

// From src/ThirdParty_PhysX/0x008D5EB0_FUN_008D5EB0.cpp
// FUNCTION: 0x008D5EB0
NXU::TiXmlBase::~TiXmlBase()
{
}

// NXU::ToLower: ASCII lower-case of one character (TinyXML-style helper).
// From src/ThirdParty_PhysX/0x008D79C0_NXU_ToLower.cpp
// FUNCTION: 0x008D79C0
static char ToLower(char c)
{
    if (c >= 'A' && c <= 'Z')
        c += 32;
    return c;
}

// Caller in the same file so the compiler gives ToLower its register
// convention.
bool NXU_StringEqualNoCase(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (ToLower(*a) != ToLower(*b))
            return false;
        a++;
        b++;
    }
    return *a == *b;
}

// 3x3 matrix helpers of NxuStream's hull library (Open Dynamics Framework
// vecmath): the determinant and the cofactor-method inverse of a row-major
// float3x3, returned by value (hidden result pointer).

namespace NXU
{

// the library's 3-vector: its default constructor zeroes, which is where
// Inverse's nine zero stores come from
class float3
{
  public:
    float x, y, z;
    float3()
    {
        x = 0;
        y = 0;
        z = 0;
    }
    float3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
    float &operator[](int i)
    {
        return ((float *)this)[i];
    }
    const float &operator[](int i) const
    {
        return ((float *)this)[i];
    }
};

class float3x3
{
  public:
    float3 x, y, z; // the 3 rows of the matrix
    float3x3()
    {
    }
    float3 &operator[](int i)
    {
        return (&x)[i];
    }
    const float3 &operator[](int i) const
    {
        return (&x)[i];
    }
};

float Determinant(const float3x3 &m);
float3x3 Inverse(const float3x3 &a);

} // namespace NXU

// Determinant (0x008D8CC0) is Inverse's neighbour in the exe and the same
// source file: its body is here because Inverse's register use (the matrix
// pointer kept in ecx across the call) depends on seeing it.
float NXU::Determinant(const float3x3 &m)
{
    return m.x.x * m.y.y * m.z.z + m.y.x * m.z.y * m.x.z + m.z.x * m.x.y * m.y.z - m.x.x * m.z.y * m.y.z -
           m.y.x * m.x.y * m.z.z - m.z.x * m.y.y * m.x.z;
}

// From src/ThirdParty_PhysX/0x008D8D10_NXU_Inverse.cpp
// FUNCTION: 0x008D8D10
NXU::float3x3 NXU::Inverse(const float3x3 &a)
{
    float3x3 b;
    float d = Determinant(a);
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            int i1 = (i + 1) % 3;
            int i2 = (i + 2) % 3;
            int j1 = (j + 1) % 3;
            int j2 = (j + 2) % 3;
            // reverse indexs i&j to take transpose
            b[j][i] = (a[i1][j1] * a[i2][j2] - a[i1][j2] * a[i2][j1]) / d;
        }
    }
    return b;
}
