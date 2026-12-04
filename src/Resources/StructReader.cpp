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

// From src/Resources/0x004D52B0_Gff4_StructReader_GetFieldTypeWord.cpp
// FUNCTION: 0x004D52B0
unsigned int *Gff4::StructReader::GetFieldTypeWord(unsigned int *out, Field *field)
{
    unsigned int *o = out;
    Field *f = field;
    unsigned int v = f->typeWord;
    unsigned int lo = v & 0xffff;
    if (lo == 0xffff)
    {
        v = *(unsigned int *)(dataPtr + f->offset);
    }
    _ReadWriteBarrier();
    *o = v;
    return o;
}

// From src/Resources/0x004D52E0_Gff4_StructReader_GetFieldRawDword.cpp
// FUNCTION: 0x004D52E0
unsigned int Gff4::StructReader::GetFieldRawDword(Field *field)
{
    unsigned int idx = static_cast<unsigned short>(field->typeWord);
    _ReadWriteBarrier();
    if (idx == 0xffff)
    {
        return *(unsigned int *)(dataPtr + field->offset + 4);
    }
    return *(unsigned int *)(dataPtr + field->offset);
}

// From src/Resources/0x004D5310_Gff4_StructReader_GetStructField.cpp
// FUNCTION: 0x004D5310
Gff4::StructReader Gff4::StructReader::GetStructField(Field *field)
{
    StructReader res;
    if (field == 0)
    {
        res.image = 0;
        res.imageSize = 0;
        res.dataPtr = 0;
        return res;
    }
    res.image = image;
    res.imageSize = imageSize;
    res.typeIndex = static_cast<unsigned short>(field->typeWord);
    res.dataPtr = dataPtr + field->offset;
    if (res.dataPtr > (char *)res.image + res.imageSize || res.dataPtr <= (char *)res.image)
    {
        res.image = 0;
        res.imageSize = 0;
        res.dataPtr = 0;
    }
    return res;
}

// From src/Resources/0x004D54D0_Gff4_StructReader_GetTemplateView.cpp
// FUNCTION: 0x004D54D0
Gff4::TemplateView *Gff4::StructReader::GetTemplateView(void *out)
{
    struct Q
    {
        int lo, hi;
    } q;
    ((ImageView *)GetQword_0x0((unsigned int *)&q))->GetTemplateView(out, typeIndex);
    return (TemplateView *)out;
}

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

// From src/Resources/0x004D5500_Gff4_StructReader_HasField.cpp
// FUNCTION: 0x004D5500
bool Gff4::StructReader::HasField(unsigned int fieldId)
{
    Gff4::TemplateView buf;
    Field *field = GetTemplateView(&buf)->FindFieldById(fieldId);
    return field != 0;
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
