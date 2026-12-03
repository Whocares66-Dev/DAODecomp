#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>
typedef std::wstring WideString;

namespace Gff4
{

__declspec(noinline) float ReadFloat(void *base, int fieldOffset)
{
    return *(float *)(reinterpret_cast<char *>(base) + fieldOffset);
}
} // namespace Gff4








// The executable calls the VC8 string copy constructor out of line.
#pragma inline_depth(0)

#pragma inline_depth()













// From src/Resources/0x0058C9D0_Gff4_StructReader_ReadMatrix4.cpp
// FUNCTION: 0x0058C9D0
void *Gff4::StructReader::ReadMatrix4(void *out, void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int local[2];
        int *r = (int *)GetQword_0x0(local);
        unsigned char *base = (unsigned char *)(*r + *(int *)(*r + 0x18));
        int offset = ((Field *)field)->unk08 + (int)dataPtr - (int)base;
        ReadMatrix4At(out, base, offset);
        return out;
    }
    __m128 *d = (__m128 *)defaultValue;
    __m128 *o = (__m128 *)out;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}

// From src/Resources/0x0058CE20_Gff4_StructReader_ReadVector4.cpp
// FUNCTION: 0x0058CE20
void *Gff4::StructReader::ReadVector4(void *out, void *field, void *defaultValue)
{
    unsigned int local[2];
    if (field != 0)
    {
        unsigned int *r = GetQword_0x0(local);
        unsigned char *obj = (unsigned char *)*r;
        unsigned char *base = obj + *(int *)(obj + 0x18);
        ReadVector4At(out, base, (int)((int)dataPtr + *(int *)((int)field + 8) - (int)base));
        return out;
    }
    *(unsigned int *)out = *(unsigned int *)defaultValue;
    *((unsigned int *)out + 1) = *((unsigned int *)defaultValue + 1);
    *((unsigned int *)out + 2) = *((unsigned int *)defaultValue + 2);
    *((unsigned int *)out + 3) = *((unsigned int *)defaultValue + 3);
    return out;
}

// From src/Resources/0x0058D060_Gff4_StructReader_ReadVector4ById.cpp
// FUNCTION: 0x0058D060
void *Gff4::StructReader::ReadVector4ById(void *out, unsigned int fieldId, void *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadVector4(out, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
    return out;
}

// The executable calls the VC8 string copy constructor out of line.
#pragma inline_depth(0)

#pragma inline_depth()



