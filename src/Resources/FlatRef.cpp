#include "PCH/ResourcesPCH.h"
#include "Gff4/FlatRef.h"
#include "Gff4/FlatFile.h"
#include "Gff4/Field.h"

void __cdecl _invalid_parameter_noinfo();

struct FlatRefLocal
{
    int v[4];
};

void _invalid_parameter_noinfo();

void dao_emit_FlatRef_setters(Gff4::FlatRef *r, void *f, const unsigned int *dw, const float *fl,
                              const unsigned char *by)
{
    r->SetDwordField(f, dw);
    r->SetFloatField(f, fl);
    r->SetByteField(f, by);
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
