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

// FUNCTION: 0x004EBD30
__declspec(noinline) float ReadFloat(void *base, int fieldOffset)
{
    return *(float *)(reinterpret_cast<char *>(base) + fieldOffset);
}
} // namespace Gff4

// FUNCTION: 0x004D50E0
Gff4::StructReader::StructReader(void *base, unsigned int size, unsigned int type, void *data)
    : image(static_cast<ImageHeader *>(base)), imageSize(size), typeIndex(type), dataPtr(static_cast<char *>(data))
{
    if (dataPtr > reinterpret_cast<char *>(image) + size || dataPtr <= reinterpret_cast<char *>(image))
    {
        image = 0;
        imageSize = 0;
        dataPtr = 0;
    }
}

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

// From src/Resources/0x004EBF00_Gff4_StructReader_ReadWString.cpp
// FUNCTION: 0x004EBF00
ECBase::ECString Gff4::StructReader::ReadWString(void *field, const ECBase::ECString &defaultText)
{
    if (field != 0)
    {
        unsigned int local[2];
        int *p = (int *)GetQword_0x0(&local[0]);
        int *q = (int *)*p;
        char *base = (char *)q + ((ImageHeader *)q)->dataBase;
        int off = ((Field *)field)->offset + (int)dataPtr - (int)base;
        return Gff4::ReadWString(base, off);
    }
    return defaultText;
}

// From src/Resources/0x004EBF70_Gff4_StructReader_ReadFloat.cpp
// FUNCTION: 0x004EBF70
float Gff4::StructReader::ReadFloat(void *field, float *defaultValue)
{
    if (field != 0)
    {
        unsigned int local[2];
        int obj = *(int *)GetQword_0x0(local);
        int base = ((ImageHeader *)obj)->dataBase + obj;
        int off = (int)dataPtr + ((Field *)field)->offset - base;
        return Gff4::ReadFloat((void *)base, off);
    }
    return *defaultValue;
}

// From src/Resources/0x004EBFC0_Gff4_StructReader_ReadByte.cpp
// FUNCTION: 0x004EBFC0
unsigned char Gff4::StructReader::ReadByte(void *field, unsigned char *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        StructReader *s = this;
        unsigned int *q = s->GetQword_0x0(buf);
        int b = *(int *)(*(int *)q + 0x18) + *(int *)q;
        return Gff4::ReadByte((void *)b, ((int *)field)[2] + (int)dataPtr - b);
    }
    return *defaultValue;
}

// From src/Resources/0x004EC010_Gff4_StructReader_ReadWStringById.cpp
// FUNCTION: 0x004EC010
ECBase::ECString Gff4::StructReader::ReadWStringById(unsigned int fieldId, const ECBase::ECString &fallback)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadWString(f, fallback);
}

// From src/Resources/0x004EC060_Gff4_StructReader_ReadFloatById.cpp
// FUNCTION: 0x004EC060
float Gff4::StructReader::ReadFloatById(unsigned int fieldId, float *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadFloat(f, defaultValue);
}

// From src/Resources/0x004EC0A0_Gff4_StructReader_ReadByteById.cpp
// FUNCTION: 0x004EC0A0
unsigned char Gff4::StructReader::ReadByteById(unsigned int fieldId, unsigned char *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadByte(f, defaultValue);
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

// From src/Resources/0x00589D00_Gff4_StructReader_ReadFloatVector4.cpp
// FUNCTION: 0x00589D00
void *Gff4::StructReader::ReadFloatVector4(void *out, void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        unsigned int *p = GetQword_0x0(buf);
        char *base = *(char **)p;
        void *data = base + *(int *)(base + 0x18);
        int offset = ((Field *)field)->offset + (int)dataPtr - (int)data;
        ReadFloatVector4At(out, data, offset);
        return out;
    }
    ((float *)out)[0] = ((float *)defaultValue)[0];
    ((float *)out)[1] = ((float *)defaultValue)[1];
    ((float *)out)[2] = ((float *)defaultValue)[2];
    ((float *)out)[3] = ((float *)defaultValue)[3];
    return out;
}

// From src/Resources/0x00589D70_Gff4_StructReader_ReadFloatVector4ById.cpp
// FUNCTION: 0x00589D70
void *Gff4::StructReader::ReadFloatVector4ById(void *out, unsigned int id, void *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadFloatVector4(out, GetTemplateView(&buf)->FindFieldById(id), defaultValue);
    return out;
}

// From src/Resources/0x0058B770_Gff4_StructReader_GetListPtrById.cpp
// FUNCTION: 0x0058B770
void *Gff4::StructReader::GetListPtrById(void *__restrict out, unsigned int id)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    if (f != 0)
    {
        char *p = (char *)f->offset;
        int idx = *(int *)(p + (int)dataPtr);
        if (idx != -1)
        {
            ImageHeader *h = image;
            char *sum = (char *)h + h->dataBase;
            sum += idx;
            unsigned int *o = (unsigned int *)out;
            o[0] = (unsigned int)sum;
            o[1] = (unsigned int)h;
            o[2] = imageSize;
            return out;
        }
    }
    unsigned int *o = (unsigned int *)out;
    o[0] = 0;
    o[1] = 0;
    o[2] = 0;
    return out;
}

// From src/Resources/0x0075C030_Gff4_StructReader_ReadLocalisedString.cpp
// FUNCTION: 0x0075C030
LocString Gff4::StructReader::ReadLocalisedString(const void *descriptor, const LocString &defaultValue)
{
    unsigned int local[2];
    if (descriptor != 0)
    {
        unsigned int *pp = (unsigned int *)GetQword_0x0(local);
        unsigned int *obj = (unsigned int *)*pp;
        char *base = (char *)obj + ((ImageHeader *)obj)->dataBase;
        int offset = ((const Field *)descriptor)->offset + (int)dataPtr - (int)base;
        return LocalisedString::ReadGFF4(base, offset);
    }
    return defaultValue;
}

// From src/Resources/0x0075C160_Gff4_StructReader_GetLocalisedString.cpp
// FUNCTION: 0x0075C160
LocString Gff4::StructReader::GetLocalisedString(unsigned int fieldId, const LocString &defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadLocalisedString(f, defaultValue);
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
