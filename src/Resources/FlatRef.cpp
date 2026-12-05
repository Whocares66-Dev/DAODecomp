#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/Field.h"

void __cdecl _invalid_parameter_noinfo();

struct FlatRefLocal
{
    int v[4];
};

void _invalid_parameter_noinfo();

// From src/Resources/0x0057F700_Gff4_FlatRef_SetByteField.cpp
// FUNCTION: 0x0057F700
inline __declspec(noinline) void Gff4::FlatRef::SetByteField(void *fieldRef, const unsigned char *value)
{
    if (fieldRef != 0)
    {
        unsigned char *p = (unsigned char *)GetFieldPtr(fieldRef);
        *p = *value;
    }
}

void dao_emit_FlatRef_setters(Gff4::FlatRef *r, void *f, const unsigned int *dw, const float *fl,
                              const unsigned char *by)
{
    r->SetDwordField(f, dw);
    r->SetFloatField(f, fl);
    r->SetByteField(f, by);
}

// From src/Resources/0x0057F720_Gff4_FlatRef_SetVector4Field.cpp
// FUNCTION: 0x0057F720
void Gff4::FlatRef::SetVector4Field(FieldRef *fieldRef, const float *value)
{
    if (fieldRef != 0)
    {
        float *p = (float *)GetFieldPtr(fieldRef);
        if (p != value)
        {
            unsigned int *d = (unsigned int *)p;
            const unsigned int *s = (const unsigned int *)value;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
    }
}

// From src/Resources/0x0057F9B0_Gff4_FlatRef_GetFieldRefById.cpp
// FUNCTION: 0x0057F9B0
void *Gff4::FlatRef::GetFieldRefById(void *out, unsigned int key)
{
    Gff4::TemplateView local;
    Field *field = static_cast<TemplateView *>(GetTemplateView(&local))->FindFieldById(key);
    if (field != 0)
    {
        ((FlatRef *)out)->Set(file, static_cast<unsigned short>(field->typeWord), field->offset + dataOffset);
        return out;
    }
    ((FlatRef *)out)->Set(file, 0, 0);
    return out;
}

// From src/Resources/0x00597A20_Gff4_FlatRef_SetStructRefFieldById.cpp
// FUNCTION: 0x00597A20
void Gff4::FlatRef::SetStructRefFieldById(unsigned int fieldId, void *structRef)
{
    FlatRefLocal local;
    SetStructRefField(
        reinterpret_cast<FieldRef *>(static_cast<TemplateView *>(GetTemplateView(&local))->FindFieldById(fieldId)),
        static_cast<FlatRef *>(structRef));
}

// From src/Resources/0x00597A60_Gff4_FlatRef_SetDword4Field.cpp
// FUNCTION: 0x00597A60
void Gff4::FlatRef::SetDword4Field(void *field, const unsigned int *v)
{
    if (field)
    {
        unsigned int *p = (unsigned int *)GetFieldPtr(field);
        p[0] = v[0];
        p[1] = v[1];
        p[2] = v[2];
        p[3] = v[3];
    }
}

// From src/Resources/0x00597A90_Gff4_FlatRef_SetFloat16Field.cpp
// FUNCTION: 0x00597A90
void Gff4::FlatRef::SetFloat16Field(unsigned int fieldId, float *matrix)
{
    if (fieldId)
    {
        __m128 *p = (__m128 *)GetFieldPtr((void *)fieldId);
        const __m128 *m = (const __m128 *)matrix;
        p[0] = m[0];
        p[1] = m[1];
        p[2] = m[2];
        p[3] = m[3];
    }
}

// From src/Resources/0x00597AD0_Gff4_FlatRef_SetFloat4Field.cpp
// FUNCTION: 0x00597AD0
void Gff4::FlatRef::SetFloat4Field(void *field, const float *src)
{
    if (field)
    {
        float *p = (float *)GetFieldPtr(field);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        p[3] = src[3];
    }
}

// The by-value overload: the same code, folded with the one above by the linker (/OPT:ICF).
Gff4::TemplateView Gff4::FlatRef::GetTemplateView()
{
    TemplateView view;
    file->GetTemplateView(&view, index);
    return view;
}
