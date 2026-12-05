#include "Gff4/StructReader.h"
#include "LocString.h"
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

} // namespace Gff4

// The by-value overload: the same code, folded with the one above by the linker (/OPT:ICF).
Gff4::TemplateView Gff4::StructReader::GetTemplateView()
{
    struct Q
    {
        int lo, hi;
    } q;
    TemplateView view;
    ((ImageView *)GetQword_0x0((unsigned int *)&q))->GetTemplateView(&view, typeIndex);
    return view;
}

// From src/Resources/0x004E4430_Gff4_StructReader_ReadDwordById.cpp
// FUNCTION: 0x004E4430
unsigned int Gff4::StructReader::ReadDwordById(unsigned int fieldId, unsigned int *value)
{
    Gff4::TemplateView buf;
    Field *field = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadDword(field, value);
}

// From src/Resources/0x0057E6A0_Gff4_StructReader_ReadStructById.cpp
// FUNCTION: 0x0057E6A0
Gff4::StructReader Gff4::StructReader::ReadStructById(unsigned int id)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    return GetStructField(GetTemplateView(&buf)->FindFieldById(id));
}

// From src/Resources/0x0057E750_Gff4_StructReader_GetListReaderById.cpp
// FUNCTION: 0x0057E750
inline __declspec(noinline) void *Gff4::StructReader::GetListReaderById(void *out, unsigned int id)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    MakeListReader(out, f);
    return out;
}

// From src/Resources/0x0057E790_Gff4_StructReader_ReadFloatVector4ById.cpp
// FUNCTION: 0x0057E790
void *Gff4::StructReader::ReadFloatVector4ById(void *out, unsigned int id, float *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadFloatVector4(out, GetTemplateView(&buf)->FindFieldById(id), defaultValue);
    return out;
}

// From src/Resources/0x00587F20_Gff4_StructReader_ReadFloatVector3.cpp
// FUNCTION: 0x00587F20
inline __declspec(noinline) void *Gff4::StructReader::ReadFloatVector3(void *outVector3, const void *valueRef,
                                                                       const float *defaultValue)
{
    if (valueRef != 0)
    {
        unsigned int local[2];
        int *p = (int *)GetQword_0x0(local);
        int q = *p;
        int base = q + *(int *)(q + 0x18);
        int *ref = (int *)valueRef;
        int offset = (int)dataPtr + ref[2] - base;
        CopyFloatVector3((float *)outVector3, (const void *)base, offset);
        return outVector3;
    }
    ((float *)outVector3)[0] = defaultValue[0];
    ((float *)outVector3)[1] = defaultValue[1];
    ((float *)outVector3)[2] = defaultValue[2];
    return outVector3;
}

void dao_emit_StructReader_comdats(Gff4::StructReader *r, void *out, unsigned int id, const void *vref,
                                   const float *def)
{
    r->GetListReaderById(out, id);
    r->ReadFloatVector3(out, vref, def);
}

// Folded with 0x00880550 (copies the first two dwords into out).
unsigned int *Gff4::StructReader::GetQword_0x0(unsigned int *out)
{
    unsigned int *__restrict dst = out;
    dst[0] = reinterpret_cast<unsigned int>(image);
    dst[1] = imageSize;
    return dst;
}
