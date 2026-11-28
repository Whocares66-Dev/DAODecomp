#include "Gff4/StructReader.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>
typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) void *ReadStringPtrAt(void *base, int offset)
{
    return base;
}
__declspec(noinline) float ReadFloat(void *base, int fieldOffset)
{
    return *(float *)((char *)base + fieldOffset);
}
} // namespace Gff4

// From src/Resources/0x00455CF0_Gff4_StructReader_GetValueRefById.cpp
// FUNCTION: 0x00455CF0
void *Gff4::StructReader::GetValueRefById(void *out, unsigned int fieldId)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    unsigned int *tw = GetFieldTypeWord(&fieldId, f);
    unsigned int t = *tw;
    unsigned int raw = GetFieldRawDword(f);
    unsigned int *o = (unsigned int *)out;
    o[0] = (unsigned int)image;
    o[1] = imageSize;
    o[2] = raw;
    o[3] = t;
    return out;
}

// From src/Resources/0x00456370_Gff4_StructReader_ReadStringPtr.cpp
// FUNCTION: 0x00456370
void *Gff4::StructReader::ReadStringPtr(void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        int *p = *(int **)GetQword_0x0(buf);
        int *base = (int *)(p[6] + (int)p);
        int offset = (int)dataPtr + ((int *)field)[2] - (int)base;
        return Gff4::ReadStringPtrAt(base, offset);
    }
    return *(void **)defaultValue;
}

// From src/Resources/0x00456740_Gff4_StructReader_ReadStringById.cpp
// FUNCTION: 0x00456740
void *Gff4::StructReader::ReadStringById(unsigned int id, void *defaultString)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    return ReadStringPtr(f, defaultString);
}

// From src/Resources/0x00456990_Gff4_StructReader_ReadList.cpp
// FUNCTION: 0x00456990
void *Gff4::StructReader::ReadList(void *field, void *valueRef)
{
    if (valueRef != 0)
    {
        int idx = *(int *)((char *)dataPtr + *(int *)((char *)valueRef + 8));
        if (idx != -1)
        {
            unsigned int count = *(unsigned short *)((char *)valueRef + 4);
            unsigned int *img = (unsigned int *)(unsigned int)image;
            unsigned int size = imageSize;
            *(int *)field = (int)img + idx + *(int *)((char *)img + 0x18);
            *(unsigned int *)((char *)field + 0xc) = count;
            *(unsigned int **)((char *)field + 4) = img;
            *(unsigned int *)((char *)field + 8) = size;
            return field;
        }
    }
    *(int *)field = 0;
    *(int *)((char *)field + 4) = 0;
    *(int *)((char *)field + 8) = 0;
    *(int *)((char *)field + 0xc) = -1;
    return field;
}

// From src/Resources/0x00456B40_Gff4_StructReader_ReadListById.cpp
// FUNCTION: 0x00456B40
void *Gff4::StructReader::ReadListById(void *out, unsigned int fieldId)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    ReadList(out, f);
    return out;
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
        v = *(unsigned int *)(dataPtr + f->unk08);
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
        return *(unsigned int *)(dataPtr + field->unk08 + 4);
    }
    return *(unsigned int *)(dataPtr + field->unk08);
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
    res.dataPtr = dataPtr + field->unk08;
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

// From src/Resources/0x004D5500_Gff4_StructReader_HasField.cpp
// FUNCTION: 0x004D5500
bool Gff4::StructReader::HasField(unsigned int fieldId)
{
    int buf[4];
    Field *field = GetTemplateView(buf)->FindFieldById(fieldId);
    return field != 0;
}

// From src/Resources/0x004E4300_Gff4_StructReader_ReadDword.cpp
// FUNCTION: 0x004E4300
unsigned int Gff4::StructReader::ReadDword(void *field, unsigned int *value)
{
    if (field != 0)
    {
        unsigned int buf[2];
        StructReader *s = this;
        unsigned int *q = s->GetQword_0x0(buf);
        int b = *(int *)(*(int *)q + 0x18) + *(int *)q;
        return Gff4::ReadDwordAt((void *)b, static_cast<unsigned int *>(field)[2] + (unsigned int)dataPtr - b);
    }
    return *value;
}

// From src/Resources/0x004E4430_Gff4_StructReader_ReadDwordById.cpp
// FUNCTION: 0x004E4430
unsigned int Gff4::StructReader::ReadDwordById(unsigned int fieldId, unsigned int *value)
{
    int buf[4];
    Field *field = GetTemplateView(buf)->FindFieldById(fieldId);
    return ReadDword(field, value);
}

// The executable calls the VC8 string copy constructor out of line.
#pragma inline_depth(0)
// From src/Resources/0x004EBF00_Gff4_StructReader_ReadWString.cpp
// FUNCTION: 0x004EBF00
void *Gff4::StructReader::ReadWString(void *out, void *field, void *defaultText)
{
    unsigned int local[2];
    local[0] = 0;
    if (field != 0)
    {
        int *p = (int *)GetQword_0x0(&local[0]);
        int *q = (int *)*p;
        char *base = (char *)q + *(int *)((char *)q + 0x18);
        int off = *(int *)((char *)field + 8) + *(int *)((char *)this + 0xC) - (int)base;
        Gff4::ReadWString(out, base, off);
        return out;
    }
    std::wstring *dst = (std::wstring *)out;
    dst->WideString::basic_string(*static_cast<const std::wstring *>(defaultText));
    return out;
}

#pragma inline_depth()

// From src/Resources/0x004EBF70_Gff4_StructReader_ReadFloat.cpp
// FUNCTION: 0x004EBF70
float Gff4::StructReader::ReadFloat(void *field, float *defaultValue)
{
    if (field != 0)
    {
        unsigned int local[2];
        int obj = *(int *)GetQword_0x0(local);
        int base = *(int *)(obj + 0x18) + obj;
        int off = (int)dataPtr + *(int *)((char *)field + 8) - base;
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
void *Gff4::StructReader::ReadWStringById(void *out, unsigned int fieldId, void *defaultText)
{
    struct B
    {
        int tag, a, b, c, d;
    } buf;
    buf.tag = 0;
    Field *f = GetTemplateView(&buf.a)->FindFieldById(fieldId);
    ReadWString(out, f, defaultText);
    return out;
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

// From src/Resources/0x0057E6E0_Gff4_StructReader_ReadFloatVector4.cpp
// FUNCTION: 0x0057E6E0
void *Gff4::StructReader::ReadFloatVector4(void *out, void *field, float *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        unsigned int *p = GetQword_0x0(buf);
        char *base = (char *)*p;
        char *data = base + *(int *)(base + 0x18);
        int offset = *(int *)((char *)field + 8) + (int)dataPtr - (int)data;
        CopyFloatVector4At(out, data, offset);
        return out;
    }
    float *o = (float *)out;
    float *d = (float *)defaultValue;
    o[0] = d[0];
    o[1] = d[1];
    o[2] = d[2];
    o[3] = d[3];
    return out;
}

// From src/Resources/0x0057E750_Gff4_StructReader_GetListReaderById.cpp
// FUNCTION: 0x0057E750
void *Gff4::StructReader::GetListReaderById(void *out, unsigned int id)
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
void *Gff4::StructReader::ReadFloatVector3(void *outVector3, const void *valueRef, const float *defaultValue)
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

// From src/Resources/0x00588290_Gff4_StructReader_ReadFloatVector3ById.cpp
// FUNCTION: 0x00588290
void *Gff4::StructReader::ReadFloatVector3ById(void *outVector3, int fieldId, const float *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    ReadFloatVector3(outVector3, GetTemplateView(&buf)->FindFieldById(fieldId), defaultValue);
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
        int offset = *(int *)((char *)field + 8) + (int)dataPtr - (int)data;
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
        char *p = *(char **)((char *)f + 8);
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

// From src/Resources/0x0058C9D0_Gff4_StructReader_ReadMatrix4.cpp
// FUNCTION: 0x0058C9D0
void *Gff4::StructReader::ReadMatrix4(void *out, void *field, void *defaultValue)
{
    if (field != 0)
    {
        unsigned int local[2];
        int *r = (int *)GetQword_0x0(local);
        unsigned char *base = (unsigned char *)(*r + *(int *)(*r + 0x18));
        int offset = *(int *)((char *)field + 8) + (int)dataPtr - (int)base;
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
// From src/Resources/0x0075C030_Gff4_StructReader_ReadLocalisedString.cpp
// FUNCTION: 0x0075C030
void *Gff4::StructReader::ReadLocalisedString(void *out, const void *descriptor, const void *defaultValue)
{
    unsigned int local[2];
    local[0] = 0;
    if (descriptor != 0)
    {
        unsigned int *pp = (unsigned int *)GetQword_0x0(local);
        unsigned int *obj = (unsigned int *)*pp;
        char *base = (char *)obj + *(int *)((char *)obj + 0x18);
        int offset = *(int *)((const char *)descriptor + 8) + (int)dataPtr - (int)base;
        LocalisedString::ReadGFF4(out, base, offset);
        return out;
    }
    unsigned char *o = (unsigned char *)out;
    const unsigned char *d = (const unsigned char *)defaultValue;
    o[0] = d[0];
    *(int *)(o + 4) = *(const int *)(d + 4);
    reinterpret_cast<WideString *>(o + 8)->WideString::basic_string(*reinterpret_cast<const std::wstring *>(d + 8));
    o[0x24] = d[0x24];
    o[0x25] = d[0x25];
    o[0x26] = d[0x26];
    return out;
}

#pragma inline_depth()

// From src/Resources/0x0075C160_Gff4_StructReader_GetLocalisedString.cpp
// FUNCTION: 0x0075C160
void *Gff4::StructReader::GetLocalisedString(void *out, unsigned int fieldId, const void *defaultValue)
{
    volatile int zero = 0;
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    ReadLocalisedString(out, f, defaultValue);
    return out;
}

// From src/Resources/0x007CEC90_Gff4_StructReader_ReadDouble.cpp
// FUNCTION: 0x007CEC90
double Gff4::StructReader::ReadDouble(void *field, double *default_)
{
    if (field != 0)
    {
        unsigned int local[2];
        unsigned int *q = GetQword_0x0(local);
        char *obj = *(char **)q;
        int rel = *(int *)(obj + 0x18);
        char *base = obj + rel;
        return GetDoubleAtOffset(base, ((int *)field)[2] + (int)dataPtr - (int)base);
    }
    return *default_;
}

// From src/Resources/0x00A38EA0_Gff4_StructReader_HasGff4Header.cpp
// FUNCTION: 0x00A38EA0
int Gff4::StructReader::HasGff4Header()
{
    unsigned int *p = (unsigned int *)image;
    if (p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456)
    {
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A485A0_Gff4_StructReader_MakeListReader.cpp
// FUNCTION: 0x00A485A0
void *Gff4::StructReader::MakeListReader(void *valueRef, void *result)
{
    unsigned int local_8[2];
    if (result != 0)
    {
        unsigned int idx = *(unsigned int *)((char *)*(void **)((char *)result + 8) + (unsigned int)dataPtr);
        if (idx != 0xffffffff)
        {
            char *base = *(char **)GetQword_0x0(local_8);
            unsigned int off = *(unsigned int *)(base + 0x18);
            char *data = base + off;
            struct ListPointer
            {
                char *data;
                unsigned int offset;
            };
            ListPointer *vr = static_cast<ListPointer *>(valueRef);
            vr->offset = idx;
            vr->data = data;
            return valueRef;
        }
    }
    unsigned int *vr = (unsigned int *)valueRef;
    vr[0] = 0;
    vr[1] = 0xffffffff;
    return valueRef;
}
